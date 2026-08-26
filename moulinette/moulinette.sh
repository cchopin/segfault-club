#!/usr/bin/env bash
#
# moulinette.sh : correction automatique des exercices de librev.
#
# Six controles par exercice :
#   existe     le fichier attendu est present et non vide
#   compile    cc -Wall -Wextra -Werror ne produit ni erreur ni avertissement
#   proto      la signature correspond exactement au contrat du manifeste
#   symboles   nm -u ne revele aucun appel externe non autorise
#   norme      aucune fonction ne depasse 25 lignes (indicatif par defaut)
#   test       le test unitaire passe, sous ASan et UBSan
#
# Deux autres familles d'exercices existent, avec leur propre manifeste :
#   analyse     un crackme livre compile, note en le faisant tourner. La
#               moulinette ne detient aucun corrige : c'est le binaire qui
#               accepte ou refuse ce que l'etudiant propose.
#   prediction  l'etudiant ecrit ce qu'il attend, la chaine d'outils tranche.
#               La bonne reponse n'est jamais affichee, seulement le verdict.
#
# Le controle « symboles » est le seul qui demande une explication : il lit les
# symboles indefinis du fichier objet, c'est-a-dire tout ce que le code appelle
# hors de lui-meme. C'est ainsi que la contrainte « fonctions autorisees » se
# verifie : en analysant le binaire produit, pas en relisant le source.

set -uo pipefail

# ------------------------------------------------------------------ chemins --

ICI="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RACINE="$(cd "$ICI/.." && pwd)"
MANIFESTE="$ICI/manifest.tsv"
MANIFESTE_ANALYSE="$ICI/manifest-analyse.tsv"
MANIFESTE_PREDICTION="$ICI/manifest-prediction.tsv"
TESTS="$ICI/tests"
NORME_AWK="$ICI/lib/norme.awk"

# ------------------------------------------------------------------ options --

SOLUTIONS="$RACINE/solutions"
FILTRE=""
STRICT_NORME=0
EXIGER_TOUT=0
COULEUR=auto
DELAI=${MOULI_TIMEOUT:-300}
LIMITE_NORME=25

aide() {
    cat <<'FIN'
Usage : moulinette.sh [options]

  -s, --solutions DIR   repertoire des solutions (defaut : ./solutions)
  -e, --exercice ID     ne corriger qu'un exercice (ex. c06), repetable
  -f, --full            balayages exhaustifs au lieu d'echantillons (lent)
      --strict-norme    la norme devient bloquante
      --exiger-tout     un exercice non rendu compte comme un echec
      --no-color        sortie sans couleur
  -h, --help            cette aide

Codes de sortie : 0 si tout passe, 1 sinon.
FIN
}

while [ $# -gt 0 ]; do
    case "$1" in
        -s|--solutions)  SOLUTIONS="$2"; shift 2 ;;
        -e|--exercice)   FILTRE="$FILTRE $2"; shift 2 ;;
        -f|--full)       export MOULI_FULL=1; shift ;;
        --strict-norme)  STRICT_NORME=1; shift ;;
        --exiger-tout)   EXIGER_TOUT=1; shift ;;
        --no-color)      COULEUR=non; shift ;;
        -h|--help)       aide; exit 0 ;;
        *) echo "option inconnue : $1" >&2; aide >&2; exit 2 ;;
    esac
done

SOLUTIONS="$(cd "$SOLUTIONS" 2>/dev/null && pwd)" || {
    echo "repertoire de solutions introuvable" >&2; exit 2; }

# ----------------------------------------------------------------- couleurs --

if [ "$COULEUR" = auto ] && [ -t 1 ] && [ -n "${TERM:-}" ] && [ "${TERM}" != dumb ]; then
    C_OK=$'\033[32m'; C_KO=$'\033[31m'; C_NA=$'\033[90m'
    C_TITRE=$'\033[1m'; C_ACC=$'\033[33m'; C_RAZ=$'\033[0m'
else
    C_OK=""; C_KO=""; C_NA=""; C_TITRE=""; C_ACC=""; C_RAZ=""
fi

# ------------------------------------------------------- garde d'plateforme --

if [ "${MOULI_SKIP_ARCH_CHECK:-0}" != 1 ]; then
    if [ "$(uname -s)" != Linux ] || [ "$(uname -m)" != x86_64 ]; then
        cat >&2 <<FIN
${C_KO}La moulinette ne s'execute que sur Linux x86-64.${C_RAZ}

Detecte : $(uname -s) $(uname -m)

Elle lit des symboles ELF et s'appuie sur le comportement de gcc sous Linux.
Ailleurs, elle rendrait des verdicts faux : ce qui est pire que pas de verdict.

Trois solutions :
  docker run --rm -v "\$PWD:/work" ghcr.io/cchopin/segfault-club-moulinette
  une session ssh sur une machine Linux x86-64
  un push sur GitHub, ou le workflow la lance pour vous

Pour passer outre malgre tout : MOULI_SKIP_ARCH_CHECK=1
FIN
        exit 2
    fi
fi

for outil in cc nm ar awk timeout; do
    command -v "$outil" >/dev/null 2>&1 || {
        echo "outil manquant : $outil" >&2; exit 2; }
done

# -------------------------------------------------------------------- flags --

CFLAGS_STRICT="-std=gnu11 -Wall -Wextra -Werror"
CFLAGS_SYM="-std=gnu11 -w -fno-builtin"
CFLAGS_TEST="-std=gnu11 -Wall -Wextra -g -O1 \
-fsanitize=address,undefined -fno-sanitize-recover=all \
-fno-omit-frame-pointer"

# Symboles que gcc insere de lui-meme sous Debian et Ubuntu, du fait du
# durcissement active par defaut. Ils ne comptent pas comme des appels.
SOCLE="_GLOBAL_OFFSET_TABLE_ __stack_chk_fail __stack_chk_fail_local"

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# ----------------------------------------------- archive partielle de librev --
#
# Les fonctions de librev s'appellent entre elles : rev_strdup s'appuie sur
# rev_strlen, rev_hexdump sur rev_puthex. On archive donc tout ce qui compile,
# et chaque test se lie contre cette archive. Le fichier teste est passe en
# direct : sa definition l'emporte, le membre d'archive homonyme n'est pas tire.

construit_archive() {
    local src obj n=0
    while IFS= read -r src; do
        obj="$TMP/lib_$(echo "$src" | tr '/' '_' | sed 's/\.c$/.o/')"
        # shellcheck disable=SC2086
        if cc $CFLAGS_TEST -I"$RACINE/include" -c "$src" -o "$obj" 2>/dev/null; then
            n=$((n + 1))
        fi
    done < <(find "$SOLUTIONS" -name 'rev_*.c' -type f | sort)

    if [ "$n" -gt 0 ]; then
        ar rcs "$TMP/librev.a" "$TMP"/lib_*.o 2>/dev/null
    else
        : > "$TMP/vide.c"
        cc -c "$TMP/vide.c" -o "$TMP/vide.o" 2>/dev/null
        ar rcs "$TMP/librev.a" "$TMP/vide.o" 2>/dev/null
    fi
}

# ---------------------------------------------------------------- controles --

# Renseignes par corrige() : etat du dernier exercice traite.
DETAIL=""
NORME_AVERT=""

corrige() {
    local id="$1" fonction="$2" prototype="$3" autorise="$4" source="$5" test="$6"
    local src="$SOLUTIONS/${source#solutions/}"
    local fichier_test="$TESTS/$test"
    local sortie ligne code
    local -a items

    DETAIL=""
    NORME_AVERT=""

    # --- existe ---
    if [ ! -s "$src" ]; then
        DETAIL="fichier attendu : ${source}"
        return 2
    fi

    # --- compile ---
    # shellcheck disable=SC2086
    if ! sortie="$(cc $CFLAGS_STRICT -I"$RACINE/include" -c "$src" -o "$TMP/o.o" 2>&1)"; then
        ligne="$(echo "$sortie" | grep -E 'error|erreur' | head -1)"
        [ -n "$ligne" ] || ligne="$(echo "$sortie" | head -1)"
        DETAIL="compilation : ${ligne##*/}"
        return 1
    fi
    if [ -n "$sortie" ]; then
        ligne="$(echo "$sortie" | head -1)"
        DETAIL="avertissement : ${ligne##*/}"
        return 1
    fi

    # --- proto ---
    {
        echo '#include <stddef.h>'
        echo '#include "librev.h"'     # pour les types declares par la bibliotheque
        echo "$prototype;"
    } > "$TMP/proto.h"
    # shellcheck disable=SC2086
    if ! sortie="$(cc $CFLAGS_STRICT -I"$RACINE/include" -include "$TMP/proto.h" \
                      -c "$src" -o "$TMP/p.o" 2>&1)"; then
        DETAIL="prototype attendu : ${prototype}"
        return 1
    fi

    # --- symboles ---
    # shellcheck disable=SC2086
    cc $CFLAGS_SYM -I"$RACINE/include" -c "$src" -o "$TMP/s.o" 2>/dev/null
    local permis="$SOCLE" librev=0 sym interdits="" item
    if [ "$autorise" != "-" ]; then
        IFS=, read -ra items <<< "$autorise"
        for item in "${items[@]}"; do
            if [ "$item" = librev ]; then librev=1; else permis="$permis $item"; fi
        done
    fi
    while IFS= read -r sym; do
        [ -n "$sym" ] || continue
        if [ "$librev" = 1 ] && [[ "$sym" == rev_* ]]; then continue; fi
        case " $permis " in *" $sym "*) continue ;; esac
        interdits="$interdits $sym"
    done < <(nm -u "$TMP/s.o" 2>/dev/null | awk '{print $NF}' | sort -u)

    if [ -n "$interdits" ]; then
        DETAIL="appel non autorise :${interdits} (autorise : ${autorise})"
        return 1
    fi

    # --- norme ---
    local avert
    avert="$(awk -v limite="$LIMITE_NORME" -f "$NORME_AWK" "$src" 2>/dev/null | head -1)"
    if [ -n "$avert" ]; then
        NORME_AVERT="${avert##*/}"
        if [ "$STRICT_NORME" = 1 ]; then
            DETAIL="norme : $NORME_AVERT"
            return 1
        fi
    fi

    # --- test ---
    if [ ! -f "$fichier_test" ]; then
        DETAIL="test manquant dans la moulinette : $test"
        return 1
    fi
    # shellcheck disable=SC2086
    if ! sortie="$(cc $CFLAGS_TEST -I"$RACINE/include" -I"$TESTS" \
                      "$src" "$fichier_test" -o "$TMP/bin" \
                      -L"$TMP" -lrev 2>&1)"; then
        ligne="$(echo "$sortie" | grep -E 'undefined|error' | head -1)"
        [ -n "$ligne" ] || ligne="compilation du test impossible"
        DETAIL="test, edition de liens : ${ligne##*/}"
        return 1
    fi

    sortie="$(timeout "$DELAI" "$TMP/bin" 2>&1 >/dev/null)"
    code=$?
    if [ "$code" != 0 ]; then
        ligne="$(echo "$sortie" | head -1)"
        if [ "$code" = 124 ]; then
            DETAIL="test interrompu apres ${DELAI}s (boucle infinie ?)"
        elif [ -n "$ligne" ]; then
            DETAIL="test : $ligne"
        else
            DETAIL="test : arret anormal (code $code)"
        fi
        return 1
    fi

    return 0
}


# ------------------------------------------------------- exercices d'analyse --

corrige_analyse() {
    local id="$1" titre="$2" binaire="$3" mode="$4" param="$5" rendu="$6"
    local bin="$RACINE/$binaire"
    local dep="$SOLUTIONS/${rendu#solutions/}"
    local sortie cle essai i n ok distinctes t_orig t_patch ecarts

    DETAIL=""
    NORME_AVERT=""

    if [ ! -x "$bin" ]; then DETAIL="crackme absent : $binaire"; return 1; fi
    if [ ! -s "$dep" ]; then DETAIL="a rendre : $rendu"; return 2; fi

    case "$mode" in
      reponse)
        cle="$(head -1 "$dep" | tr -d '\r\n')"
        if [ -z "$cle" ]; then DETAIL="le fichier de reponse est vide"; return 2; fi
        if sortie="$(timeout 20 "$bin" "$cle" 2>&1)" && \
           printf '%s' "$sortie" | grep -q "acces autorise"; then
            return 0
        fi
        DETAIL="le crackme refuse la reponse proposee"
        return 1 ;;

      fichier)
        if sortie="$(timeout 20 "$bin" "$dep" 2>&1)" && \
           printf '%s' "$sortie" | grep -q "acces autorise"; then
            return 0
        fi
        DETAIL="le crackme refuse le fichier fourni"
        return 1 ;;

      keygen)
        # shellcheck disable=SC2086
        if ! sortie="$(cc $CFLAGS_STRICT -I"$RACINE/include" "$dep" -o "$TMP/keygen" 2>&1)"; then
            DETAIL="le generateur ne compile pas : $(printf '%s' "$sortie" | head -1)"
            return 1
        fi
        n="$param"; ok=0
        : > "$TMP/cles.txt"
        for ((i = 1; i <= n; i++)); do
            cle="$(timeout 10 "$TMP/keygen" "$i" 2>/dev/null | head -1 | tr -d '\r\n')"
            [ -n "$cle" ] || continue
            printf '%s\n' "$cle" >> "$TMP/cles.txt"
            if timeout 10 "$bin" "$cle" 2>/dev/null | grep -q "acces autorise"; then
                ok=$((ok + 1))
            fi
        done
        distinctes="$(sort -u "$TMP/cles.txt" | wc -l | tr -d ' ')"
        if [ "$ok" -lt "$n" ]; then
            DETAIL="$ok cles acceptees sur $n"
            return 1
        fi
        if [ "$distinctes" -lt $((n / 4)) ]; then
            DETAIL="$distinctes cles distinctes sur $n : un generateur doit varier"
            return 1
        fi
        return 0 ;;

      patch)
        t_orig="$(stat -c%s "$bin")"
        t_patch="$(stat -c%s "$dep")"
        if [ "$t_orig" != "$t_patch" ]; then
            DETAIL="taille modifiee : $t_patch octets contre $t_orig"
            return 1
        fi
        ecarts="$(cmp -l "$bin" "$dep" | wc -l | tr -d ' ')"
        if [ "$ecarts" -eq 0 ]; then
            DETAIL="le binaire rendu est identique a l'original"
            return 1
        fi
        if [ "$ecarts" -gt "$param" ]; then
            DETAIL="$ecarts octets modifies, la consigne en autorise $param"
            return 1
        fi
        cp "$dep" "$TMP/patch" && chmod +x "$TMP/patch"
        for essai in zzz 000000 saisie-quelconque; do
            if ! timeout 10 "$TMP/patch" "$essai" 2>/dev/null | grep -q "acces autorise"; then
                DETAIL="le binaire modifie refuse encore la saisie « $essai »"
                return 1
            fi
        done
        return 0 ;;
    esac

    DETAIL="mode inconnu dans le manifeste : $mode"
    return 1
}

# ---------------------------------------------------- exercices de prediction --

normalise() {
    head -1 | tr -d '\r' | tr '[:upper:]' '[:lower:]' | sed 's/^ *//; s/ *$//; s/  */ /g'
}

corrige_prediction() {
    local id="$1" question="$2" rendu="$3" verite="$4"
    local dep="$SOLUTIONS/${rendu#solutions/}"
    local script="$ICI/prediction/$verite"
    local donnee attendue

    DETAIL=""
    NORME_AVERT=""

    if [ ! -f "$script" ]; then DETAIL="script de verification absent : $verite"; return 1; fi
    if [ ! -s "$dep" ]; then DETAIL="a rendre : $rendu"; return 2; fi

    donnee="$(normalise < "$dep")"
    attendue="$(bash "$script" 2>/dev/null | normalise)"

    if [ -z "$attendue" ]; then
        DETAIL="la verification n'a rien produit, chaine d'outils incomplete ?"
        return 1
    fi
    if [ "$donnee" = "$attendue" ]; then return 0; fi

    # La bonne reponse n'est deliberement pas affichee.
    DETAIL="prediction « $donnee » incorrecte"
    return 1
}

# ------------------------------------------------------------------ passage --

echo
echo "${C_TITRE}segfault-club : moulinette${C_RAZ}"
echo "  solutions : ${SOLUTIONS#"$RACINE"/}"
echo "  balayage  : $([ -n "${MOULI_FULL:-}" ] && echo exhaustif || echo echantillon)"
echo

construit_archive

n_ok=0; n_ko=0; n_na=0; n_total=0; serie_vue=""

retenu() {
    [ -z "$FILTRE" ] && return 0
    case " $FILTRE " in *" $1 "*) return 0 ;; *) return 1 ;; esac
}

rapporte() {
    local code="$1" id="$2" libelle="$3" large="${4:-16}"
    case "$code" in
        0) n_ok=$((n_ok + 1))
           printf "    %s[OK]%s  %-10s %-${large}s" "$C_OK" "$C_RAZ" "$id" "$libelle"
           [ -n "$NORME_AVERT" ] && printf '%snorme : %s%s' "$C_NA" "$NORME_AVERT" "$C_RAZ"
           printf '\n' ;;
        2) n_na=$((n_na + 1))
           printf "    %s[--]  %-10s %-${large}s%s%s\n" "$C_NA" "$id" "$libelle" "$DETAIL" "$C_RAZ" ;;
        *) n_ko=$((n_ko + 1))
           printf "    %s[KO]%s  %-10s %-${large}s%s\n" "$C_KO" "$C_RAZ" "$id" "$libelle" "$DETAIL" ;;
    esac
}

echo "  ${C_TITRE}programmation${C_RAZ}"

while IFS=$'\t' read -r id serie fonction prototype autorise source test; do
    case "$id" in ''|'#'*) continue ;; esac
    retenu "$id" || continue
    n_total=$((n_total + 1))

    if [ "$serie" != "$serie_vue" ]; then
        echo "  ${C_ACC}serie $serie${C_RAZ}"
        serie_vue="$serie"
    fi

    corrige "$id" "$fonction" "$prototype" "$autorise" "$source" "$test"
    rapporte $? "$id" "$fonction"
done < "$MANIFESTE"

echo
echo "  ${C_TITRE}analyse de binaires${C_RAZ}"

while IFS=$'\t' read -r id serie titre binaire mode param rendu; do
    case "$id" in ''|'#'*) continue ;; esac
    retenu "$id" || continue
    n_total=$((n_total + 1))
    corrige_analyse "$id" "$titre" "$binaire" "$mode" "$param" "$rendu"
    rapporte $? "$id" "$titre" 32
done < "$MANIFESTE_ANALYSE"

echo
echo "  ${C_TITRE}prediction${C_RAZ}"

while IFS=$'\t' read -r id serie question rendu verite; do
    case "$id" in ''|'#'*) continue ;; esac
    retenu "$id" || continue
    n_total=$((n_total + 1))
    corrige_prediction "$id" "$question" "$rendu" "$verite"
    rapporte $? "$id" "$question" 56
done < "$MANIFESTE_PREDICTION"

echo
echo "  ------------------------------------------------------------"
printf '  %s%d reussis%s · %s%d echoues%s · %s%d non rendus%s   sur %d exercices\n\n' \
    "$C_OK" "$n_ok" "$C_RAZ" "$C_KO" "$n_ko" "$C_RAZ" "$C_NA" "$n_na" "$C_RAZ" "$n_total"

if [ "$n_ko" -gt 0 ]; then exit 1; fi
if [ "$EXIGER_TOUT" = 1 ] && [ "$n_na" -gt 0 ]; then exit 1; fi
exit 0
