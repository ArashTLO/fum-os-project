/* manager.c  --  EXAMPLE ONLY, not a complete implementation */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/types.h"

long run_manager(const config_t *cfg)
{
    for (int i = 0; i < cfg->num_processes; i++) {
        /* TODO: set up IPC before forking */

        pid_t pid = fork();
        if (pid < 0) { perror("fork"); exit(EXIT_FAILURE); }

        if (pid == 0) {
            /* TODO: searcher logic goes here */
            exit(EXIT_SUCCESS);
        }
    }

    /* TODO: this loop is not sufficient -- think about what can go wrong */
    for (int i = 0; i < cfg->num_processes; i++) {
        int status;
        wait(&status);
    }

    return 0;
}
