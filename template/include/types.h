#ifndef TYPES_H
#define TYPES_H

#include <pthread.h>

/* ════════════════════════════════════════════════════════════════
 *  types.h  —  تعاریف مشترک ساختارهای داده
 *  این فایل کامل است و نیازی به تغییر ندارد.
 * ════════════════════════════════════════════════════════════════ */

/* پیکربندی کلی برنامه — از آرگومان‌های خط فرمان پر می‌شود */
typedef struct {
    int   num_processes;   /* -p */
    int   num_threads;     /* -t */
    char *search_string;   /* -s */
    char *directory;       /* آرگومان موضعی آخر */
} config_t;

/* صف کار مشترک بین نخ‌های یک Searcher
 * ⚠  دسترسی به این ساختار باید با mutex محافظت شود. */
typedef struct {
    char          **paths;      /* آرایه‌ی مسیر فایل‌ها */
    int             head;
    int             tail;
    int             count;
    int             capacity;
    int             done;       /* وقتی ۱ شد، دیگر کاری نیست */
    pthread_mutex_t mutex;
    pthread_cond_t  not_empty;  /* نخ‌های منتظر را بیدار می‌کند */
} work_queue_t;

/* آرگومان‌هایی که به هر نخ worker پاس می‌شود */
typedef struct {
    work_queue_t   *queue;
    long           *total_matches;  /* شمارنده‌ی مشترک — نیاز به mutex دارد */
    pthread_mutex_t *result_mutex;
    const char     *search_string;
    int             thread_id;
} thread_args_t;

/* نتیجه‌ای که هر Searcher از طریق pipe به Manager می‌فرستد */
typedef struct {
    int  searcher_id;
    long match_count;
} searcher_result_t;

#endif /* TYPES_H */
