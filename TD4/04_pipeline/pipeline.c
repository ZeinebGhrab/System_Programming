
#include <stdlib.h>
#include "pipeline_common.h"

int main(void)
{
#if !defined(SIMPLER_VERSION)

    char *ls[] = {"ls", "-l", NULL};

    char *tr[] = {
        "tr", "-d", "[:blank:]", NULL
    };

    char **commandes[] = {ls, tr};

#else

    char *ls[] = {"ls", "-l", NULL};

    char *grep[] = {"grep", ".c", NULL};

    char *wc[] = {"wc", "-l", NULL};

    char **commandes[] = {ls, grep, wc};

#endif

    int nb_commandes =
        sizeof(commandes) / sizeof(commandes[0]);

    return run_pipeline(commandes, nb_commandes);
}
