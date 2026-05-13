#ifndef MANAGER_H
#define MANAGER_H

#include "types.h"

/* ════════════════════════════════════════════════════════════════
 *  manager.h
 * ════════════════════════════════════════════════════════════════ */

/*
 * run_manager — نقطه‌ی ورود فرآیند Manager
 *
 * مسئولیت‌ها:
 *   - فهرست‌کردن فایل‌های داخل cfg->directory
 *   - ساختن P فرآیند Searcher با fork()
 *   - پایش فرآیندها و راه‌اندازی مجدد در صورت crash
 *   - جمع‌آوری نتایج از طریق pipe
 *
 * Returns: تعداد کل تطابق‌های یافته‌شده
 */
long run_manager(const config_t *cfg);

#endif /* MANAGER_H */
