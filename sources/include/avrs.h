/*
 * Authors:
 * Dmitriy A. Gerasimov <gerasimov.dmitriy@demlabs.net>
 * DeM Labs Inc.   https://demlabs.net
 * Copyright  (c) 2022
 * All rights reserved.

 This file is part of AVReStream

 AVReStream is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 AVReStream is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with any AVReStream based project.  If not, see <http://www.gnu.org/licenses/>.
*/
#pragma once
#include <dap_common.h>
#include <dap_hash.h>

typedef enum avrs_content_type
{
    CONTENT_LOCAL_FILE   = 0x01,
    CONTENT_LOCAL_FLOW = 0x02,
    CONTENT_REMOTE_FILE   = 0x03,
    CONTENT_REMOTE_FLOW = 0x04
} avrs_content_type_t;

// Role in cluster, could be combination of different roles at same time
typedef uint16_t avrs_role_t;

// Client can only join to the cluster
#define AVRS_ROLE_CLIENT               0x0001
// Host owns cluster and can operate it as he wants
#define AVRS_ROLE_HOST                 0x0002
// Operator has limited set of permissions for cluster operations
#define AVRS_ROLE_OPERATOR             0x0004
// Server accepts connections from clients, exchanges with content info
// and provide service for others
#define AVRS_ROLE_SERVER               0x0100
// Balancer split connections and content between servers
#define AVRS_ROLE_BALANCER             0x0200


#define AVRS_ERROR_CONTENT_UNAVAILBLE        0x00000001

extern bool g_avrs_debug_more;
