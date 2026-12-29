/* Small helpers shared by both programs: a timer, a CPU count, and thread start/join. */
#ifndef COMMON_H
#define COMMON_H
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SECONDS_PER_DAY 86400.0
#define SECONDS_PER_YEAR (365.25 * SECONDS_PER_DAY)

static inline double now_seconds(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

/* Set THREADS=n to override the detected CPU count. */
static inline int thread_count(void) {
    const char *s = getenv("THREADS");
    long n = s ? atol(s) : sysconf(_SC_NPROCESSORS_ONLN);
    return n < 1 ? 1 : n > 1024 ? 1024 : (int)n;
}

static inline void run_threads(int n, void *(*fn)(void *), void *args, size_t size) {
    pthread_t *t = malloc(sizeof *t * (size_t)n);
    if (!t) { perror("malloc"); exit(2); }
    for (int i = 0; i < n; i++)
        if (pthread_create(&t[i], NULL, fn, (char *)args + (size_t)i * size)) {
            fprintf(stderr, "could not start thread %d\n", i);
            exit(2);
        }
    for (int i = 0; i < n; i++) pthread_join(t[i], NULL);
    free(t);
}

static inline void print_duration(double s) {
    if (s < 120) printf("%.1f seconds", s);
    else if (s < 7200) printf("%.1f minutes", s / 60);
    else if (s < 2 * SECONDS_PER_DAY) printf("%.1f hours", s / 3600);
    else if (s < SECONDS_PER_YEAR) printf("%.1f days", s / SECONDS_PER_DAY);
    else printf("%.4g years", s / SECONDS_PER_YEAR);
}
#endif
