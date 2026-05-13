#ifndef SEARCH_H
#define SEARCH_H

/* ════════════════════════════════════════════════════════════════
 *  search.h
 * ════════════════════════════════════════════════════════════════ */

/*
 * search_file — فایل را خط‌به‌خط می‌خواند و pattern را جستجو می‌کند.
 * Returns: تعداد خطوطی که pattern در آن‌ها یافت شد، یا -1 در صورت خطا.
 */
long search_file(const char *filepath, const char *pattern);

#endif /* SEARCH_H */
