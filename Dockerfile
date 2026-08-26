# Image de correction : Debian stable, chaine gcc complete, outils d'analyse.
#
#   docker build -t segfault-club-moulinette .
#   docker run --rm -v "$PWD:/work" segfault-club-moulinette
#
# Le depot est monte sur /work en lecture seule cote logique : la moulinette
# ne compile que dans un repertoire temporaire interne.

FROM debian:stable-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        binutils \
        file \
        gdb \
        ltrace \
        strace \
        valgrind \
        xxd \
        ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work

ENTRYPOINT ["/work/moulinette/moulinette.sh"]
CMD ["--no-color"]
