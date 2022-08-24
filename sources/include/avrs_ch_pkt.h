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
#include <stdint.h>
#include <dap_stream_ch.h>
#include "avrs.h"
// Cluster control packet
typedef struct avrs_ch_pkt_cluster{
    uint8_t op_code; // Operation code
    uint16_t cluster_id; // Cluster id in session
} DAP_ALIGN_PACKED avrs_ch_pkt_cluster_t;

// Session control packet
typedef struct avrs_ch_pkt_session{
    uint8_t op_code; // Operation code
} DAP_ALIGN_PACKED avrs_ch_pkt_session_t;

// Content packet
typedef struct avrs_ch_pkt_content{
    uint8_t type;  // Content type
    uint32_t content_id; // Content id in session
    byte_t data[]; // Data
} DAP_ALIGN_PACKED avrs_ch_pkt_content_t;
#define AVRS_CH_PKT_CONTENT_TYPE_AUDIO  0x01
#define AVRS_CH_PKT_CONTENT_TYPE_VIDEO  0x02

typedef struct avrs_ch_pkt_error{
    int code;
    char text[];
} avrs_ch_pkt_error_t;


int avrs_ch_pkt_send_error(dap_stream_ch_t * a_ch, int a_code, const char * a_text);
