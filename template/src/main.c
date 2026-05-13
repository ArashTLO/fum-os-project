/* ════════════════════════════════════════════════════════════════
 *  main.c  —  COMPLETE (نیازی به تغییر ندارد)
 *
 *  این فایل کامل است:
 *    - parse_args: آرگومان‌های خط فرمان را می‌خواند
 *    - main: برنامه را راه‌اندازی می‌کند
 *
 *  تنها تابعی که باید در جای دیگر پیاده‌سازی شود run_manager است.
 * ════════════════════════════════════════════════════════════════ */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "types.h"
#include "manager.h"

/* ---------------------------------------------------------------- */
static void usage(const char *prog)
{
    fprintf(stderr,
        "Usage: %s -p <processes> -t <threads> -s <string> <directory>\n"
        "\n"
        "  -p  تعداد فرآیندهای Searcher\n"
        "  -t  تعداد نخ‌های داخل هر Searcher\n"
        "  -s  رشته‌ای که باید جستجو شود\n"
        "  آرگومان آخر: پوشه‌ی هدف\n",
        prog);
    exit(EXIT_FAILURE);
}

/* ---------------------------------------------------------------- */
static config_t parse_args(int argc, char *argv[])
{
    config_t cfg = { .num_processes = 0,
                     .num_threads   = 0,
                     .search_string = NULL,
                     .directory     = NULL };
    int opt;

    while ((opt = getopt(argc, argv, "p:t:s:")) != -1) {
        switch (opt) {
            case 'p': cfg.num_processes = atoi(optarg); break;
            case 't': cfg.num_threads   = atoi(optarg); break;
            case 's': cfg.search_string = optarg;       break;
            default:  usage(argv[0]);
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: directory not specified.\n");
        usage(argv[0]);
    }
    cfg.directory = argv[optind];

    if (cfg.num_processes <= 0) {
        fprintf(stderr, "Error: -p must be a positive integer.\n");
        usage(argv[0]);
    }
    if (cfg.num_threads <= 0) {
        fprintf(stderr, "Error: -t must be a positive integer.\n");
        usage(argv[0]);
    }
    if (!cfg.search_string || cfg.search_string[0] == '\0') {
        fprintf(stderr, "Error: -s cannot be empty.\n");
        usage(argv[0]);
    }

    return cfg;
}

/* ---------------------------------------------------------------- */
int main(int argc, char *argv[])
{
    config_t cfg = parse_args(argc, argv);

    printf("=== Parity Search Engine ===\n");
    printf("Processes : %d\n", cfg.num_processes);
    printf("Threads   : %d\n", cfg.num_threads);
    printf("String    : \"%s\"\n", cfg.search_string);
    printf("Directory : %s\n\n", cfg.directory);

    long total = run_manager(&cfg);

    printf("\n=== Total matches: %ld ===\n", total);
    return EXIT_SUCCESS;
}
