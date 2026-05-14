/* manager.c  --  EXAMPLE ONLY
 *
 * This shows a bare fork() loop. It is NOT a complete implementation.
 * You need to design and build the real manager yourself.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

/* config_t is defined in main.c */
typedef struct {
    int         num_processes;
    int         num_threads;
    const char *search_string;
    const char *directory;
} config_t;

long run_manager(const config_t *cfg)
{
    for (int i = 0; i < cfg->num_processes; i++) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); exit(EXIT_FAILURE); }
        if (pid == 0) {
            /* child process -- replace with your searcher logic */
            exit(EXIT_SUCCESS);
        }
    }

    for (int i = 0; i < cfg->num_processes; i++) {
        int status;
        wait(&status);
    }

    return 0; /* replace with real total */
}
