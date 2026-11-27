/* Allocation / lock / file-I/O interposer for audio-thread checks. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

static atomic_int in_audio = 0;
static atomic_int n_malloc = 0;
static atomic_int n_calloc = 0;
static atomic_int n_realloc = 0;
static atomic_int n_aligned = 0;
static atomic_int n_mutex = 0;
static atomic_int n_rwlock = 0;
static atomic_int n_cond = 0;
static atomic_int n_fopen = 0;
static atomic_int n_open = 0;
static atomic_int n_mmap = 0;
static atomic_long bytes_malloc = 0;

void soak_enter_audio(void) { atomic_store(&in_audio, 1); }
void soak_leave_audio(void) { atomic_store(&in_audio, 0); }
void soak_reset_counts(void) {
    atomic_store(&n_malloc, 0);
    atomic_store(&n_calloc, 0);
    atomic_store(&n_realloc, 0);
    atomic_store(&n_aligned, 0);
    atomic_store(&n_mutex, 0);
    atomic_store(&n_rwlock, 0);
    atomic_store(&n_cond, 0);
    atomic_store(&n_fopen, 0);
    atomic_store(&n_open, 0);
    atomic_store(&n_mmap, 0);
    atomic_store(&bytes_malloc, 0);
}
void soak_get_counts(int* mallocs, int* locks, int* fops, int* mmaps, long* bytes) {
    int m = atomic_load(&n_malloc) + atomic_load(&n_calloc) + atomic_load(&n_realloc)
          + atomic_load(&n_aligned);
    int l = atomic_load(&n_mutex) + atomic_load(&n_rwlock) + atomic_load(&n_cond);
    int f = atomic_load(&n_fopen) + atomic_load(&n_open);
    if (mallocs) *mallocs = m;
    if (locks) *locks = l;
    if (fops) *fops = f;
    if (mmaps) *mmaps = atomic_load(&n_mmap);
    if (bytes) *bytes = atomic_load(&bytes_malloc);
}

static int armed(void) { return atomic_load(&in_audio); }

void* malloc(size_t sz) {
    static void* (*real)(size_t) = NULL;
    if (!real) real = (void*(*)(size_t))dlsym(RTLD_NEXT, "malloc");
    if (armed()) {
        atomic_fetch_add(&n_malloc, 1);
        atomic_fetch_add(&bytes_malloc, (long)sz);
    }
    return real(sz);
}
void* calloc(size_t n, size_t sz) {
    static void* (*real)(size_t, size_t) = NULL;
    if (!real) real = (void*(*)(size_t,size_t))dlsym(RTLD_NEXT, "calloc");
    if (armed()) {
        atomic_fetch_add(&n_calloc, 1);
        atomic_fetch_add(&bytes_malloc, (long)(n*sz));
    }
    return real(n, sz);
}
void* realloc(void* p, size_t sz) {
    static void* (*real)(void*, size_t) = NULL;
    if (!real) real = (void*(*)(void*,size_t))dlsym(RTLD_NEXT, "realloc");
    if (armed()) {
        atomic_fetch_add(&n_realloc, 1);
        atomic_fetch_add(&bytes_malloc, (long)sz);
    }
    return real(p, sz);
}
int posix_memalign(void** p, size_t a, size_t sz) {
    static int (*real)(void**, size_t, size_t) = NULL;
    if (!real) real = (int(*)(void**,size_t,size_t))dlsym(RTLD_NEXT, "posix_memalign");
    if (armed()) {
        atomic_fetch_add(&n_aligned, 1);
        atomic_fetch_add(&bytes_malloc, (long)sz);
    }
    return real(p, a, sz);
}
void* aligned_alloc(size_t a, size_t sz) {
    static void* (*real)(size_t, size_t) = NULL;
    if (!real) real = (void*(*)(size_t,size_t))dlsym(RTLD_NEXT, "aligned_alloc");
    if (armed()) {
        atomic_fetch_add(&n_aligned, 1);
        atomic_fetch_add(&bytes_malloc, (long)sz);
    }
    return real(a, sz);
}
int pthread_mutex_lock(pthread_mutex_t* m) {
    static int (*real)(pthread_mutex_t*) = NULL;
    if (!real) real = (int(*)(pthread_mutex_t*))dlsym(RTLD_NEXT, "pthread_mutex_lock");
    if (armed()) atomic_fetch_add(&n_mutex, 1);
    return real(m);
}
int pthread_rwlock_rdlock(pthread_rwlock_t* m) {
    static int (*real)(pthread_rwlock_t*) = NULL;
    if (!real) real = (int(*)(pthread_rwlock_t*))dlsym(RTLD_NEXT, "pthread_rwlock_rdlock");
    if (armed()) atomic_fetch_add(&n_rwlock, 1);
    return real(m);
}
int pthread_rwlock_wrlock(pthread_rwlock_t* m) {
    static int (*real)(pthread_rwlock_t*) = NULL;
    if (!real) real = (int(*)(pthread_rwlock_t*))dlsym(RTLD_NEXT, "pthread_rwlock_wrlock");
    if (armed()) atomic_fetch_add(&n_rwlock, 1);
    return real(m);
}
int pthread_cond_wait(pthread_cond_t* c, pthread_mutex_t* m) {
    static int (*real)(pthread_cond_t*, pthread_mutex_t*) = NULL;
    if (!real) real = (int(*)(pthread_cond_t*,pthread_mutex_t*))dlsym(RTLD_NEXT, "pthread_cond_wait");
    if (armed()) atomic_fetch_add(&n_cond, 1);
    return real(c, m);
}
FILE* fopen(const char* path, const char* mode) {
    static FILE* (*real)(const char*, const char*) = NULL;
    if (!real) real = (FILE*(*)(const char*,const char*))dlsym(RTLD_NEXT, "fopen");
    if (armed()) atomic_fetch_add(&n_fopen, 1);
    return real(path, mode);
}
void* mmap(void* a, size_t l, int prot, int flags, int fd, off_t off) {
    static void* (*real)(void*, size_t, int, int, int, off_t) = NULL;
    if (!real) real = (void*(*)(void*,size_t,int,int,int,off_t))dlsym(RTLD_NEXT, "mmap");
    if (armed()) atomic_fetch_add(&n_mmap, 1);
    return real(a, l, prot, flags, fd, off);
}
