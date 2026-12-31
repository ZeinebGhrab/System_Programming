#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>
#include "utils.h"

#define BUFFER_SIZE 256

int main() {

    // Ouvrir la FIFO en écriture
    int fd = open("versserveur", O_WRONLY);
    exit_if(fd == -1, "open");

    char buffer[BUFFER_SIZE];
    ssize_t len_read;

    while (1) {

        // Lire depuis le clavier
        len_read = read(STDIN_FILENO, buffer, BUFFER_SIZE);
        exit_if(len_read == -1, "read");

        // Fin de l'entrée standard
        if (len_read == 0) {
            break;
        }

        // Envoyer les données dans la FIFO
       ssize_t rc = write(fd,buffer, len_read);

            exit_if(rc == -1, "write");
    }

    close(fd);

    return 0;
}
