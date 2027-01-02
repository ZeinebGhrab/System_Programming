#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include "utils.h"

#define BUFFER_SIZE 1024
#define CH "Hello World"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s nombre_messages\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Conversion de l'argument
    char *end;
    long nb_messages = strtol(argv[1], &end, 10);

    if (end == argv[1] || *end != '\0' || nb_messages < 0) {
        fprintf(stderr, "Nombre de messages invalide\n");
        return EXIT_FAILURE;
    }

    int fd[2];
    ssize_t wr;
    char buffer[BUFFER_SIZE];

    // 1. Création du pipe
    exit_if(pipe(fd) == -1, "pipe");

    // 2. Création du processus fils
    pid_t pid = fork();
    exit_if(pid == -1, "fork");

    if (pid == 0) {

        // FILS : lecture du pipe
        exit_if(close(fd[1]) == -1, "close");

        ssize_t total = 0;

        while ((wr = read(fd[0], buffer, sizeof(buffer))) > 0) {

            total += wr;

            ssize_t written = 0;

            while (written < wr) {
                ssize_t n = write(STDOUT_FILENO,
                                  buffer + written,
                                  wr - written);

                exit_if(n <= 0, "write");
                written += n;
            }
        }

        exit_if(wr == -1, "read");

        fprintf(stderr,
                "\nJe suis le fils, j'ai lu %ld octets et je quitte.\n",
                (long)total);

        exit_if(close(fd[0]) == -1, "close");

        exit(EXIT_SUCCESS);

    } else {

        // PÈRE : écriture dans le pipe
        exit_if(close(fd[0]) == -1, "close");

        ssize_t total = 0;
        size_t len = strlen(CH);

        for (long i = 0; i < nb_messages; i++) {

            size_t written = 0;

            while (written < len) {

                ssize_t n = write(fd[1],
                                  CH + written,
                                  len - written);

                exit_if(n <= 0, "write");
                written += n;
            }

            total += written;
        }

        fprintf(stderr,
                "Je suis le père, j'ai écrit %ld octets et je quitte.\n",
                (long)total);

        // Fermeture : le fils recevra EOF
        exit_if(close(fd[1]) == -1, "close");

        // Attendre le fils
        exit_if(waitpid(pid, NULL, 0) == -1, "waitpid");
    }

    return EXIT_SUCCESS;
}


/*
Pourquoi fermer les extrémités inutilisées ?
C'est essentiel !
- Le père n'utilise pas fd[0], donc il le ferme.
- Le fils n'utilise pas fd[1], donc il le ferme.
Surtout, lorsque le père ferme fd[1] et qu'il ne reste aucun autre descripteur d'écriture ouvert, le fils reçoit read() == 0.

C'est le signal de fin de communication (EOF).
*/


/*
Comprendre le problème de blocage
C'est la partie la plus importante de cet exercice.

Un tube possède une capacité limitée.

Si le père écrit beaucoup de données sans que le fils les lise, le tube finit par être plein.

Que se passe-t-il ?
- Le père appelle write().
- Le tube est plein.
- write() bloque en attendant que de l'espace se libère.
- Le fils peut avoir terminé sa lecture et être sorti.
On peut donc se retrouver avec un programme bloqué.
*/

/*
Pourquoi un blocage peut-il survenir ?
Un pipe possède une capacité limitée dans le noyau Linux.

Imaginons que sa capacité soit de 65 536 octets (64 Ko), à titre d'exemple.

Dans ton programme :
- Le père écrit Hello World (11 octets) plusieurs fois.
- Le fils lit les données dans le pipe par blocs de 1024 octets.
Supposons que le père soit beaucoup plus rapide que le fils.

Quand le pipe est plein :
Le père est suspendu dans write() en attendant que le fils lise des données et libère de la place.

Pendant que le père attend, le fils exécute : read(fd[0], buffer, sizeof(buffer));
Le fils récupère les données, ce qui libère de l'espace dans le pipe.

Le père peut alors reprendre son écriture.

Les deux processus travaillent donc ensemble.

Dans quel cas aurait-on un vrai deadlock ?
Imaginons que le fils ne lise plus le pipe :
if (pid == 0) {

    close(fd[1]);

    // Le fils ne lit rien !
    sleep(1000);

}
Et que le père continue à écrire :
for (int i = 0; i < 1000000; i++) {
    write(fd[1], CH, strlen(CH));
}
Le scénario devient :
    1. Le père remplit le pipe.
    2. Le pipe est plein.
    3. Le père appelle write() et bloque.
    4. Le fils ne lit rien.
    5. Le père ne peut plus avancer.
Dans cet exemple, le père peut rester bloqué jusqu'à ce que le fils lise des données ou ferme son descripteur 
de lecture. Ce n'est pas nécessairement un deadlock permanent si le fils finit par terminer après son sleep().

Un véritable deadlock peut apparaître si les deux processus attendent chacun une action de l'autre sans 
qu'aucun ne puisse progresser.

*/