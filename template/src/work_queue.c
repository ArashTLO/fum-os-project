/* ════════════════════════════════════════════════════════════════
 *  work_queue.c  —  PARTIAL IMPLEMENTATION
 *
 *  ✓  init و destroy کامل هستند (boilerplate).
 *
 *  ⚠  push، pop، و done را باید پیاده‌سازی کنید.
 *     این سه تابع قلب همگام‌سازی پروژه هستند:
 *       - بدون mutex: race condition
 *       - بدون cond_var: busy-wait (قابل قبول نیست)
 * ════════════════════════════════════════════════════════════════ */

#include <stdlib.h>
#include <string.h>
#include "work_queue.h"

/* ----------------------------------------------------------------
 *  COMPLETE — نیازی به تغییر ندارد
 * ---------------------------------------------------------------- */
void work_queue_init(work_queue_t *q, int capacity)
{
    q->paths    = calloc(capacity, sizeof(char *));
    q->head     = 0;
    q->tail     = 0;
    q->count    = 0;
    q->capacity = capacity;
    q->done     = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_empty, NULL);
}

void work_queue_destroy(work_queue_t *q)
{
    pthread_cond_destroy(&q->not_empty);
    pthread_mutex_destroy(&q->mutex);
    free(q->paths);
}

/* ----------------------------------------------------------------
 *  TODO: پیاده‌سازی با mutex + cond_var
 * ---------------------------------------------------------------- */
void work_queue_push(work_queue_t *q, const char *path)
{
    /* TODO: pthread_mutex_lock(&q->mutex);                          */
    /* TODO: q->paths[q->tail] = (char *)path;                      */
    /* TODO: q->tail = (q->tail + 1) % q->capacity;                 */
    /* TODO: q->count++;                                             */
    /* TODO: pthread_cond_signal(&q->not_empty);  // یک نخ بیدار کن */
    /* TODO: pthread_mutex_unlock(&q->mutex);                        */
    (void)q;
    (void)path;
}

char *work_queue_pop(work_queue_t *q)
{
    /* TODO: pthread_mutex_lock(&q->mutex);                               */
    /* TODO: while (q->count == 0 && !q->done)                           */
    /*           pthread_cond_wait(&q->not_empty, &q->mutex);             */
    /* TODO: if (q->count == 0 && q->done) { unlock; return NULL; }      */
    /* TODO: char *path = q->paths[q->head];                             */
    /* TODO: q->head = (q->head + 1) % q->capacity;                      */
    /* TODO: q->count--;                                                  */
    /* TODO: pthread_mutex_unlock(&q->mutex);                             */
    /* TODO: return path;                                                 */
    (void)q;
    return NULL;
}

void work_queue_done(work_queue_t *q)
{
    /* TODO: pthread_mutex_lock(&q->mutex);                          */
    /* TODO: q->done = 1;                                            */
    /* TODO: pthread_cond_broadcast(&q->not_empty); // همه بیدار شن */
    /* TODO: pthread_mutex_unlock(&q->mutex);                        */
    (void)q;
}
