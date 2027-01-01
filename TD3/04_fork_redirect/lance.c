
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include "utils.h"

int main(int argc, char *argv[]) {

    // Vérification des arguments
    if (argc < 3) {
        fprintf(stderr, "Usage : %s sortie commande arg1 arg2 ...\n", argv[0]);
        return 1;
    }

    // 1. Afficher la commande à exécuter avec write()
    for (int i = 2; i < argc; i++) {
        write(STDOUT_FILENO, argv[i], strlen(argv[i]));
        if (i < argc - 1)
            write(STDOUT_FILENO, " ", 1);
    }
    write(STDOUT_FILENO, "\n", 1);

    fflush(stdout);

    // 2. Création du processus fils
    pid_t pid = fork();
    exit_if(pid == -1, "fork");

    if (pid == 0) {

        // 3. Redirection de stdout vers le fichier sortie

        int fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
        exit_if(fd == -1, "open");

        if (dup2(fd, STDOUT_FILENO) == -1) {
            perror("dup2");
            exit(EXIT_FAILURE);
        }

        close(fd);

        // Exécution de la commande
        execvp(argv[2], &argv[2]);

        // Exécuté uniquement si execvp échoue
        perror("execvp");
        exit(EXIT_FAILURE);

    }
    else {

        // 4. Le parent attend la terminaison du fils
        int status;

        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }

        // Analyse du statut
        if (WIFEXITED(status)) {
            printf("Terminaison normale : code %d\n",
                   WEXITSTATUS(status));

        } else if (WIFSIGNALED(status)) {
            printf("Terminaison par signal : %d\n",
                   WTERMSIG(status));

            if (WTERMSIG(status) == SIGSEGV)
                printf("Segmentation fault détecté.\n");

            if (WTERMSIG(status) == SIGBUS)
                printf("Bus error détectée.\n");
        }
    }

    return 0;
}
