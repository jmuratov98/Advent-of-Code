#include <assert.h>
#include <math.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char seed[64];
    size_t start;
    size_t len;
} parameters;

static bool parse_parameters(parameters* pout, const char* contents, size_t len);
static char char_at(const parameters* params, size_t pos);

int main(int argc, char* argv[]) {
    FILE* filep = stdin;
    if (argc >= 2) {
        filep = fopen(argv[1], "rb");
        if (filep == nullptr) {
            perror("filep");
            return 1;
        }
    }

    fseek(filep, 0, SEEK_END);
    size_t len = ftell(filep);
    fseek(filep, 0, SEEK_SET);

    char contents[len + 1];
    memset(contents, 0, len + 1);

    size_t read = fread(contents, sizeof(char), len + 1, filep);
    if (read != len) {
        perror("fread");
        return 1;
    }

    parameters params;
    if (!parse_parameters(&params, contents, len)) {
        return 1;
    }

    for (size_t i = params.start - 1; i < params.start - 1 + params.len; i++) {
        putchar(char_at(&params, i));
    }
    putchar('\n');

    return 0;
}

static bool parse_parameters(parameters* pout, const char* contents, size_t len) {
    (void)len;
    int n = sscanf(contents, "Seed: %63s\nPassword start: %zu\nPassword length: %zu", pout->seed,
                   &pout->start, &pout->len);
    pout->start += 100000000000000;
    if (n != 3 || pout->len == 0) {
        fprintf(stderr, "bad input\n");
        return false;
    }
    return true;
}

// Step N = i + 1 copies the N letters starting at the Nth letter, reversed, to the end, so it
// starts at seed_len + i * (i + 1) / 2 and its k-th letter is password[2 * i - k]. Any position
// past the seed therefore maps back to an earlier one.
static char char_at(const parameters* params, size_t pos) {
    size_t seed_len = strlen(params->seed);
    while (pos >= seed_len) {
        size_t rest = pos - seed_len;
        size_t i = (size_t)((sqrt(8.0 * (double)rest + 1.0) - 1.0) / 2.0);
        while (i * (i + 1) / 2 > rest) {
            i--;
        }
        while ((i + 1) * (i + 2) / 2 <= rest) {
            i++;
        }
        pos = 2 * i - (rest - i * (i + 1) / 2);
    }
    return params->seed[pos];
}
