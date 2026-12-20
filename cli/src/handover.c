/* Host functions of handover.emel. `_POSIX_C_SOURCE`: strdup is hidden under -std=c11. */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char **arguments;
static size_t count;

static void push(char *argument) {
  char **grown = realloc(arguments, (count + 1) * sizeof *grown);
  if (grown == NULL) abort();
  arguments = grown;
  arguments[count++] = argument;
}

/* Adds an argument for the next cidery_exec. The first one is the name of the program. */
void cidery_exec_argument(const char *argument) {
  char *copy = strdup(argument);
  if (copy == NULL) abort();
  push(copy);
}

/* Sets an environment variable of this process, and so of the program it becomes. */
void cidery_set_variable(const char *name, const char *value) {
  if (setenv(name, value, 1) != 0) abort();
}

/* The absolute path of the working directory (`malloc`ed), or "" if there is none. */
char *cidery_working_directory(void) {
  size_t size = 256;
  for (;;) {
    char *path = malloc(size);
    if (path == NULL) abort();
    if (getcwd(path, size) != NULL) return path;
    free(path);
    if (errno != ERANGE) return strdup("");
    size *= 2;
  }
}

/* Replaces this process by `program`. Returns only if it cannot, with the reason (`malloc`ed). */
char *cidery_exec(const char *program) {
  push(NULL);
  fflush(NULL);
  execv(program, arguments);
  return strdup(strerror(errno));
}
