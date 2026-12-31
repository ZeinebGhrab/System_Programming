// =============  Version avec fork()  =============
/*
Ici, chaque programme crée deux processus :
- Parent : réception des messages.
- Fils : émission des messages.
*/

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "utils.h"

#define BUFFER_SIZE 256

int main() {

    if (mkfifo("versserveur", 0666) == -1) {
        perror("mkfifo versserveur");
        return 1;
    }

    if (mkfifo("versclient", 0666) == -1) {
        perror("mkfifo versclient");
        return 1;
    }

    int fd_read = open("versserveur", O_RDONLY);
    exit_if(fd_read == -1, "open versserveur");

    int fd_write = open("versclient", O_WRONLY);
    exit_if(fd_write == -1, "open versclient");

    pid_t pid = fork();
    exit_if(pid == -1, "fork");

    char buffer[BUFFER_SIZE];
    ssize_t n;

    if (pid == 0) {

        // FILS : envoyer les messages
        close(fd_read);

        while ((n = read(STDIN_FILENO, buffer, BUFFER_SIZE)) > 0) {
            if (write(fd_write, buffer, n) == -1) {
                perror("write");
                break;
            }
        }

        close(fd_write);
        exit(0);

    } else {

        // PARENT : recevoir les messages
        close(fd_write);

        while ((n = read(fd_read, buffer, BUFFER_SIZE)) > 0) {
            if (write(STDOUT_FILENO, buffer, n) == -1) {
                perror("write");
                break;
            }
        }

        close(fd_read);
        wait(NULL);
    }

    return 0;
}







// ============= Version sans fork() =============
/*
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include "utils.h"

#define BUFFER_SIZE 256

int main() {

    // Création des FIFO
    if (mkfifo("versserveur", 0666) == -1) {
        perror("mkfifo versserveur");
        return 1;
    }

    if (mkfifo("versclient", 0666) == -1) {
        perror("mkfifo versclient");
        return 1;
    }

    int fd_read = open("versserveur", O_RDONLY);
    exit_if(fd_read == -1, "open versserveur");

    int fd_write = open("versclient", O_WRONLY);
    exit_if(fd_write == -1, "open versclient");

    char buffer[BUFFER_SIZE];
    ssize_t n;

    while (1) {

        // Recevoir le message
        n = read(fd_read, buffer, BUFFER_SIZE);
        exit_if(n == -1, "read");

        if (n == 0) break;

        write(STDOUT_FILENO, buffer, n);

        // Répondre
        printf("Serveur > ");
        fflush(stdout);

        n = read(STDIN_FILENO, buffer, BUFFER_SIZE);
        exit_if(n == -1, "read");

        if (n == 0) break;

        exit_if(write(fd_write, buffer, n) == -1, "write");
    }

    close(fd_read);
    close(fd_write);

    return 0;
}
*/




/*
la création côté serveur est un choix d'organisation (centralisation de l'initialisation), pas une contrainte imposée par Linux. 
Le client pourrait aussi créer une FIFO si l'architecture du programme le prévoyai
*/