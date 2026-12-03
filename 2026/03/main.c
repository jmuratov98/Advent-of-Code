#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MAX_COLS 300

static bool is_square(unsigned char grid[MAX_COLS][MAX_COLS], size_t rows,
                      size_t row, size_t col, size_t s, size_t offset);

int main(int argc, char *argv[]) {
  FILE *filep = stdin;
  if (argc >= 2) {
    filep = fopen(argv[1], "rb");
    if (filep == nullptr) {
      perror("fopen");
      return 1;
    }
  }

  unsigned char grid[MAX_COLS][MAX_COLS] = {};

  size_t rows = 0;
  char line[MAX_COLS] = {};
  while (rows < MAX_COLS && fgets(line, MAX_COLS, filep) != nullptr) {
    size_t len = strcspn(line, "\r\n");
    if (len == 0) {
      break;
    }

    memcpy(grid[rows], line, len);

    rows++;
  }

  // find all squares, anchored on the top vertex (top-left if there is a tie).
  // the right vertex is the top one plus (down, right), the other two follow
  // by rotating that edge a quarter turn:
  //   top    = (row, col)
  //   right  = top + (down, right)
  //   left   = top + (right, -down)
  //   bottom = right + (right, -down)
  // .#...
  // ....#
  // .....
  // #....
  // ...#.
  // row: 0, col: 1, down: 1, right: 3
  //
  // down >= 0 and right >= 1 means every square is counted exactly once.
  int32_t total = 0;
  for (size_t row = 0; row < rows; row++) {
    for (size_t col = 0; col < rows; col++) {
      if (grid[row][col] != '#') {
        continue;
      }

      for (size_t down = 0; down < rows; down++) {
        for (size_t right = 1; right < rows; right++) {
          if (is_square(grid, rows, row, col, down, right)) {
            total++;
          }
        }
      }
    }
  }

  printf("total: %i\n", total);
  return 0;
}

static bool is_square(unsigned char grid[MAX_COLS][MAX_COLS], size_t rows,
                      size_t row, size_t col, size_t down, size_t right) {
  // left corner is `down` columns to the left, bottom corner is the lowest
  // point. checking those two bounds covers all four corners
  if (down > col || row + down + right >= rows || col + right >= rows) {
    return false;
  }

  typedef struct {
    size_t r, c;
  } point;

  point top = {.r = row, .c = col};
  point rgt = {.r = row + down, .c = col + right};
  point lft = {.r = row + right, .c = col - down};
  point bot = {.r = row + down + right, .c = col + right - down};

  return grid[top.r][top.c] == '#' && grid[rgt.r][rgt.c] == '#' &&
         grid[lft.r][lft.c] == '#' && grid[bot.r][bot.c] == '#';
}
