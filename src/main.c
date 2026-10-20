#include <stdio.h>
#include <string.h>

#include "fetch.h"

int main(int argc, char **argv)
{
    const char *root = "data";
    char line[MAX_LINE + 2];

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--root") == 0 && i + 1 < argc)
            root = argv[++i];
        else {
            fputs("usage: filesrv [--root <directory>]\n", stderr);
            return 2;
        }
    }
    setvbuf(stdout, NULL, _IOLBF, 0);
    puts("filesrv ready");
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (!fetch_command(root, line, stdout))
            break;
    }
    return 0;
}
