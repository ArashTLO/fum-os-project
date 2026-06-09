/* manager.c  -- Fully Completed Branch: feature-process-manager */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include "../include/types.h"
#include <dirent.h>
#include <string.h>

long run_manager(const config_t *cfg)
{
    /* =======================================================
     * ====== مرحله ۱: اسکن پوشه و توزیع عادلانه فایل‌ها ======
     * ======================================================= */
    DIR *dir = opendir(cfg->directory);
    if (!dir) {
        perror("opendir failed");
        return -1;
    }

    char ***process_files = calloc(cfg->num_processes, sizeof(char **));
    int *process_file_counts = calloc(cfg->num_processes, sizeof(int));
    int *process_capacities = calloc(cfg->num_processes, sizeof(int));

    for (int i = 0; i < cfg->num_processes; i++) {
        process_capacities[i] = 32;
        process_files[i] = malloc(process_capacities[i] * sizeof(char *));
    }

    struct dirent *entry;
    int total_files = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        if (entry->d_type == DT_REG) {
            char full_path[1024];
            snprintf(full_path, sizeof(full_path), "%s/%s", cfg->directory, entry->d_name);

            int target_worker = total_files % cfg->num_processes;

            if (process_file_counts[target_worker] >= process_capacities[target_worker]) {
                process_capacities[target_worker] *= 2;
                process_files[target_worker] = realloc(process_files[target_worker],
                                                       process_capacities[target_worker] * sizeof(char *));
            }

            process_files[target_worker][process_file_counts[target_worker]] = strdup(full_path);
            process_file_counts[target_worker]++;
            total_files++;
        }
    }
    closedir(dir);

    printf("\n=== [Manager] Directory Scan Complete ===\n");
    printf("Total files found: %d\n", total_files);
    for (int i = 0; i < cfg->num_processes; i++) {
        printf("  -> Process %d assigned: %d files\n", i, process_file_counts[i]);
    }
    printf("=========================================\n\n");


    /* =======================================================
     * ====== مرحله ۲: ساخت لوله‌ها (Pipes) و فرآیندهای فرزند ======
     * ======================================================= */
    pid_t *child_pids = calloc(cfg->num_processes, sizeof(pid_t));
    int *pipe_read_fds = calloc(cfg->num_processes, sizeof(int));

    for (int i = 0; i < cfg->num_processes; i++) {
        int fd[2];
        if (pipe(fd) < 0) {
            perror("pipe creation failed");
            exit(EXIT_FAILURE);
        }

        pid_t pid = fork();
        if (pid < 0) { perror("fork failed"); exit(EXIT_FAILURE); }

        if (pid == 0) {
            /* ----------- فرآیند فرزند (Searcher i) ----------- */
            close(fd[0]);
                        if (i == 0) {
                printf("[Searcher 0] Crashing intentionally for testing!\n");
                char *p = NULL; *p = 10; // تولید خطای Segmentation Fault عمدی
            }
            printf("[Searcher %d] (PID: %d) Started. Processing %d files...\n",
                   i, getpid(), process_file_counts[i]);

            /* ⚠️ نکته هم‌گروهی: بعداً کدهای پردازش نخ‌ها اینجا قرار می‌گیرند.
             * فعلاً مقدار فرضی (تعداد فایل‌ها ضربدر ۱۰) ارسال می‌شود. */
            long dummy_match_count = process_file_counts[i] * 10;

            write(fd[1], &dummy_match_count, sizeof(long));
            close(fd[1]);

            // آزادسازی حافظه در فرزند
            for (int p = 0; p < cfg->num_processes; p++) {
                for (int j = 0; j < process_file_counts[p]; j++) free(process_files[p][j]);
                free(process_files[p]);
            }
            free(process_files); free(process_file_counts); free(process_capacities);
            free(child_pids); free(pipe_read_fds);

            exit(EXIT_SUCCESS);
        }
        else {
            /* ----------- فرآیند والد (Manager) ----------- */
            close(fd[1]);
            child_pids[i] = pid;
            pipe_read_fds[i] = fd[0];
        }
    }


    /* =================================================================
     * ====== مرحله ۳ و ۴: نگهبان فرآیندها (Monitor) و جمع‌آوری نتایج ======
     * ================================================================= */
    long total_matches = 0;
    int active_processes = cfg->num_processes;

    printf("[Manager] Monitoring loop started (WNOHANG enabled)...\n");

    while (active_processes > 0) {
        int status;
        // استفاده از WNOHANG برای مانیتورینگ غیرمسدودکننده (Live Polling)
        pid_t exited_pid = waitpid(-1, &status, WNOHANG);

        if (exited_pid > 0) {
            // پیدا کردن این که کدام جایگاه (Slot) خارج شده است
            int slot = -1;
            for (int i = 0; i < cfg->num_processes; i++) {
                if (child_pids[i] == exited_pid) {
                    slot = i;
                    break;
                }
            }

            if (slot == -1) continue; // فرآیند ناشناخته

            // بررسی خروج موفقیت‌آمیز فرآیند فرزند
            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                /* ------ مرحله ۴: خواندن نتیجه از لوله ------ */
                long count = 0;
                if (read(pipe_read_fds[slot], &count, sizeof(long)) > 0) {
                    total_matches += count;
                }
                close(pipe_read_fds[slot]);
                active_processes--;
                printf("[Manager] Searcher %d (PID: %d) finished cleanly. Matches read: %ld\n",
                       slot, exited_pid, count);
            }
            else {
                /* ------ مرحله ۳: فرآیند کِرَش کرده یا خطا داده! احیا فرآیند ------ */
                printf("[Manager] 🔥 WARNING: Searcher %d (PID: %d) crashed or failed! Restarting...\n",
                       slot, exited_pid);

                // بستن لوله قدیمی و مرده
                close(pipe_read_fds[slot]);

                // ساخت لوله جدید برای فرآیند جدید
                int fd[2];
                if (pipe(fd) < 0) { perror("pipe"); exit(EXIT_FAILURE); }

                pid_t new_pid = fork();
                if (new_pid < 0) { perror("fork"); exit(EXIT_FAILURE); }

                if (new_pid == 0) {
                    /* ----------- فرآیند فرزندِ احیا شده ----------- */
                    close(fd[0]);
                    printf("[Searcher %d] (RESTARTED PID: %d) Running again for the same files...\n",
                           slot, getpid());

                    long dummy_match_count = process_file_counts[slot] * 10;
                    write(fd[1], &dummy_match_count, sizeof(long));
                    close(fd[1]);

                    // آزادسازی حافظه فرعی
                    for (int p = 0; p < cfg->num_processes; p++) {
                        for (int j = 0; j < process_file_counts[p]; j++) free(process_files[p][j]);
                        free(process_files[p]);
                    }
                    free(process_files); free(process_file_counts); free(process_capacities);
                    free(child_pids); free(pipe_read_fds);

                    exit(EXIT_SUCCESS);
                }
                else {
                    /* ----------- والد ----------- */
                    close(fd[1]);
                    // به‌روزرسانی اطلاعات ردیابی با PID و لولۀ جدید
                    child_pids[slot] = new_pid;
                    pipe_read_fds[slot] = fd[0];
                }
            }
        }
        else if (exited_pid == 0) {
            // هیچ فرآیندی فعلاً تغییر وضعیت نداده؛ کمی مکث برای جلوگیری از مصرف ۱۰۰٪ پردازنده
            usleep(10000); // ۱۰ میلی‌ثانیه
        }
        else {
            // خطای غیرمنتظره در waitpid یا اتمام فرآیندها
            break;
        }
    }

    /* ====== پاک‌سازی و آزادسازی حافظه‌ها در والد ====== */
    for (int i = 0; i < cfg->num_processes; i++) {
        for (int j = 0; j < process_file_counts[i]; j++) {
            free(process_files[i][j]);
        }
        free(process_files[i]);
    }
    free(process_files); free(process_file_counts); free(process_capacities);
    free(child_pids); free(pipe_read_fds);

    // برگرداندن مجموع کل نتایج خوانده شده از لوله‌ها
    return total_matches;
}
