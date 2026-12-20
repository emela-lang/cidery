/* Host functions of terminal.emel on C. `_POSIX_C_SOURCE`: isatty is hidden under -std=c11. */
#define _POSIX_C_SOURCE 200809L
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>

bool cidery_is_terminal(int32_t fd) { return isatty(fd) == 1; }
