
#include <unistd.h>
#include <fcntl.h>
#include "utils.h"

int main() {
    char buffer[4];

    // Premier open
    int fd1 = open("donnees.txt", O_RDONLY);
    exit_if(fd1 == -1, "open");

    // Première lecture
    ssize_t n = read(fd1, buffer, 4);
    exit_if(n == -1, "read");
    exit_if(n != 4, "lecture incomplete");

    write(STDOUT_FILENO, buffer, n);

    // Deuxième open du même fichier
    int fd2 = open("donnees.txt", O_RDONLY);
    exit_if(fd2 == -1, "open");

    // Deuxième lecture
    n = read(fd2, buffer, 4);
    exit_if(n == -1, "read");
    exit_if(n != 4, "lecture incomplete");

    write(STDOUT_FILENO, buffer, n);

    close(fd1);
    close(fd2);

    return 0;
}

/*
Pourquoi obtient-on abcdabcd ?

Parce que chaque appel à open() crée une nouvelle description de fichier ouvert, avec sa propre position de lecture.
- fd1 commence à la position 0.
- fd1 lit 4 octets : abcd. Sa position devient 4.
- fd2 est ouvert indépendamment : sa position commence à 0.
- fd2 lit donc également abcd.
*/