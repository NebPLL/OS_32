#include <lib/string.h>
#include <stdint.h>

void *memset(void *s, int c, size_t n) {
  uint8_t *p = s;

  for (size_t i = 0; i < n; i++) {
    p[i] = (uint8_t)c;
  }

  return s;
}

int strcmp(const char *s1, const char *s2) {
  int i = 0;
  for (;;) {
    if (s1[i] != s2[i]) {
      return (unsigned char)s1[i] - (unsigned char)s2[i];
    }

    if (s1[i] == '\0' && s2[i] == '\0') {
      return 0;
    }

    i++;
  }

  return 0;
}
