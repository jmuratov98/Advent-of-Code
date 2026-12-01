#!/usr/bin/env bash
# Set up a new Advent of Code day: ./new-day.sh [day] [year]
# Defaults to today's day/year. Needs a session cookie in $AOC_SESSION
# or ~/.config/aoc/session (grab it from the "session" cookie on adventofcode.com).
set -euo pipefail

day=$((10#${1:-$(date +%d)}))
year=${2:-$(date +%Y)}
root="$(cd "$(dirname "$0")" && pwd)"
dir="$root/$year/$(printf '%02d' "$day")"

if [[ -z "${AOC_SESSION:-}" && -f "$HOME/.config/aoc/session" ]]; then
  AOC_SESSION="$(tr -d '[:space:]' < "$HOME/.config/aoc/session")"
fi
if [[ -z "${AOC_SESSION:-}" ]]; then
  echo "error: set AOC_SESSION or put your cookie in ~/.config/aoc/session" >&2
  exit 1
fi

mkdir -p "$dir"
cd "$dir"

if [[ ! -s input.txt ]]; then
  curl --fail --silent --show-error \
    --cookie "session=$AOC_SESSION" \
    --user-agent "${AOC_USER_AGENT:-github.com/mrinq/aoc new-day.sh}" \
    -o input.txt \
    "https://adventofcode.com/$year/day/$day/input" \
    || { rm -f input.txt; echo "error: failed to fetch input (puzzle unlocked? cookie valid?)" >&2; exit 1; }
  echo "fetched input.txt ($(wc -l < input.txt | tr -d ' ') lines)"
else
  echo "input.txt already exists, skipping download"
fi

touch example.txt

if [[ ! -f Makefile ]]; then
  cat > Makefile <<'EOF'
SOURCES := $(wildcard *.c)
OBJECTS := $(SOURCES:.c=.o)
HEADERS := $(wildcard *.h)
TARGETS := main

COMMON   := -O2 -Wall -Wno-narrowing -DNDEBUG -std=gnu23
CFLAGS   := $(CFLAGS) $(COMMON)
CC       := gcc-16
LD       := $(CC)

all : $(TARGETS)
.PHONY : all

debug : CFLAGS += -g -DDEBUG=1 -U NDEBUG
debug : $(TARGETS)
.PHONY : debug

$(OBJECTS) : %.o : %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGETS) : $(OBJECTS)
	$(LD) -o $@ $^

.PHONY : clean
clean :
	rm -f $(OBJECTS) $(TARGETS) output
EOF
  echo "wrote Makefile"
fi

echo "ready: $dir"
