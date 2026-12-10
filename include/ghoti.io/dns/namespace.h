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
 * @file namespace.h
 *
 * Maps every public name of this library into its version namespace.
 *
 * Kept in one file rather than beside each declaration: a type rename has to
 * be in effect before any struct tag that uses the name, and an internal
 * header may define such a tag without including the public header that
 * declares the typedef.
 *
 * `make check-symbols` fails if an exported symbol is missing from this list.
 */

#ifndef GHOTI_IO_GDNS_NAMESPACE_H
#define GHOTI_IO_GDNS_NAMESPACE_H

#include <ghoti.io/dns/libver.h>

/// @cond HIDDEN_SYMBOLS

/* Public types. GCU_* names are cutil's, and cutil has already renamed them. */
#define GDNS_Allocator GHOTIIO_DNS(GDNS_Allocator)
#define GDNS_Result GHOTIIO_DNS(GDNS_Result)

/* Public functions. */
#define gdns_allocator_default GHOTIIO_DNS(gdns_allocator_default)
#define gdns_result_string GHOTIIO_DNS(gdns_result_string)
#define gdns_version_number GHOTIIO_DNS(gdns_version_number)
#define gdns_version_string GHOTIIO_DNS(gdns_version_string)

/// @endcond

#endif // GHOTI_IO_GDNS_NAMESPACE_H
