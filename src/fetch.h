#ifndef FILESRV_FETCH_H
#define FILESRV_FETCH_H

#include <stdio.h>

#define MAX_LINE 1024
#define MAX_DOC (1024L * 1024)

/* Resolves a client path against the root. Returns 0 and fills real, or -1
 * if the path is unusable or lies outside the root. */
int resolve_under_root(const char *root, const char *path, char *real, size_t size);
/* Executes one command line; returns 0 when the session should end. */
int fetch_command(const char *root, const char *line, FILE *out);

#endif
