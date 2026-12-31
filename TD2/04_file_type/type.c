
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include "utils.h"

int main() {
    struct stat st;

    // Récupérer les informations de l'entrée standard
    exit_if(fstat(STDIN_FILENO, &st) == -1, "fstat");

    // Identifier le type du fichier
    if (S_ISREG(st.st_mode)) {
        printf("Entree standard : fichier regulier\n");
    }
    else if (S_ISDIR(st.st_mode)) {
        printf("Entree standard : repertoire\n");
    }
    else if (S_ISFIFO(st.st_mode)) {
        printf("Entree standard : FIFO (pipe)\n");
    }
    else if (S_ISCHR(st.st_mode)) {
        printf("Entree standard : peripherique caractere (terminal)\n");
    }
    else if (S_ISBLK(st.st_mode)) {
        printf("Entree standard : peripherique bloc\n");
    }
    else if (S_ISSOCK(st.st_mode)) {
        printf("Entree standard : socket\n");
    }
    else {
        printf("Type inconnu\n");
    }

    return 0;
}
