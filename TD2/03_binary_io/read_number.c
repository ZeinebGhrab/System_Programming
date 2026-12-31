
#include <unistd.h>
#include <stdio.h>
#include "utils.h"

int main() {
    /*
    On déclare deux variables pour recevoir les données :
        - n va recevoir la valeur 5.
        - nb va recevoir la valeur 8.
    */
    long n;
    ssize_t nb;

    // Envoie 5 puis 8 en binaire.
    ssize_t r = read(STDIN_FILENO, &n, sizeof(n));
    exit_if(r == -1, "read");

    if (r != sizeof(n)) {
        fprintf(stderr, "Erreur : lecture incomplete du long\n");
        return 1;
    }

   r = read(STDIN_FILENO, &nb, sizeof(nb));
    exit_if(r == -1, "read");

    if (r != sizeof(nb)) {
        fprintf(stderr, "Erreur : lecture incomplete de ssize_t\n");
        return 1;
    }
    
    printf("Valeur lue : %ld\n", n);
    printf("Nombre d'octets ecrits : %ld\n", (long) nb);

    return 0;
}

/*
Compiler : gcc read_number.c utils.c -o read_number
Exécuter : ./write_number | ./read_number
*/

/*
Explication :
- Le programme write_number envoie des données binaires dans le tube (pipe).
- Le programme read_number récupère ces données.
- Le premier read() récupère le long.
- Le deuxième read() récupère le ssize_t.
- printf() affiche les valeurs sous forme de texte.
*/