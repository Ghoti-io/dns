/*
 * SPDX-License-Identifier: LGPL-3.0-only
 *
 * Copyright (C) 2026 Corey Pennycuff
 *
 * This file is part of Ghoti.io DNS.
 *
 * Ghoti.io DNS is free software: you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License version 3 as published by
 * the Free Software Foundation.
 *
 * Ghoti.io DNS is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

/**
 * @file core.h
 *
 * Result codes and the version this build reports.
 */

#ifndef GHOTI_IO_GDNS_CORE_H
#define GHOTI_IO_GDNS_CORE_H

#include <ghoti.io/dns/macros.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Result of an operation.
 *
 * Zero is success. ::GDNS_RESULT_COUNT closes the enum so that a test can
 * check the string table is complete. This is the vocabulary the Ghoti.io
 * libraries share, in their order, so a value means the same thing in each of
 * them. No function of this library returns one yet, because none of them can
 * fail; a code this library comes to need is added before
 * ::GDNS_RESULT_COUNT, so the values here keep their numbers.
 */
typedef enum {
  GDNS_OK = 0,          ///< Operation succeeded.
  GDNS_ERR_IO,          ///< A read, a write or an operating-system call failed.
  GDNS_ERR_FORMAT,      ///< The input is not in a format this library handles.
  GDNS_ERR_UNSUPPORTED, ///< A feature this library does not implement.
  GDNS_ERR_LIMIT,       ///< A limit was exceeded; nothing is truncated instead.
  GDNS_ERR_CORRUPT,     ///< The format is right and the bytes are wrong.
  GDNS_ERR_OOM,         ///< The allocator returned NULL.
  GDNS_ERR_INVALID,     ///< A caller-supplied argument is wrong.
  GDNS_ERR_INTERNAL,    ///< The library's own invariant failed; a bug.
  GDNS_RESULT_COUNT     ///< Number of result codes; not itself one.
} GDNS_Result;

/**
 * @brief Convert a result code to a human-readable string.
 *
 * @param result The result code, including a value outside the enum.
 * @return A static description, never NULL; it must not be freed. Every code
 *         has its own, and a value outside the enum is "Unknown error".
 */
GDNS_API const char * gdns_result_string(GDNS_Result result);

/**
 * @brief The version of the library that is linked.
 *
 * ::GDNS_VERSION_STRING is the version of the headers a program was
 * compiled against; this is the version of the library it runs with.
 *
 * @return A static string such as "1.2.3", never NULL.
 */
GDNS_API const char * gdns_version_string(void);

/**
 * @brief The linked library's version, packed as ::GDNS_MAKE_VERSION.
 *
 * @return The packed version, which compares with `<` and `==`.
 */
GDNS_API unsigned gdns_version_number(void);

#ifdef __cplusplus
}
#endif

#endif // GHOTI_IO_GDNS_CORE_H
