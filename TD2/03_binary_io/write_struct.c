
#include <unistd.h>
#include "utils.h"

int main() {
    struct nopad s;

    s.c1 = 'a';
    s.l = 5;
    s.c2 = 'b';

    ssize_t n = write(STDOUT_FILENO, &s, sizeof(s));

    n = write(STDOUT_FILENO,"\n", 1);

    exit_if(n == -1, "write");

    return 0;
}
