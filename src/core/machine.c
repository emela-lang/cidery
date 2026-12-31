/* Host functions of machine.emel on C. They give the same texts as machine.mjs, so that a pipeline
 * finds what it made on the other target. Strings that are returned are `malloc`ed, and "" is
 * nothing. */
#define _XOPEN_SOURCE 700
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <unistd.h>

static void *checked(void *memory) {
  if (memory == NULL) abort();
  return memory;
}

static char *copied(const char *text) { return checked(strdup(text)); }

char *cidery_platform(void) {
  struct utsname name;
  if (uname(&name) != 0) return copied("unknown");
  size_t size = strlen(name.sysname) + strlen(name.machine) + 2;
  char *text = checked(malloc(size));
  snprintf(text, size, "%s %s", name.sysname, name.machine);
  return text;
}

char *cidery_directory(void) {
  char *path = realpath(".", NULL);
  return path == NULL ? copied("") : path;
}

/* `place`/`program` from `dir`, with the links followed, if it can be started. Otherwise NULL. */
static char *startable(const char *dir, const char *place, size_t length, const char *program) {
  size_t size = strlen(dir) + length + strlen(program) + 3;
  char *file = checked(malloc(size));
  const char *base = place[0] == '/' && length > 0 ? "" : dir;
  snprintf(file, size, "%s%s%.*s%s%s", base, base[0] == '\0' ? "" : "/", (int)length, place,
           length == 0 ? "" : "/", program);
  struct stat info;
  char *found = NULL;
  if (access(file, X_OK) == 0 && stat(file, &info) == 0 && S_ISREG(info.st_mode)) {
    found = realpath(file, NULL);
  }
  free(file);
  return found;
}

char *cidery_find(const char *program, const char *dir, const char *path) {
  if (strchr(program, '/') != NULL) {
    char *found = startable(program[0] == '/' ? "" : dir, "", 0, program);
    return found == NULL ? copied("") : found;
  }
  for (const char *place = path;; place++) {
    size_t length = strcspn(place, ":");
    char *found = startable(dir, place, length, program);
    if (found != NULL) return found;
    place += length;
    if (*place == '\0') return copied("");
  }
}

char *cidery_stamp(const char *path) {
  struct stat info;
  if (stat(path, &info) != 0) return copied("");
#if defined(__APPLE__)
  struct timespec written = info.st_mtimespec, changed = info.st_ctimespec;
#else
  struct timespec written = info.st_mtim, changed = info.st_ctim;
#endif
  char text[96];
  snprintf(text, sizeof text, "%lld %lld %lld", (long long)info.st_size,
           (long long)written.tv_sec * 1000000000 + written.tv_nsec,
           (long long)changed.tv_sec * 1000000000 + changed.tv_nsec);
  return copied(text);
}

/* ---- SHA-256 (FIPS 180-4) ---- */

static const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

static uint32_t rotated(uint32_t x, int n) { return x >> n | x << (32 - n); }

static void mix(uint32_t state[8], const uint8_t *block) {
  uint32_t w[64], s[8];
  for (int i = 0; i < 16; i++) {
    const uint8_t *b = block + 4 * i;
    w[i] = (uint32_t)b[0] << 24 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 8 | b[3];
  }
  for (int i = 16; i < 64; i++) {
    uint32_t a = w[i - 15], b = w[i - 2];
    w[i] = w[i - 16] + (rotated(a, 7) ^ rotated(a, 18) ^ a >> 3) + w[i - 7] +
           (rotated(b, 17) ^ rotated(b, 19) ^ b >> 10);
  }
  memcpy(s, state, sizeof s);
  for (int i = 0; i < 64; i++) {
    uint32_t t1 = s[7] + (rotated(s[4], 6) ^ rotated(s[4], 11) ^ rotated(s[4], 25)) +
                  ((s[4] & s[5]) ^ (~s[4] & s[6])) + K[i] + w[i];
    uint32_t t2 = (rotated(s[0], 2) ^ rotated(s[0], 13) ^ rotated(s[0], 22)) +
                  ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]));
    memmove(s + 1, s, 7 * sizeof *s);
    s[4] += t1;
    s[0] = t1 + t2;
  }
  for (int i = 0; i < 8; i++) state[i] += s[i];
}

char *cidery_sha256(const char *path) {
  FILE *file = fopen(path, "rb");
  if (file == NULL) return copied("");
  uint32_t state[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                       0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
  enum { CHUNK = 1 << 16 };
  /* Room for the padding, which is at most 72 bytes after the last block. */
  uint8_t *buffer = checked(malloc(CHUNK + 128));
  uint64_t total = 0;
  size_t left;
  while ((left = fread(buffer, 1, CHUNK, file)) == CHUNK) {
    for (size_t at = 0; at < CHUNK; at += 64) mix(state, buffer + at);
    total += CHUNK;
  }
  int failed = ferror(file);
  fclose(file);
  if (failed) {
    free(buffer);
    return copied("");
  }
  total += left;
  buffer[left++] = 0x80;
  while (left % 64 != 56) buffer[left++] = 0;
  for (int i = 7; i >= 0; i--) buffer[left++] = (uint8_t)(total * 8 >> 8 * i);
  for (size_t at = 0; at < left; at += 64) mix(state, buffer + at);
  free(buffer);
  char *hex = checked(malloc(65));
  for (int i = 0; i < 8; i++) snprintf(hex + 8 * i, 9, "%08x", (unsigned)state[i]);
  return hex;
}
