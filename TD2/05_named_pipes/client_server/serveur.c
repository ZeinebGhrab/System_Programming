#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>
#include "utils.h"

#define BUFFER_SIZE 256

int main() {

    // 1. Création de la FIFO
    exit_if(mknod("versserveur", S_IFIFO | 0666, 0) == -1, "mknod");


    // 2. Ouverture en lecture
    int fd = open("versserveur", O_RDONLY);
    exit_if(fd == -1, "open");

    // 3. Lecture de la FIFO  et 4. écriture sur stdout

    char buffer[BUFFER_SIZE];
    ssize_t len_read, len_write;

    while (1) {

        // Lire depuis le clavier
        len_read = read(fd, buffer, BUFFER_SIZE);
        exit_if(len_read == -1, "read");

        // Fin de l'entrée standard
        if (len_read == 0) {
            break;
        }
      
        // écriture sur stdout
        len_write = write(STDOUT_FILENO, buffer, len_read);
        exit_if(len_write == -1, "write");


    }

    close(fd);

    return 0;
}

/*
Terminal 1 : serveur
gcc serveur.c utils.c -o serveur
rm -f versserveur
./serveur


En attente d'un client
Terminal 2 : client
gcc client.c utils.c -o client
./client


Saisis :
Bonjour serveur !
Comment ça va ?


Résultat dans le terminal 1
Bonjour serveur !
Comment ça va ?
*/