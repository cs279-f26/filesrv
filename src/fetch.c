#include "fetch.h"

#include <dirent.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int resolve_under_root(const char *root, const char *path, char *real, size_t size)
{
    char joined[PATH_MAX], realroot[PATH_MAX], resolved[PATH_MAX];
    int n;

    if (path[0] == '\0' || size < PATH_MAX)
        return -1;
    n = snprintf(joined, sizeof joined, "%s/%s", root, path);
    if (n < 0 || (size_t)n >= sizeof joined)
        return -1;
    /* Canonicalize both sides, then make sure the document really is inside
     * the root: this is what stops ../ and symbolic links alike. */
    if (realpath(root, realroot) == NULL || realpath(joined, resolved) == NULL)
        return -1;
    if (strncmp(resolved, realroot, strlen(realroot)) != 0)
        return -1;
    memcpy(real, resolved, strlen(resolved) + 1);
    return 0;
}

static void walk(const char *root, const char *prefix, FILE *out, int depth, int *n)
{
    char path[PATH_MAX], rel[PATH_MAX];
    struct dirent *e;
    struct stat st;
    DIR *d;

    if (depth > 8)
        return;
    if (snprintf(path, sizeof path, "%s%s%s", root, prefix[0] != '\0' ? "/" : "",
                 prefix) >= (int)sizeof path)
        return;
    if ((d = opendir(path)) == NULL)
        return;
    while ((e = readdir(d)) != NULL) {
        if (e->d_name[0] == '.')
            continue;
        if (snprintf(rel, sizeof rel, "%s%s%s", prefix, prefix[0] != '\0' ? "/" : "",
                     e->d_name) >= (int)sizeof rel)
            continue;
        if (snprintf(path, sizeof path, "%s/%s", root, rel) >= (int)sizeof path)
            continue;
        if (stat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode))
            walk(root, rel, out, depth + 1, n);
        else if (S_ISREG(st.st_mode)) {
            fprintf(out, "OK %s\n", rel);
            (*n)++;
        }
    }
    closedir(d);
}

static void cmd_fetch(const char *root, const char *path, FILE *out)
{
    char real[PATH_MAX], buf[4096];
    struct stat st;
    size_t n;
    FILE *f;

    if (resolve_under_root(root, path, real, sizeof real) != 0) {
        fputs("ERR no such document\n", out);
        return;
    }
    if (stat(real, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size > MAX_DOC) {
        fputs("ERR no such document\n", out);
        return;
    }
    if ((f = fopen(real, "rb")) == NULL) {
        fputs("ERR cannot read the document\n", out);
        return;
    }
    fprintf(out, "OK %lld bytes\n", (long long)st.st_size);
    while ((n = fread(buf, 1, sizeof buf, f)) > 0)
        fwrite(buf, 1, n, out);
    fclose(f);
    fputs("\n.\n", out);
}

int fetch_command(const char *root, const char *line, FILE *out)
{
    char verb[16], path[MAX_LINE];
    int n, count = 0;

    path[0] = '\0';
    n = sscanf(line, "%15s %1023s", verb, path);
    if (n < 1)
        return 1;
    if (strcmp(verb, "QUIT") == 0) {
        fputs("OK bye\n", out);
        return 0;
    }
    if (strcmp(verb, "LIST") == 0) {
        walk(root, "", out, 0, &count);
        if (count == 0)
            fputs("OK none\n", out);
    } else if (strcmp(verb, "FETCH") == 0 && n == 2) {
        cmd_fetch(root, path, out);
    } else
        fputs("ERR unknown command\n", out);
    fflush(out);
    return 1;
}
