
#include <unistd.h>
#include <stdio.h>
#include "utils.h"

int main() {

    struct nopad s;

    ssize_t r = read(STDIN_FILENO, &s, sizeof(s));
    exit_if(r == -1, "read");
    
    printf("c1 = %c\n", s.c1);
    printf("l  = %ld\n", s.l);
    printf("c2 = %c\n", s.c2);

    printf("Taille de la structure : %zu octets\n", sizeof(struct nopad));
    /*
    Pourquoi 24 octets alors que les données occupent seulement 10 octets ?
    C'est à cause du padding (remplissage mémoire).
    Le compilateur ajoute des octets inutilisés pour respecter les contraintes d'alignement des données.
    */

    return 0;
}

/*
./write_struct | ./read_struct
*/

/*
Regardons chaque étape :

Étape 1 : c1
char c1;


Il occupe 1 octet.

Adresse : 1000.

Étape 2 : l
long l;


Un long doit commencer à une adresse multiple de 8.

Après c1, la prochaine adresse disponible est 1001.

Mais 1001 n'est pas divisible par 8 !

Le compilateur ajoute donc 7 octets de padding pour commencer l à l'adresse 1008.

Étape 3 : c2
char c2;


Le long occupe les adresses 1008 à 1015.

Le caractère c2 vient ensuite à l'adresse 1016.

Il occupe 1 octet.

Étape 4 : padding final

La structure doit avoir une taille multiple de son alignement maximal, ici 8.

Après c2, on arrive à 17 octets utilisés.

Il faut ajouter 7 octets pour atteindre 24.
*/