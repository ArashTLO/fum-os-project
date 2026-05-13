/* ════════════════════════════════════════════════════════════════
 *  manager.c  —  STARTER / EXAMPLE
 *
 *  ⚠  این فایل یک نقطه‌ی شروع است، نه پیاده‌سازی کامل.
 *  ⚠  کامپایل شدن این کد به‌معنای صحیح یا کامل بودن آن نیست.
 *
 *  آنچه در اینجا نشان داده شده (مثال):
 *    ✓  ساختار پایه‌ی fork() loop
 *    ✓  wait() ساده برای جمع‌آوری فرزندان
 *
 *  آنچه باید پیاده‌سازی کنید:
 *    □  فهرست‌کردن فایل‌های داخل directory و توزیع بین Searcherها
 *    □  ساختن pipe() برای هر Searcher پیش از fork
 *    □  Process Monitor: waitpid() با WNOHANG + راه‌اندازی مجدد
 *         در صورت خاتمه‌ی غیرعادی فرزند
 *    □  خواندن نتیجه از pipe هر Searcher
 *    □  جمع‌آوری total_matches از همه Searcherها
 * ════════════════════════════════════════════════════════════════ */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include "manager.h"
#include "searcher.h"
#include "types.h"

/* ----------------------------------------------------------------
 *  ⚠  EXAMPLE — این تابع فقط ساختار fork() را نشان می‌دهد.
 *
 *  مشکلات این پیاده‌سازی که باید برطرف کنید:
 *    - هیچ pipe ای ساخته نشده (نتیجه منتقل نمی‌شود)
 *    - هیچ فایلی به Searcher داده نشده
 *    - اگر یک Searcher crash کند، Manager آن را restart نمی‌کند
 * ---------------------------------------------------------------- */
static void spawn_searchers(const config_t *cfg, pid_t *pids)
{
    for (int i = 0; i < cfg->num_processes; i++) {

        /* TODO: پیش از fork، یک pipe() برای این Searcher بسازید:
         *   int fd[2];
         *   pipe(fd);
         */

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            /* ── فرآیند فرزند: Searcher ── */

            /* TODO: سر خواندن pipe را ببندید (fd[0])          */
            /* TODO: فهرست فایل‌های مربوط به این Searcher را    *
             *       از Manager دریافت کنید                     */

            run_searcher(cfg, i,
                         -1,    /* TODO: fd[1] — سر نوشتن pipe */
                         NULL,  /* TODO: file_list              */
                         0);    /* TODO: file_count             */
            exit(EXIT_SUCCESS);
        }

        /* ── فرآیند والد: Manager ── */
        /* TODO: سر نوشتن pipe را ببندید (fd[1]) */
        pids[i] = pid;
    }
}

/* ---------------------------------------------------------------- */
long run_manager(const config_t *cfg)
{
    pid_t *pids = calloc(cfg->num_processes, sizeof(pid_t));
    if (!pids) { perror("calloc"); exit(EXIT_FAILURE); }

    /* TODO: فهرست فایل‌های داخل cfg->directory را بسازید       */
    /* TODO: فایل‌ها را به‌صورت یکنواخت بین P Searcher تقسیم کنید */

    spawn_searchers(cfg, pids);

    long total_matches = 0;

    /* ⚠  EXAMPLE — این حلقه‌ی ساده را با Process Monitor جایگزین کنید.
     *
     *  Process Monitor واقعی باید:
     *    - با WNOHANG پیوسته وضعیت فرزندان را بررسی کند
     *    - اگر WIFSIGNALED(status) یا WEXITSTATUS(status) != 0 بود،
     *      یک Searcher جدید برای همان بخش از فایل‌ها fork کند
     *    - نتیجه را از pipe بخواند و به total_matches اضافه کند
     */
    for (int i = 0; i < cfg->num_processes; i++) {
        int status;
        waitpid(pids[i], &status, 0);

        /* TODO: نتیجه را از pipe[i] بخوانید:
         *   searcher_result_t result;
         *   read(pipe_fds[i][0], &result, sizeof(result));
         *   total_matches += result.match_count;
         */
    }

    free(pids);
    return total_matches;
}
