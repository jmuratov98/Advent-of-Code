#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_CAPACITY 4096  // power of two
#define NAME_MAX_LEN 63

enum relationship { REL_LOCATION, REL_OFFSET, REL_MIDPOINT };
enum state { STATE_PENDING, STATE_VISITING, STATE_RESOLVED };

typedef struct {
    int32_t x, y;
} coord;

typedef struct {
    char name[NAME_MAX_LEN + 1];
    char parents[2][NAME_MAX_LEN + 1];
    enum relationship rel;
    enum state state;
    coord offset;
    coord loc;
    bool used;
} entry;

typedef struct {
    entry* slots;
    size_t count;
} map;

static map map_create(void);
static entry* map_find(const map* pmap, const char* name);
static entry* map_insert(map* pmap, const char* name);

static bool parse_line(map* pmap, const char* pline);
static bool try_resolve_now(const map* pmap, entry* pentry);
static coord resolve(const map* pmap, entry* pentry);

int main(int argc, char* argv[]) {
    FILE* filep = stdin;
    if (argc >= 2) {
        filep = fopen(argv[1], "rb");
        if (filep == nullptr) {
            perror("fopen");
            return 1;
        }
    }

    map m = map_create();
    char line[512] = {};
    while (fgets(line, sizeof line, filep) != nullptr) {
        if (!parse_line(&m, line)) {
            fprintf(stderr, "bad line: %s", line);
            return 1;
        }
    }

    entry* shovel = map_find(&m, "SHOVEL");
    if (shovel == nullptr) {
        fprintf(stderr, "no SHOVEL\n");
        return 1;
    }

    coord c = resolve(&m, shovel);
    printf("SHOVEL: %d,%d\n", c.x, c.y);

    entry* x = map_find(&m, "X");
    if (shovel == nullptr) {
        fprintf(stderr, "no X\n");
        return 1;
    }

    c = resolve(&m, x);
    printf("SHOVEL: %d,%d\n", c.x, c.y);
}

static map map_create(void) {
    return (map){.slots = (entry*)calloc(MAP_CAPACITY, sizeof(entry)), .count = 0};
}

static size_t hash(const char* name) {
    uint64_t h = 14695981039346656037ull;  // FNV-1a
    for (; *name != '\0'; name++) {
        h = (h ^ (uint8_t)*name) * 1099511628211ull;
    }
    return (size_t)h;
}

// Returns the slot holding `name`, or the empty slot where it would be inserted.
static entry* map_probe(const map* pmap, const char* name) {
    size_t i = hash(name) & (MAP_CAPACITY - 1);
    while (pmap->slots[i].used && strcmp(pmap->slots[i].name, name) != 0) {
        i = (i + 1) & (MAP_CAPACITY - 1);
    }
    return &pmap->slots[i];
}

static entry* map_find(const map* pmap, const char* name) {
    entry* e = map_probe(pmap, name);
    return e->used ? e : nullptr;
}

static entry* map_insert(map* pmap, const char* name) {
    assert(pmap->count < MAP_CAPACITY / 2);
    entry* e = map_probe(pmap, name);
    if (!e->used) {
        e->used = true;
        strcpy(e->name, name);
        pmap->count++;
    }
    return e;
}

static bool parse_line(map* pmap, const char* pline) {
    char name[NAME_MAX_LEN + 1] = {};
    char a[NAME_MAX_LEN + 1] = {};
    char b[NAME_MAX_LEN + 1] = {};
    coord c = {};

    if (sscanf(pline, "%63s is at %d,%d", name, &c.x, &c.y) == 3) {
        entry* e = map_insert(pmap, name);
        e->rel = REL_LOCATION;
        e->loc = c;
        e->state = STATE_RESOLVED;
        return true;
    }

    if (sscanf(pline, "%63s is %d,%d from %63s", name, &c.x, &c.y, a) == 4) {
        entry* e = map_insert(pmap, name);
        e->rel = REL_OFFSET;
        e->offset = c;
        strcpy(e->parents[0], a);
        try_resolve_now(pmap, e);
        return true;
    }

    if (sscanf(pline, "%63s is between %63s and %63s", name, a, b) == 3) {
        entry* e = map_insert(pmap, name);
        e->rel = REL_MIDPOINT;
        strcpy(e->parents[0], a);
        strcpy(e->parents[1], b);
        try_resolve_now(pmap, e);
        return true;
    }

    return false;
}

static coord midpoint(coord a, coord b) {
    if (((a.x + b.x) | (a.y + b.y)) & 1) {
        fprintf(stderr, "warning: odd midpoint (%d,%d) (%d,%d)\n", a.x, a.y, b.x, b.y);
    }
    return (coord){(a.x + b.x) / 2, (a.y + b.y) / 2};
}

// Eager path: if every parent is already resolved, compute now. Otherwise leave it
// pending for `resolve` to pick up lazily.
static bool try_resolve_now(const map* pmap, entry* pentry) {
    const entry* pa = map_find(pmap, pentry->parents[0]);
    if (pa == nullptr || pa->state != STATE_RESOLVED) {
        return false;
    }

    if (pentry->rel == REL_OFFSET) {
        pentry->loc = (coord){pa->loc.x + pentry->offset.x, pa->loc.y + pentry->offset.y};
    } else {
        const entry* pb = map_find(pmap, pentry->parents[1]);
        if (pb == nullptr || pb->state != STATE_RESOLVED) {
            return false;
        }
        pentry->loc = midpoint(pa->loc, pb->loc);
    }
    pentry->state = STATE_RESOLVED;
    return true;
}

// Lazy path: memoized depth-first resolution.
static coord resolve(const map* pmap, entry* pentry) {
    if (pentry->state == STATE_RESOLVED) {
        return pentry->loc;
    }
    if (pentry->state == STATE_VISITING) {
        fprintf(stderr, "cycle at %s\n", pentry->name);
        exit(1);
    }
    pentry->state = STATE_VISITING;

    coord parent[2] = {};
    size_t n_parents = pentry->rel == REL_MIDPOINT ? 2 : 1;
    for (size_t i = 0; i < n_parents; i++) {
        entry* p = map_find(pmap, pentry->parents[i]);
        if (p == nullptr) {
            fprintf(stderr, "%s depends on undefined %s\n", pentry->name, pentry->parents[i]);
            exit(1);
        }
        parent[i] = resolve(pmap, p);
    }

    if (pentry->rel == REL_OFFSET) {
        pentry->loc = (coord){parent[0].x + pentry->offset.x, parent[0].y + pentry->offset.y};
    } else {
        pentry->loc = midpoint(parent[0], parent[1]);
    }
    pentry->state = STATE_RESOLVED;
    return pentry->loc;
}
