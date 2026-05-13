#ifndef WORK_QUEUE_H
#define WORK_QUEUE_H

#include "types.h"

/* ════════════════════════════════════════════════════════════════
 *  work_queue.h
 *  init و destroy کامل هستند.
 *  push / pop / done را باید در work_queue.c پیاده‌سازی کنید.
 * ════════════════════════════════════════════════════════════════ */

/* صف را با ظرفیت capacity مقداردهی اولیه می‌کند */
void work_queue_init(work_queue_t *q, int capacity);

/* منابع صف را آزاد می‌کند */
void work_queue_destroy(work_queue_t *q);

/*
 * یک مسیر فایل به انتهای صف اضافه می‌کند.
 * ⚠  باید با mutex محافظت شود و نخ‌های منتظر را بیدار کند.
 */
void work_queue_push(work_queue_t *q, const char *path);

/*
 * یک مسیر فایل از ابتدای صف بر می‌دارد.
 * اگر صف خالی است، باید با cond_wait منتظر بماند.
 * اگر صف خالی و done=1 است، NULL برمی‌گرداند.
 * ⚠  باید با mutex و cond_var پیاده‌سازی شود (بدون busy-wait).
 */
char *work_queue_pop(work_queue_t *q);

/*
 * اعلام پایان کار — done=1 می‌کند و همه نخ‌های خواب را بیدار می‌کند.
 * ⚠  باید از pthread_cond_broadcast استفاده کند.
 */
void work_queue_done(work_queue_t *q);

#endif /* WORK_QUEUE_H */
