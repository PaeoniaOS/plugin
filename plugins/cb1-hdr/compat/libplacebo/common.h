/* SPDX-License-Identifier: LGPL-2.1-or-later */
/* Minimal libplacebo common API visibility shim for CB1 2.3 compat headers. */
#ifndef LIBPLACEBO_COMMON_H_
#define LIBPLACEBO_COMMON_H_

#ifndef PL_API
# if defined(_WIN32) || defined(__CYGWIN__)
#  define PL_API
# else
#  define PL_API __attribute__((visibility("default")))
# endif
#endif

#ifndef PL_API_BEGIN
# ifdef __cplusplus
#  define PL_API_BEGIN extern "C" {
#  define PL_API_END }
# else
#  define PL_API_BEGIN
#  define PL_API_END
# endif
#endif

#endif /* LIBPLACEBO_COMMON_H_ */
