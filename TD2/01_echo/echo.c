#include <unistd.h>
#include <string.h>
#include "utils.h"

int main(int argc, char *argv[]) {
    ssize_t n;

    // On commence à argv[1], car argv[0] contient le nom du programme
    for (int i = 1; i < argc; i++) {

        n = write(STDOUT_FILENO, argv[i], strlen(argv[i])); // strlen() calcule le nombre d'octets de chaque argument.
        exit_if(n == -1, "write");

        if (i < argc - 1) {
            n = write(STDOUT_FILENO, " ", 1);
            exit_if(n == -1, "write");
        }
    }

    n = write(STDOUT_FILENO, "\n", 1);
    exit_if(n == -1, "write");

    return 0;
}


/*
ssize_t write(int fd, const void *buf, size_t count);

- fd : descripteur du fichier (1 = sortie standard).
- buf : adresse des données à écrire.
- count : nombre d'octets à écrire.
- Valeur de retour :
  - nombre d'octets réellement écrits si succès ;
  - -1 en cas d'erreur.
*/

/*
--- Test ---
gcc echo.c utils.c -o echo
./echo Bonjour tout le monde
*/