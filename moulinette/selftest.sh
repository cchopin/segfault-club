#!/usr/bin/env bash
#
# selftest.sh : verifie que la moulinette rend le bon verdict.
#
# Une moulinette qui dit toujours « OK » est pire qu'aucune moulinette. Chaque
# jeu d'essai ci-dessous contient une faute d'un type precis, et le test echoue
# si elle n'est pas detectee. Les trois familles d'exercices sont couvertes :
# programmation, analyse de binaires, prediction.
#
# A noter : sous -Werror, un avertissement est rapporte comme une erreur de
# compilation. La branche « avertissement » de la moulinette ne sert donc que
# pour ce que -Werror ne couvre pas, les #warning et les notes du compilateur.

set -uo pipefail

ICI="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MOULI="$ICI/moulinette.sh"
JEUX="$ICI/selftest"

echecs=0

verdict() {
    local jeu="$1" exercice="$2" attendu="$3" motif="${4:-}"
    local sortie

    sortie="$("$MOULI" --no-color -s "$JEUX/$jeu" -e "$exercice" 2>&1)"

    if ! grep -q "\[$attendu\]  $exercice" <<< "$sortie"; then
        echo "ECHEC  $jeu / $exercice : verdict [$attendu] attendu"
        echo "$sortie" | sed -n '/serie/,/---/p' | sed 's/^/         /'
        echecs=$((echecs + 1))
        return
    fi

    if [ -n "$motif" ] && ! grep -qi -- "$motif" <<< "$sortie"; then
        echo "ECHEC  $jeu / $exercice : le message devait mentionner \"$motif\""
        echo "$sortie" | grep -- "$exercice" | sed 's/^/         /'
        echecs=$((echecs + 1))
        return
    fi

    echo "ok     $jeu / $exercice -> [$attendu]"
}

echo
echo "auto-test de la moulinette"
echo

verdict accepte         a00 OK
verdict refuse-compile  c00 KO "unused variable"
verdict refuse-proto    c00 KO prototype
verdict refuse-symbole  c00 KO "appel non autorise"
verdict refuse-test     c02 KO test
verdict refuse-analyse  an00   KO "refuse la reponse"
verdict refuse-analyse  an03   KO "identique a l'original"
verdict refuse-prediction pr00 KO incorrecte

# Un exercice non rendu doit etre neutre, et bloquant sous --exiger-tout.
if "$MOULI" --no-color -s "$JEUX/accepte" -e d03 >/dev/null 2>&1; then
    echo "ok     accepte / d03 -> non rendu, neutre"
else
    echo "ECHEC  un exercice non rendu ne doit pas faire echouer la moulinette"
    echecs=$((echecs + 1))
fi

if "$MOULI" --no-color -s "$JEUX/accepte" -e d03 --exiger-tout >/dev/null 2>&1; then
    echo "ECHEC  --exiger-tout doit faire echouer sur un exercice non rendu"
    echecs=$((echecs + 1))
else
    echo "ok     accepte / d03 -> bloquant sous --exiger-tout"
fi

echo
if [ "$echecs" -gt 0 ]; then
    echo "$echecs verification(s) en echec"
    exit 1
fi
echo "la moulinette detecte bien les huit classes de faute"
exit 0
