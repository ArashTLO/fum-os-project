#ifndef SEARCHER_H
#define SEARCHER_H

#include "types.h"

/* ════════════════════════════════════════════════════════════════
 *  searcher.h
 * ════════════════════════════════════════════════════════════════ */

/*
 * run_searcher — نقطه‌ی ورود فرآیند Searcher (اجرا می‌شود در فرزند)
 *
 * مسئولیت‌ها:
 *   - دریافت فهرست فایل‌های مسئولیت این Searcher
 *   - ساختن Thread Pool با T نخ
 *   - پر کردن Work Queue با مسیر فایل‌ها
 *   - ارسال نتیجه به Manager از طریق pipe
 *
 * pipe_write_fd: سر نوشتن pipe که Manager ساخته است
 */
void run_searcher(const config_t *cfg, int searcher_id, int pipe_write_fd,
                  char **file_list, int file_count);

#endif /* SEARCHER_H */
