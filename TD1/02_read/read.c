
#include <unistd.h>
#include "utils.h"

#define BUFFER_SIZE 1024

int main() {
    char buffer[BUFFER_SIZE];
    ssize_t n;

    while (1) {
        n = read(STDIN_FILENO, buffer, BUFFER_SIZE);

        exit_if(n == -1, "read");

        if (n == 0) {
            break;
        }

        ssize_t written = write(STDOUT_FILENO, buffer, n);
        exit_if(written == -1, "write");
    }

    return 0;
}