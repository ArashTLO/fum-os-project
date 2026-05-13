/* ════════════════════════════════════════════════════════════════
 *  searcher.c  —  TODO: پیاده‌سازی کامل
 *
 *  این فایل باید Thread Pool و Work Queue را راه‌اندازی کند.
 *  هیچ منطق واقعی در اینجا وجود ندارد.
 *
 *  آنچه باید پیاده‌سازی کنید:
 *    □  پر کردن work_queue با file_list
 *    □  ساختن T نخ با pthread_create()
 *    □  تابع worker_thread: pop از صف + جستجو + آپدیت شمارنده
 *    □  pthread_join برای همه نخ‌ها
 *    □  ارسال نتیجه به Manager از طریق pipe_write_fd
 * ════════════════════════════════════════════════════════════════ */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#include "searcher.h"
#include "work_queue.h"
#include "search.h"
#include "types.h"

/* ----------------------------------------------------------------
 *  worker_thread — هر نخ این تابع را اجرا می‌کند
 *
 *  arg باید به یک thread_args_t cast شود.
 * ---------------------------------------------------------------- */
static void *worker_thread(void *arg)
{
    thread_args_t *targs = (thread_args_t *)arg;
    (void)targs;

    /* TODO: در یک حلقه:
     *   1. char *path = work_queue_pop(targs->queue);
     *   2. اگر path == NULL بود، از حلقه خارج شو (کار تمام شده)
     *   3. long n = search_file(path, targs->search_string);
     *   4. pthread_mutex_lock(targs->result_mutex);
     *      (*targs->total_matches) += n;
     *      pthread_mutex_unlock(targs->result_mutex);
     */

    return NULL;
}

/* ---------------------------------------------------------------- */
void run_searcher(const config_t *cfg, int searcher_id,
                  int pipe_write_fd,
                  char **file_list, int file_count)
{
    (void)searcher_id;

    /* TODO: work_queue را مقداردهی کنید */
    /* TODO: result_mutex را مقداردهی کنید */

    long total_matches = 0;

    /* TODO: thread_args_t را برای هر نخ پر کنید */
    /* TODO: cfg->num_threads نخ با pthread_create بسازید */

    /* TODO: فایل‌های file_list را با work_queue_push به صف اضافه کنید */
    /* TODO: work_queue_done را فراخوانی کنید */

    /* TODO: با pthread_join منتظر اتمام همه نخ‌ها بمانید */

    /* نتیجه را از طریق pipe به Manager بفرستید */
    if (pipe_write_fd >= 0) {
        searcher_result_t result = {
            .searcher_id = searcher_id,
            .match_count = total_matches
        };
        /* TODO: write(pipe_write_fd, &result, sizeof(result)); */
        (void)result;
        close(pipe_write_fd);
    }

    (void)file_list;
    (void)file_count;
}
