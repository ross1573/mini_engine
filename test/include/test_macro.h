#pragma once

#include "config.h"
#include "debug/assert.h"

#if MSVC
#  define TEST_ENSURE(expr, ...)                        \
      if consteval {                                    \
          if (::mini::debug::evaluate(expr) == false) { \
              ::mini::debug::logEnsure(#expr);          \
          }                                             \
      } else {                                          \
          if (::mini::debug::evaluate(expr) == false) { \
              return -1;                                \
          }                                             \
      }
#else
#  define TEST_ENSURE(expr, ...)                                          \
      if consteval {                                                      \
          if (::mini::debug::evaluate(expr) == false) {                   \
              ::mini::debug::logEnsure(#expr __VA_OPT__(, ) __VA_ARGS__); \
          }                                                               \
      } else {                                                            \
          if (::mini::debug::evaluate(expr) == false) {                   \
              ::mini::debug::logEnsure(#expr __VA_OPT__(, ) __VA_ARGS__); \
              return -1;                                                  \
          }                                                               \
      }
#endif

#define TEST_FUNCTION(func)               TEST_ENSURE((func() == 0))
#define TEST_FUNCTION_TEMPLATE(func, ...) TEST_ENSURE((func<__VA_ARGS__>() == 0))

#define TEST_CONSTEXPR(func)    \
    static_assert(func() == 0); \
    TEST_FUNCTION(func)

#define TEST_CONSTEXPR_TEMPLATE(func, ...)    \
    static_assert(func<__VA_ARGS__>() == 0);  \
    TEST_FUNCTION_TEMPLATE(func, __VA_ARGS__)
