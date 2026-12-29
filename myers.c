/* Walk the paths through a toy program shaped like Glen Myers' loop
 * (The Art of Software Testing, 1979): 5 ways through the body, up to 20 times round.
 * That is 5 + 5^2 + ... + 5^20, or about 119 trillion paths.
 *
 * We check every path up to a smaller depth, then project the time for all 20.
 * Every path is followed from ONE starting value, so this is every path, not every test. */
#include "common.h"

/* The loop body under test, with one branch per path. */
static inline uint32_t body(uint32_t s, int path) {
    switch (path) {
    case 0: return s * 3 + 1;
    case 1: return s ^ (s >> 3);
    case 2: return s + 0x9e37;
    case 3: return (s << 5) | (s >> 27);
    default: return ~s;
    }
}

/* The oracle: the same five results, calculated differently. */
static inline uint32_t oracle(uint32_t s, int path) {
    switch (path) {
    case 0: return (s << 1) + s + 1;
    case 1: return (s | (s >> 3)) - (s & (s >> 3));
    case 2: return s - (uint32_t)(-0x9e37);
    case 3: return s * 32u + (s >> 27);
    default: return 0xffffffffu - s;
    }
}

struct job { int id, threads, depth; uint64_t paths, failures; };

/* Each call to a branch ends one distinct path (exit here) and may extend it (loop again). */
static void walk(uint32_t a, uint32_t b, int left, uint64_t *paths, uint64_t *failures) {
    for (int p = 0; p < 5; p++) {
        volatile int choice = p; /* stop the compiler from working it all out in advance */
        uint32_t x = body(a, choice), y = oracle(b, choice);
        (*paths)++;
        *failures += x != y;
        if (left > 1) walk(x, y, left - 1, paths, failures);
    }
}

#define START 7u
#define SPLIT 4     /* threads share out the first four trips round the loop */
#define PREFIXES 625 /* 5^SPLIT */

static void *work(void *arg) {
    struct job *j = arg;
    uint64_t paths = 0, failures = 0;
    for (int i = j->id; i < PREFIXES; i += j->threads) {
        uint32_t a = START, b = START;
        for (int k = 0, code = i; k < SPLIT; k++, code /= 5) { a = body(a, code % 5); b = oracle(b, code % 5); }
        walk(a, b, j->depth - SPLIT, &paths, &failures);
    }
    j->paths = paths; j->failures = failures;
    return NULL;
}

int main(int argc, char **argv) {
    int depth = argc > 1 ? atoi(argv[1]) : 14;
    if (depth <= SPLIT || depth > 20) { fprintf(stderr, "usage: %s [depth 5-20, default 14]\n", argv[0]); return 2; }
    int n = thread_count();
    struct job *jobs = calloc((size_t)n, sizeof *jobs);
    if (!jobs) { perror("calloc"); return 2; }
    for (int i = 0; i < n; i++) { jobs[i].id = i; jobs[i].threads = n; jobs[i].depth = depth; }

    double start = now_seconds();
    uint64_t paths = 0, failures = 0;
    walk(START, START, SPLIT, &paths, &failures); /* the short paths */
    run_threads(n, work, jobs, sizeof *jobs);     /* everything longer */
    double secs = now_seconds() - start;
    for (int i = 0; i < n; i++) { paths += jobs[i].paths; failures += jobs[i].failures; }
    free(jobs);

    uint64_t expected = 0, all = 0, power = 1;
    for (int i = 1; i <= 20; i++) { power *= 5; all += power; if (i <= depth) expected += power; }
    printf("Threads:                      %d\n", n);
    printf("Times round the loop:         up to %d\n", depth);
    printf("Paths checked:                %llu of %llu expected\n", (unsigned long long)paths, (unsigned long long)expected);
    printf("Failures:                     %llu\n", (unsigned long long)failures);
    printf("Time (measured):              "); print_duration(secs);
    printf("\nAll %llu paths:\n", (unsigned long long)all);
    printf("  at one test per 5 minutes:  "); print_duration((double)all * 300);
    printf("\n  at one test per second:     "); print_duration((double)all);
    printf("\n  on this machine (projected): "); print_duration((double)all / ((double)paths / secs));
    printf("\n");
    return failures || paths != expected;
}
