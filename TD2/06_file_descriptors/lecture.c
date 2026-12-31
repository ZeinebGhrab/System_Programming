#include <unistd.h>
#include <fcntl.h>
#include "utils.h"

int main() {
    char buffer[4];

    // Ouvrir le fichier en lecture
    int fd = open("donnees.txt", O_RDONLY);
    exit_if(fd == -1, "open");

    // Lire 4 octets
    ssize_t n = read(fd, buffer, 4);
    exit_if(n == -1, "read");

    // Vérifier qu'on a bien lu 4 octets
    exit_if(n != 4, "lecture incomplete");

    // Afficher les 4 octets
    ssize_t written = write(STDOUT_FILENO, buffer, n);
    exit_if(written == -1, "write");

    close(fd);

    return 0;
}
