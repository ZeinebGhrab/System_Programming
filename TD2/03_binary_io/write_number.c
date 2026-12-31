#include <unistd.h>
#include <stdio.h>
#include "utils.h"

int main() {
    long n = 5;

    ssize_t nb = write(STDOUT_FILENO, &n, sizeof(long));
    exit_if(nb == -1, "write");

    ssize_t result = write(STDOUT_FILENO, &nb, sizeof(nb));
    exit_if(result == -1, "write");

    return 0;
}

/*
--- Exécution
./write_number
---
On n'obtient pas le caractère 5 lisible à l'écran.

Pourquoi ?

Parce que write() écrit le contenu binaire de la variable en mémoire, et non sa représentation textuelle.

Sur une machine 64 bits classique :
- long occupe 8 octets.
- ssize_t occupe également 8 octets.
- La valeur 5 est représentée en binaire par 05 00 00 00 00 00 00 00 sur une machine little-endian.
Le deuxième appel écrit la valeur 8, qui représente le nombre d'octets écrits par le premier appel.


--- Observation avec od
./write_number | od -x
---
0000000 0005 0000 0000 0000 0008 0000 0000 0000
0000020

Interprétation :
- 0005 : valeur 5.
- Les zéros suivants complètent le long.
- 0008 : nombre d'octets écrits par le premier appel.
- Les autres zéros complètent la représentation de ssize_t.
Attention : le résultat dépend de l'architecture et de l'endianness de la machine.
*/




/*
- write() et read() sont des appels système qui demandent au noyau d'effectuer une opération.
- perror() est une fonction de bibliothèque qui facilite l'affichage des erreurs.
*/