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

static inline bool safe_allocation_size(size_t n, size_t objectsize){
  return objectsize == 0 || n <= SIZE_MAX / objectsize;
}

static inline bool all_safe_allocation_size(size_t n, size_t m, ...){
  va_list args;
  va_start(args, m);

  for (size_t i = 0; i < m; i++) {
    if (!safe_allocation_size(n, va_arg(args, size_t))) {
      va_end(args);
      return false;
    }
  }

  va_end(args);
  return true;
}

#endif
