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
#include <sys/wait.h>
#include "utils.h"

#define BUFFER_SIZE 256

int main() {

    int fd_write = open("versserveur", O_WRONLY);
    exit_if(fd_write == -1, "open versserveur");

    int fd_read = open("versclient", O_RDONLY);
    exit_if(fd_read == -1, "open versclient");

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
Cette version fonctionne en alternant émission et réception. 
Elle n'est pas simultanée : il faut d'abord envoyer un message, puis recevoir une réponse.
*/
/*
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include "utils.h"

#define BUFFER_SIZE 256

int main() {

    int fd_write = open("versserveur", O_WRONLY);
    exit_if(fd_write == -1, "open versserveur");

    int fd_read = open("versclient", O_RDONLY);
    exit_if(fd_read == -1, "open versclient");

    char buffer[BUFFER_SIZE];
    ssize_t n;

    while (1) {

        // Envoyer un message
        printf("Client > ");
        fflush(stdout);

        n = read(STDIN_FILENO, buffer, BUFFER_SIZE);
        exit_if(n == -1, "read");

        if (n == 0) break;

        exit_if(write(fd_write, buffer, n) == -1, "write");

        // Recevoir la réponse
        n = read(fd_read, buffer, BUFFER_SIZE);
        exit_if(n == -1, "read");

        if (n == 0) break;

        write(STDOUT_FILENO, buffer, n);
    }

    close(fd_write);
    close(fd_read);

    return 0;
}
*/

/*
Limitation : cette version impose un échange alterné. Le client attend une réponse après chaque message. 
Elle ne permet pas de recevoir spontanément un message pendant que l'utilisateur écrit.
*/