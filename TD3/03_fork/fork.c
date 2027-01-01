
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    // Afficher le PID du processus initial
    printf("PID initial : %d", getpid());

    // Vider le buffer avant fork()
    fflush(stdout);

    // Créer le processus enfant
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // Processus enfant
        printf("\nPID enfant : %d\n", getpid());
        printf("PID parent : %d\n", getppid());
    }

    // Processus parent : aucun affichage
    wait(NULL);

    return EXIT_SUCCESS;
}
