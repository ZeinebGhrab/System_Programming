
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pipeline_common.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr,
                "Usage: %s commande1 arg1 -- commande2 arg2 ...\n",
                argv[0]);

        return EXIT_FAILURE;
    }

    // Maximum possible number of commandes
    char ***commandes = calloc((size_t)argc, sizeof(char **));

    if (commandes == NULL) {
        perror("calloc");
        return EXIT_FAILURE;
    }

    int nb_commandes = 0;
    int debut = 1;

    // Découpage avec le séparateur --
    for (int i = 1; i <= argc; i++) {

        if (i == argc || strcmp(argv[i], "--") == 0) {

            // Vérifier qu'une commande n'est pas vide
            if (i == debut) {
                fprintf(stderr, "Commande vide détectée\n");
                free(commandes);
                return EXIT_FAILURE;
            }

            // Terminer le tableau d'arguments
            if (i < argc)
                argv[i] = NULL;

            commandes[nb_commandes++] = &argv[debut];

            debut = i + 1;
        }
    }

    // Exécuter le pipeline
    int status = run_pipeline(commandes, nb_commandes);

    free(commandes);

    return status;
}

/*
gcc -Wall -Wextra pipeline_args.c -o pipeline_args
./pipeline_args ls -l -- grep toto -- wc -l 
Équivalent à :
ls -l | grep toto | wc -l
*/