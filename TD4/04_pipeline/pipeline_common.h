
#ifndef PIPELINE_COMMON_H
#define PIPELINE_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

/*
Cette fonction reçoit deux paramètres :
- commandes : un tableau contenant les commandes à exécuter et leurs arguments.
- nb_commandes : le nombre de commandes.
*/
static int run_pipeline(char ***commandes, int nb_commandes)
{
    if (nb_commandes <= 0) {
        fprintf(stderr, "Aucune commande fournie\n");
        return EXIT_FAILURE;
    }

    // On réserve un tableau pour enregistrer les PID des processus enfants.
    pid_t *pids = calloc((size_t)nb_commandes, sizeof(pid_t));
    // Cela permettra au parent d'attendre chaque processus avec waitpid().

    if (pids == NULL) {
        perror("calloc");
        return EXIT_FAILURE;
    }

    int precedent = -1;
    /*
    Cette variable conserve le descripteur de lecture du pipe précédent.
    Au début, il n'y a pas de pipe précédent, donc on met -1.
    */

    // Création des processus
    for (int i = 0; i < nb_commandes; i++) {

        int suivant[2] = {-1, -1};

        // Créer un tube sauf pour la dernière commande
        if (i < nb_commandes - 1) {
            if (pipe(suivant) == -1) {
                perror("pipe");
                free(pids);
                return EXIT_FAILURE;
            }
        }
        /*
        On crée un pipe uniquement si ce n'est pas la dernière commande.
        Parce que chaque commande doit transmettre sa sortie à la commande suivante, sauf la dernière.
        */

        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            free(pids);
            return EXIT_FAILURE;
        }

        if (pid == 0) {
            // PROCESSUS ENFANT

            // Connecter stdin au tube précédent
            if (precedent != -1) {
                if (dup2(precedent, STDIN_FILENO) == -1) {
                    perror("dup2 stdin");
                    _exit(127);
                }
            }

            // Connecter stdout au tube suivant
            if (i < nb_commandes - 1) {
                // Le descripteur stdin (0) va maintenant lire depuis le pipe précédent.
                /*
                Avant dup2 :
                   stdin (0)  → clavier
                   precedent  → pipe 1
                Après dup2 :
                   stdin (0)  → pipe 1
                */
                if (dup2(suivant[1], STDOUT_FILENO) == -1) {
                    perror("dup2 stdout");
                    _exit(127);
                }
                /*
                Cette partie concerne toutes les commandes sauf la dernière.
                Par défaut, stdout (descripteur 1) affiche les résultats dans le terminal.
                Mais ici, on veut envoyer les résultats dans le pipe suivant.
                Avant dup2 :
                    stdout (1) → terminal
                    suivant[1] → pipe 1
                Après dup2 :
                    stdout (1) → pipe 1
                */
            }

            // Fermer les descripteurs originaux
            if (precedent != -1)
                close(precedent);

            if (i < nb_commandes - 1) {
                close(suivant[0]);
                close(suivant[1]);
            }

            // Exécuter la commande
            execvp(commandes[i][0], commandes[i]);
            /*
            C'est ici que la commande est réellement exécutée.
            */

            perror("execvp");
            _exit(127);
        }

        // PROCESSUS PARENT

        pids[i] = pid;

        // Fermer le tube précédent
        if (precedent != -1)
            close(precedent);

        // Le parent n'écrit pas dans le tube suivant
        if (i < nb_commandes - 1) {
            close(suivant[1]);
            precedent = suivant[0];
        }
    }

    // Fermer le dernier descripteur de lecture
    if (precedent != -1)
        close(precedent);

    // Attendre tous les processus
    int dernier_status = 0;

    for (int i = 0; i < nb_commandes; i++) {

        int status;
        pid_t result;

        do {
            result = waitpid(pids[i], &status, 0);
        } while (result == -1 && errno == EINTR);

        if (result == -1) {
            perror("waitpid");
            free(pids);
            return EXIT_FAILURE;
        }

        // Seul le statut de la dernière commande nous intéresse
        if (i == nb_commandes - 1)
            dernier_status = status;
    }

    free(pids);

    // Analyser le statut du dernier processus
    if (WIFEXITED(dernier_status)) {

        return WEXITSTATUS(dernier_status);

    } else if (WIFSIGNALED(dernier_status)) {

        fprintf(stderr,
                "La dernière commande a été interrompue par le signal %d\n",
                WTERMSIG(dernier_status));

        return EXIT_FAILURE;
    }

    fprintf(stderr, "Terminaison anormale de la dernière commande\n");

    return EXIT_FAILURE;
}

#endif


/*
Exemple concret avec trois commandes
Voici comment évoluent les descripteurs :
Itération	  Commande	     precedent	       suivant
0	            ls -l	         -1	            Pipe 1
1	          grep ".c"	    Lecture pipe 1	    Pipe 2
2	            wc -l	    Lecture pipe 2	    Aucun
*/

/*
=== Simulation complète : ls | grep | wc ===
Voici une vue simplifiée de ce qui se passe :
Le parent construit progressivement le pipeline
1. Première itération
   - Création du pipe 1.
   - fork() crée le processus 1.
   - L'enfant connecte stdout au pipe 1.
   - Il exécute ls -l.
   - Le parent conserve la lecture du pipe 1.
2. Deuxième itération
   - Création du pipe 2.
   - fork() crée le processus 2.
   - L'enfant connecte stdin au pipe 1.
   - Il connecte stdout au pipe 2.
   - Il exécute grep ".c".
   - Le parent conserve la lecture du pipe 2.
3. Troisième itération
   - fork() crée le processus 3.
   - L'enfant connecte stdin au pipe 2.
   - stdout reste connecté au terminal.
   - Il exécute wc -l.
4. Fin
   - Le parent ferme ses descripteurs restants.
   - Il attend les trois enfants.
   - Il retourne le statut de wc.
*/