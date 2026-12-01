#ifndef NUMERICAL_VALIDATE_H
#define NUMERICAL_VALIDATE_H

#include <stddef.h>
#include <stdarg.h>
#include <stdbool.h>

static inline bool all_nonnull(size_t n, ...) {
  va_list args;
  va_start(args, n);

  for (size_t i = 0; i < n; i++) {
    if (va_arg(args, void *) == NULL) {
      va_end(args);
      return false;
    }
  }
  
  va_end(args);
  return true;
}

#endif
