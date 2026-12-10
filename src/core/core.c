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
 * @file
 *
 * Result strings.
 */

#include <ghoti.io/dns/macros.h>

#include <ghoti.io/dns/core.h>

const char * gdns_result_string(GDNS_Result result) {
  switch (result) {
  case GDNS_OK:
    return "No error";
  case GDNS_ERR_IO:
    return "I/O error";
  case GDNS_ERR_FORMAT:
    return "Invalid format";
  case GDNS_ERR_UNSUPPORTED:
    return "Unsupported feature";
  case GDNS_ERR_LIMIT:
    return "Limit exceeded";
  case GDNS_ERR_CORRUPT:
    return "Corrupt data";
  case GDNS_ERR_OOM:
    return "Out of memory";
  case GDNS_ERR_INVALID:
    return "Invalid argument";
  case GDNS_ERR_INTERNAL:
    return "Internal error";
  case GDNS_RESULT_COUNT:
    break;
  }
  return "Unknown error";
}
