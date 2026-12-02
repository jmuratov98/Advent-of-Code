#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// The wheel of colors, in clockwise order.
constexpr int num_colors = 6;
constexpr char wheel[num_colors] = {'r', 'o', 'y', 'g', 'b', 'v'};

static int color_index(char c) {
  const char *found = memchr(wheel, c, num_colors);
  return found ? (int)(found - wheel) : -1;
}

// Clockwise steps from one color to another. Landing on the same color
// takes a full turn of the wheel, not zero steps.
static int steps_clockwise(int from, int to) {
  int steps = (to - from + num_colors) % num_colors;
  return steps == 0 ? num_colors : steps;
}

// Part 1: visit the colors in the order given.
static int64_t solve_part1(const char *line, size_t len) {
  int64_t total = 0;
  int position = 0;
  for (size_t i = 0; i < len; i++) {
    int target = color_index(line[i]);
    if (target < 0) {
      continue;
    }
    total += steps_clockwise(position, target);
    position = target;
  }
  return total;
}

// Part 2: visit the colors in any order, always taking the longest move.
// The longest move is to stay on the same color (a full turn), so the
// greedy order drains each color before stepping one color counterclockwise.
static int64_t solve_part2(const char *line, size_t len) {
  int64_t remaining[num_colors] = {};
  for (size_t i = 0; i < len; i++) {
    int color = color_index(line[i]);
    if (color >= 0) {
      remaining[color]++;
    }
  }

  int64_t total = 0;
  int position = 0;
  for (int step = 0; step < num_colors; step++) {
    int color = (num_colors - step) % num_colors;
    if (remaining[color] == 0) {
      continue;
    }
    total += steps_clockwise(position, color);
    total += num_colors * (remaining[color] - 1);
    position = color;
  }
  return total;
}

int main(int argc, char *argv[]) {
  FILE *input = stdin;
  if (argc >= 2) {
    input = fopen(argv[1], "rb");
    if (input == nullptr) {
      perror("fopen");
      return 1;
    }
  }

  char line[4096];
  while (fgets(line, sizeof line, input) != nullptr) {
    size_t len = strcspn(line, "\r\n");
    printf("part 1: %" PRId64 "\n", solve_part1(line, len));
    printf("part 2: %" PRId64 "\n", solve_part2(line, len));
  }

  fclose(input);
  return 0;
}
