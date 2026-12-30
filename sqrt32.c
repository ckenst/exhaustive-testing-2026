/* Test a 32-bit integer square root with every possible input: 4,294,967,296 of them.
 *
 * Inspired by Doug Hoffman's MasPar test ("Exhausting Your Test Options", STQE, July/Aug 2003).
 * This is NOT the code he tested: that was microcode on a massively parallel machine. */
#include <math.h>
#include "common.h"

/* The function under test: a bit-by-bit integer square root. */
static inline uint32_t isqrt32(uint32_t x) {
    uint32_t root = 0, bit = 1u << 30;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= root + bit) { x -= root + bit; root = (root >> 1) + bit; }
        else root >>= 1;
        bit >>= 2;
    }
    return root;
}

struct job { uint64_t from, to, tests, failures, first_failure; };

static void *work(void *p) {
    struct job *j = p;
    uint64_t tests = 0, failures = 0, first = 0;
    for (uint64_t x = j->from; x < j->to; x++) {
        uint64_t r = isqrt32((uint32_t)x);
        /* Oracle 1: a different algorithm, the C library's floating-point sqrt. */
        int agrees = r == (uint64_t)sqrt((double)x);
        /* Oracle 2: the definition of an integer square root. */
        int correct = r * r <= x && (r + 1) * (r + 1) > x;
        tests++;
        if (!(agrees && correct)) { if (!failures) first = x; failures++; }
    }
    j->tests = tests; j->failures = failures; j->first_failure = first;
    return NULL;
}

int main(void) {
    const uint64_t all = 1ull << 32;
    int n = thread_count();
    struct job *jobs = calloc((size_t)n, sizeof *jobs);
    if (!jobs) { perror("calloc"); return 2; }
    for (int i = 0; i < n; i++) {
        jobs[i].from = all / (uint64_t)n * (uint64_t)i;
        jobs[i].to = i == n - 1 ? all : all / (uint64_t)n * (uint64_t)(i + 1);
    }
    double start = now_seconds();
    run_threads(n, work, jobs, sizeof *jobs);
    double secs = now_seconds() - start;

    uint64_t tests = 0, failures = 0;
    for (int i = 0; i < n; i++) {
        tests += jobs[i].tests; failures += jobs[i].failures;
        if (jobs[i].failures) printf("First failure in thread %d: input %llu\n", i, (unsigned long long)jobs[i].first_failure);
    }
    free(jobs);
    printf("Threads:              %d\n", n);
    printf("Inputs tested:        %llu of %llu\n", (unsigned long long)tests, (unsigned long long)all);
    printf("Failures:             %llu\n", (unsigned long long)failures);
    printf("Time (measured):      "); print_duration(secs);
    printf("\n64-bit (projected):   "); print_duration(secs * 4294967296.0);
    printf("\n");
    return failures || tests != all;
}
