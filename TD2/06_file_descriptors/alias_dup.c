
#include <unistd.h>
#include <fcntl.h>
#include "utils.h"

int main() {
    char buffer[4];

    // Ouvrir le fichier
    int fd1 = open("donnees.txt", O_RDONLY);
    exit_if(fd1 == -1, "open");

    // Première lecture
    ssize_t n = read(fd1, buffer, 4);
    exit_if(n == -1, "read");
    exit_if(n != 4, "lecture incomplete");

    write(STDOUT_FILENO, buffer, n);

    // Dupliquer le descripteur
    int fd2 = dup(fd1);
    exit_if(fd2 == -1, "dup");

    // Deuxième lecture avec le descripteur dupliqué
    n = read(fd2, buffer, 4);
    exit_if(n == -1, "read");
    exit_if(n != 4, "lecture incomplete");

    write(STDOUT_FILENO, buffer, n);

    close(fd1);
    close(fd2);

    return 0;
}

/*
Pourquoi obtient-on abcdefgh cette fois ?

Parce que dup() partage la même position de lecture entre les deux descripteurs.
- fd1 lit abcd : position = 4.
- dup(fd1) crée fd2 : position partagée = 4.
- fd2 lit les 4 octets suivants : efgh.
- La position partagée devient 8.

La différence fondamentale :
- open() : crée une nouvelle description de fichier ouvert, donc une position indépendante.
- dup() : crée un nouveau descripteur, mais partage la même description et donc la même position.
*/