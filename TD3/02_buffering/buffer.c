#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Chaînes par défaut
#ifndef CHAINE1
#define CHAINE1 "Hello"
#endif

#ifndef CHAINE2
#define CHAINE2 " World!"
#endif

int main(void)
{
    // Première écriture
#ifdef UTILISER_FPRINTF1

    #ifdef UTILISER_SORTIE_ERREUR1
        fprintf(stderr, "%s", CHAINE1);
    #else
        fprintf(stdout, "%s", CHAINE1);
    #endif

#else

    #ifdef UTILISER_SORTIE_ERREUR1
        write(2, CHAINE1, sizeof(CHAINE1) - 1);
    #else
        write(1, CHAINE1, sizeof(CHAINE1) - 1);
    #endif

#endif

    sleep(3);

    // Deuxième écriture
#ifdef UTILISER_FPRINTF2

    #ifdef UTILISER_SORTIE_ERREUR2
        fprintf(stderr, "%s", CHAINE2);
    #else
        fprintf(stdout, "%s", CHAINE2);
    #endif

#else

    #ifdef UTILISER_SORTIE_ERREUR2
        write(2, CHAINE2, sizeof(CHAINE2) - 1);
    #else
        write(1, CHAINE2, sizeof(CHAINE2) - 1);
    #endif

#endif

    // Terminaison
#ifdef UTILISER__EXIT
    _exit(0);
#else
    exit(0);
#endif
}
