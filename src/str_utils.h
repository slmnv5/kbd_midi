#ifndef STR_UTILS_H
#define STR_UTILS_H

#include "generic_list.h"
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

/**

* A read-only, non-owning reference to a string slice.
* Its lifetime depends entirely on the backing string memory.
*/
typedef struct {
  const char *data;
  size_t len;
} str_view_t;

/**

* A mutable string buffer that owns or manages a fixed-size or pre-allocated array.
*/
typedef struct {
  char *data;
  size_t len;
  size_t capacity;
} str_buf_t;

#define STR_VIEW_T(lit) ((str_view_t){.data = (lit), .len = sizeof(lit) - 1})

#define STR_BUF_T(size) ((str_buf_t){.data = (char[size]){0}, .len = 0, .capacity = size})

/**

* Safely creates a str_view_t from a raw C string using a bounded scan to avoid crashes.
* @param c_str The raw null-terminated string pointer.
* @param max_scan The maximum number of bytes to safely scan looking for the null-terminator.
*/
static inline str_view_t str_view_from_c(const char *c_str, size_t max_scan) {
  if (!c_str)
    return (str_view_t){.data = NULL, .len = 0};
  size_t l = 0;
  while (l < max_scan && c_str[l] != '\0') {
    l++;
  }
  return (str_view_t){.data = c_str, .len = l};
}

/**
 * Comparator function used by the generic list library.
 */
static inline int compare_sviews(str_view_t a, str_view_t b) {
  if (a.len != b.len) {
    return (a.len < b.len) ? -1 : 1;
  }
  return memcmp(a.data, b.data, a.len);
}
/**

* Finds the first occurrence of a needle view inside a haystack view.
* @return A new str_view_t pointing to the match, or an empty view if not found.
*/
str_view_t str_view_find(str_view_t haystack, str_view_t needle);

/**

* Copies a read-only view into a mutable str_buf_t, enforcing strict capacity bounds.
* Always null-terminates the underlying destination data buffer for C compatibility.
* @return true on success, false on failure/overflow.
*/
bool str_buf_copy(str_buf_t *dest, str_view_t src);

/**
 * Extracts a substring bounded between two marker views.
 * @return A new str_view_t representing the inner slice, or an empty view if not found.
 */
str_view_t str_view_between(str_view_t src, str_view_t m1, str_view_t m2);

/**

* Converts all alphabetic characters in the mutable string buffer to uppercase.
*/
void str_buf_to_upper_case(str_buf_t *str);

/**

* Trims leading and trailing whitespace from a view without modifying original memory.
* @return A new shrunk str_view_t representing the stripped slice.
*/
str_view_t str_view_strip(str_view_t view);

/**
 * Appends a read-only string view onto the end of a mutable str_buf_t.
 * Safely enforces capacity bounds and ensures strict null-termination.
 * @return true on success, false on failure/overflow.
 */
bool str_buf_append(str_buf_t *dest, str_view_t src);

// need this specific list type for splitting strings into views
DEFINE_LIST(str_view_t, sview, compare_sviews(a, b))

/**
 * Splitting using generic list and string views.
 * Return true on success, false on failure (e.g., invalid list pointer).
 */
bool sview_from_split(list_sview_t *list, str_view_t input, str_view_t delim);

#endif // STR_UTILS_H
