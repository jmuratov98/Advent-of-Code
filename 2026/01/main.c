#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("usage: ./main <filename>");
    return 1;
  }

  const char *filename = argv[1];

  FILE *file = fopen(filename, "rb");
  if (file == nullptr) {
    perror("fopen");
    return 1;
  }

  // get the entire size of the file
  (void)fseek(file, 0, SEEK_END);
  const size_t size_of_file = ftell(file);
  (void)fseek(file, 0, SEEK_SET);

  // read the file
  char *buffer = malloc(size_of_file + 1);

  (void)fread(buffer, sizeof(char), size_of_file + 1, file);
  buffer[size_of_file] = '\0';

  // index is the number and the value is the freq
  uint8_t numbers[1000] = {0};

  while (*buffer != '\0') {
    size_t id = strtoul(buffer, &buffer, 10);
    if (id == 0) {
      break;
    }

    numbers[id]++;
  }

  // part 1
  int maxid1 = -1, maxid2 = -1, maxid3 = -1;
  for (size_t i = 0; i < 1000; i++) {
    if (numbers[i] == 0)
      continue;

    if (maxid1 == -1 || numbers[i] > numbers[maxid1]) {
      maxid3 = maxid2;
      maxid2 = maxid1;
      maxid1 = i;
      continue;
    }
    if (maxid2 == -1 || numbers[i] > numbers[maxid2]) {
      maxid3 = maxid2;
      maxid2 = i;
      continue;
    }
    if (maxid3 == -1 || numbers[i] > numbers[maxid3]) {
      maxid3 = i;
      continue;
    }
  }

  // part 2
  int leastid1 = INT_MAX, leastid2 = INT_MAX, leastid3 = INT_MAX;
  for (size_t i = 0; i < 1000; i++) {
    if (numbers[i] == 0)
      continue;

    if (leastid1 == INT_MAX || numbers[i] < numbers[leastid1]) {
      leastid3 = leastid2;
      leastid2 = leastid1;
      leastid1 = i;
      continue;
    }
    if (leastid2 == INT_MAX || numbers[i] < numbers[leastid2]) {
      leastid3 = leastid2;
      leastid2 = i;
      continue;
    }
    if (leastid3 == INT_MAX || numbers[i] < numbers[leastid3]) {
      leastid3 = i;
      continue;
    }
  }

  printf("================================================\n");
  for (size_t i = 0; i < 1000; i++) {
    if (numbers[i] == 0)
      continue;
    printf("numbers[%zu] = %u\n", i, numbers[i]);
  }

  printf("================================================\n");
  printf("max\n");
  printf("numbers[%zu] = %u\n", (size_t)maxid1, numbers[maxid1]);
  printf("numbers[%zu] = %u\n", (size_t)maxid2, numbers[maxid2]);
  printf("numbers[%zu] = %u\n", (size_t)maxid3, numbers[maxid3]);
  printf("result for part 1: %u\n", maxid1 * maxid2 * maxid3);
  printf("================================================\n");
  printf("least\n");
  printf("numbers[%zu] = %u\n", (size_t)leastid1, numbers[leastid1]);
  printf("numbers[%zu] = %u\n", (size_t)leastid2, numbers[leastid2]);
  printf("numbers[%zu] = %u\n", (size_t)leastid3, numbers[leastid3]);
  printf("result for part 2: %u\n", leastid1 * leastid2 * leastid3);
  printf("================================================\n");

  return 0;
}
