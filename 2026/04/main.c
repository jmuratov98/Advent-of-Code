#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MAX_LEN 16

static void part1(FILE *);
static void part2(FILE *);
static int handle_line(const char *line, size_t len);

int main(int argc, char *argv[]) {
  FILE *filep = stdin;
  if (argc >= 2) {
    filep = fopen(argv[1], "rb");
    if (filep == nullptr) {
      perror("fopen");
      return 1;
    }
  }

  // part 1:
  part1(filep);

  // part 2
  part2(filep);

  return 0;
}

void part1(FILE *filep) {
  char line[MAX_LEN] = {0};
  int total = 0;
  while (fgets(line, MAX_LEN, filep) != nullptr) {
    total += handle_line(line, strcspn(line, "\r\n"));
  }

  printf("total: %i\n", total);
}

void part2(FILE *filep) {
  fseek(filep, 0, SEEK_END);
  size_t size = ftell(filep);
  fseek(filep, 0, SEEK_SET);

  printf("size: %zu\n", size);

  char buffer[size];
  memset(buffer, 0, size);

  size_t remaining = size;
  char *iter = buffer;
  while (fgets(iter, remaining, filep) != nullptr) {
    size_t s = strcspn(iter, "\r\n");
    iter += s;
    remaining -= s;
  }

  if (buffer[size - remaining] == '\n') {
    buffer[size - remaining] = '\0';
  }

  int amt = handle_line(buffer, size - remaining);
  printf("amt: %i\n", amt);
}

// The shortest period p such that, for every residue class mod p, all known
// colors agree ('?' matches anything).
static int handle_line(const char *line, size_t len) {
  assert(line != nullptr);
  assert(len > 0);

  for (size_t p = 1; p < len; p++) {
    bool ok = true;
    for (size_t r = 0; r < p && ok; r++) {
      char color = '?';
      for (size_t i = r; i < len; i += p) {
        if (line[i] == '?') {
          continue;
        }
        if (color == '?') {
          color = line[i];
        } else if (color != line[i]) {
          ok = false;
          break;
        }
      }
    }
    if (ok) {
      return (int)p;
    }
  }

  return (int)len;
}
