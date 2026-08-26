#!/usr/bin/awk -f
#
# Compte les lignes de chaque corps de fonction et signale celles qui depassent
# la limite. Passer la limite avec -v limite=25.
#
# Approximation assumee : les accolades situees dans un commentaire multiligne
# ne sont pas suivies. Le controle est indicatif par defaut, et ne bloque que
# si la moulinette est lancee avec --strict-norme.

function nettoie(s) {
    gsub(/\\./, "", s)          # sequences d'echappement
    gsub(/"[^"]*"/, "", s)      # litteraux chaine
    gsub(/'[^']*'/, "", s)      # litteraux caractere
    sub(/\/\/.*/, "", s)        # commentaire de fin de ligne
    return s
}

BEGIN { if (limite == 0) limite = 25 }

{
    l = nettoie($0)
    ouvre = gsub(/\{/, "", l)
    ferme = gsub(/\}/, "", l)

    if (prof == 0 && ouvre > 0) {
        sig = l
        if (sig !~ /\(/ && derniere ~ /\(/)
            sig = derniere
        if (sig ~ /\(/ && sig !~ /^[ \t]*(typedef|struct|union|enum)[ \t]/) {
            nom = sig
            sub(/\(.*$/, "", nom)
            gsub(/[^A-Za-z0-9_]+$/, "", nom)
            sub(/^.*[^A-Za-z0-9_]/, "", nom)
            if (nom != "") {
                dans = 1
                debut = NR
                courant = nom
            }
        }
    }

    prof += ouvre - ferme

    if (dans && prof <= 0) {
        n = NR - debut + 1
        if (n > limite)
            printf "%s:%d: la fonction %s fait %d lignes (limite %d)\n",
                   FILENAME, debut, courant, n, limite
        dans = 0
        prof = 0
    }

    if (l ~ /[^ \t]/)
        derniere = l
}
