/* manager.c  --  EXAMPLE ONLY, not a complete implementation */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/types.h"

long run_manager(const config_t *cfg)
{
    /* TODO: scan cfg->directory and collect all file paths.
     *       then split them evenly across cfg->num_processes searchers. */

    for (int i = 0; i < cfg->num_processes; i++) {
        /* TODO: open a pipe(fd) here -- before fork -- so parent and child
         *       share the same file descriptors.
         *       child writes its result count, parent reads it. */

        pid_t pid = fork();
        if (pid < 0) { perror("fork"); exit(EXIT_FAILURE); }

        if (pid == 0) {
            /* TODO: close the read end of the pipe.
             *       spawn cfg->num_threads pthreads, each scanning a subset
             *       of this searcher's assigned files for cfg->search_string.
             *       when all threads finish, write the total count to the pipe
             *       and exit. */
            exit(EXIT_SUCCESS);
        }

        /* TODO: close the write end of the pipe in the parent.
         *       store the pid and read-end fd so you can use them later. */
    }

    /* TODO: this loop has two problems -- fix both:
     *
     *   1. If a child crashes (signal or non-zero exit), its files are never
     *      searched. You need to detect this and restart a new searcher for
     *      the same file subset. Look into WNOHANG and WIFSIGNALED.
     *
     *   2. Results are never read from the pipes.
     *      After a child exits cleanly, read its count and add it to the total.
     */
    for (int i = 0; i < cfg->num_processes; i++) {
        int status;
        wait(&status);
    }

    return 0; /* replace with accumulated total */
}
