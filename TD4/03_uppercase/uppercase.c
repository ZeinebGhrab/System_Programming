/*
Son objectif est simple :
1. Le père exécute la commande ps.
2. La sortie de ps est envoyée dans un pipe.
3. Le fils récupère les données depuis le pipe.
4. Le fils transforme tous les caractères en majuscules.
5. Le fils affiche le résultat sur le terminal.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>

#define BUFFER_SIZE 500

int main(void)
{
    int tube[2];

    if (pipe(tube) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // ==========================
        // PROCESSUS FILS
        // ==========================

        close(tube[1]);

        char buffer[BUFFER_SIZE];
        ssize_t n;

        // Lecture continue du tube
        while ((n = read(tube[0], buffer, sizeof(buffer))) > 0) {

            // Conversion en majuscules
            for (ssize_t i = 0; i < n; i++) {
                buffer[i] = (char)toupper((unsigned char)buffer[i]);
            }

            // Affichage sur stdout
            ssize_t offset = 0;

            while (offset < n) {
                ssize_t w = write(STDOUT_FILENO,
                                  buffer + offset,
                                  (size_t)(n - offset));

                if (w == -1) {
                    perror("write");
                    close(tube[0]);
                    _exit(EXIT_FAILURE);
                }

                offset += w;
            }
        }

        if (n == -1)
            perror("read");

        close(tube[0]);

        _exit(n == -1 ? EXIT_FAILURE : EXIT_SUCCESS);
    }
    else {
        // ==========================
        // PROCESSUS PÈRE
        // ==========================

        close(tube[0]);

        // Rediriger stdout vers le tube
        if (dup2(tube[1], STDOUT_FILENO) == -1) {    //dup2(ancien_fd, nouveau_fd);
            perror("dup2");
            close(tube[1]);
            waitpid(pid, NULL, 0);
            return EXIT_FAILURE;
        }

        close(tube[1]);

        // Exécuter ps
        execlp("ps", "ps", NULL);
        /*
        execlp() est une fonction de la famille exec qui permet d'exécuter un autre programme en remplaçant 
        le programme actuellement exécuté par le processus.
        Elle reçoit :
            - file : le nom du programme à exécuter.
            - arg0 : le premier argument du nouveau programme (généralement son nom).
            - ... : les arguments supplémentaires.
            - NULL : indique la fin de la liste des arguments.
        */

        // Exécuté uniquement si execlp échoue
        perror("execlp");

        _exit(127);
    }
}
