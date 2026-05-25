#ifndef TYPES_H
#define TYPES_H

typedef struct {
    int         num_processes;
    int         num_threads;
    const char *search_string;
    const char *directory;
} config_t;

#endif
