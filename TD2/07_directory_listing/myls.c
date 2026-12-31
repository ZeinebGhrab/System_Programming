
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define PATH_SIZE 4096

// Retourne le caractère correspondant au type du fichier
char get_type(mode_t mode) {

    if (S_ISREG(mode))
        return '-';

    if (S_ISDIR(mode))
        return 'd';

    if (S_ISLNK(mode))
        return 'l';

    if (S_ISFIFO(mode))
        return 'p';

    if (S_ISSOCK(mode))
        return 's';

    if (S_ISCHR(mode))
        return 'c';

    if (S_ISBLK(mode))
        return 'b';

    return '?';
}

// Affiche le contenu d'un répertoire
void myls(const char *path) {

    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    struct stat st;

    char fullpath[PATH_SIZE];

    while ((entry = readdir(dir)) != NULL) {

        // Construction du chemin complet
        int n = snprintf(fullpath, sizeof(fullpath),
                         "%s/%s", path, entry->d_name);

        if (n < 0 || (size_t)n >= sizeof(fullpath)) {
            fprintf(stderr, "Chemin trop long : %s\n",
                    entry->d_name);
            continue;
        }

        // Récupération des informations du fichier
        if (lstat(fullpath, &st) == -1) {
            perror("lstat");
            continue;
        }

        // Affichage du nom et de son type
        printf("%c %s\n", get_type(st.st_mode), entry->d_name);
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {

    // Aucun argument : parcourir le répertoire courant
    if (argc == 1) {
        myls(".");
    }
    else {
        // Parcourir chaque répertoire passé en argument
        for (int i = 1; i < argc; i++) {
            printf("\n%s:\n", argv[i]);
            myls(argv[i]);
        }
    }

    return 0;
}
