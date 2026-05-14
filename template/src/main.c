/* main.c  --  COMPLETE (do not modify)
 *
 * Parses command-line arguments and calls run_manager().
 * You only need to implement run_manager() in manager.c.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    int         num_processes;
    int         num_threads;
    const char *search_string;
    const char *directory;
} config_t;

/* Implemented in manager.c */
long run_manager(const config_t *cfg);

/* ------------------------------------------------------------------ */
static void usage(const char *prog)
{
    fprintf(stderr,
        "Usage: %s -p <processes> -t <threads> -s <string> <directory>\n",
        prog);
    exit(EXIT_FAILURE);
}

/* ------------------------------------------------------------------ */
int main(int argc, char *argv[])
{
    config_t cfg = { 0, 0, NULL, NULL };
    int opt;

    while ((opt = getopt(argc, argv, "p:t:s:")) != -1) {
        switch (opt) {
            case 'p': cfg.num_processes = atoi(optarg); break;
            case 't': cfg.num_threads   = atoi(optarg); break;
            case 's': cfg.search_string = optarg;       break;
            default:  usage(argv[0]);
        }
    }

    if (optind >= argc || cfg.num_processes <= 0 ||
        cfg.num_threads <= 0 || !cfg.search_string) {
        usage(argv[0]);
    }
    cfg.directory = argv[optind];

    printf("Processes : %d\n", cfg.num_processes);
    printf("Threads   : %d\n", cfg.num_threads);
    printf("String    : \"%s\"\n", cfg.search_string);
    printf("Directory : %s\n\n", cfg.directory);

    long total = run_manager(&cfg);
    printf("Total matches: %ld\n", total);
    return EXIT_SUCCESS;
}
