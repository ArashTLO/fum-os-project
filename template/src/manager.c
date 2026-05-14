/* manager.c  --  EXAMPLE SKELETON (not a complete implementation)
 *
 * This file only demonstrates the basic fork() loop structure.
 * Compiling without errors does NOT mean the logic is correct.
 *
 * What you must implement:
 *   - List files in cfg->directory and distribute them across searchers
 *   - Create a pipe() per searcher before fork()
 *   - Process monitor: waitpid() with WNOHANG, restart crashed searchers
 *   - Read results from each pipe and accumulate total_matches
 *   - Inside each searcher child: spawn pthreads to search assigned files
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

/* config_t is defined in main.c; declare it here or move to a shared header */
typedef struct {
    int         num_processes;
    int         num_threads;
    const char *search_string;
    const char *directory;
} config_t;

/* ------------------------------------------------------------------ */
/* EXAMPLE -- shows fork() structure only; pipes and file lists missing */
static void spawn_searchers(const config_t *cfg, pid_t *pids)
{
    for (int i = 0; i < cfg->num_processes; i++) {

        /* TODO: create a pipe for this searcher
         *   int fd[2];
         *   pipe(fd);
         */

        pid_t pid = fork();
        if (pid < 0) { perror("fork"); exit(EXIT_FAILURE); }

        if (pid == 0) {
            /* child: close read end, then run searcher logic */
            /* TODO: close(fd[0]); */
            /* TODO: spawn num_threads pthreads, each searching a file subset */
            /* TODO: write result count to fd[1], then close(fd[1]) */
            exit(EXIT_SUCCESS);
        }

        /* parent: close write end, save pid */
        /* TODO: close(fd[1]); */
        pids[i] = pid;
    }
}

/* ------------------------------------------------------------------ */
long run_manager(const config_t *cfg)
{
    pid_t *pids = calloc(cfg->num_processes, sizeof(pid_t));
    if (!pids) { perror("calloc"); exit(EXIT_FAILURE); }

    /* TODO: scan cfg->directory, collect file paths */
    /* TODO: divide file list evenly among cfg->num_processes searchers */

    spawn_searchers(cfg, pids);

    long total_matches = 0;

    /* EXAMPLE -- replace with a real process monitor using WNOHANG
     *
     * A real monitor should:
     *   - loop with waitpid(..., WNOHANG) until all children are done
     *   - detect crashes (WIFSIGNALED) and restart the searcher
     *   - read the result from the pipe after the child exits cleanly
     */
    for (int i = 0; i < cfg->num_processes; i++) {
        int status;
        waitpid(pids[i], &status, 0);

        /* TODO: read result from pipe[i]:
         *   long count;
         *   read(pipe_fds[i][0], &count, sizeof(count));
         *   total_matches += count;
         */
    }

    free(pids);
    return total_matches;
}
