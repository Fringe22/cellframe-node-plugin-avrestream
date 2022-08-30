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

#define AVRS_CH_PKT_CLUSTER_TYPE_CREATE             0x01
#define AVRS_CH_PKT_CLUSTER_TYPE_DESTROY            0x02
#define AVRS_CH_PKT_CLUSTER_TYPE_CHANGE             0x03
#define AVRS_CH_PKT_CLUSTER_TYPE_INFO               0x04
#define AVRS_CH_PKT_CLUSTER_TYPE_LIST               0x05
#define AVRS_CH_PKT_CLUSTER_TYPE_MEMBER_JOIN        0x06
#define AVRS_CH_PKT_CLUSTER_TYPE_MEMBER_LEFT        0x07
#define AVRS_CH_PKT_CLUSTER_TYPE_CONTENT_ADD        0x08
#define AVRS_CH_PKT_CLUSTER_TYPE_CONTENT_UPDATE     0x09
#define AVRS_CH_PKT_CLUSTER_TYPE_CONTENT_DEL        0x0A
#define AVRS_CH_PKT_CLUSTER_TYPE_BALANCE_REQUEST    0x0B
#define AVRS_CH_PKT_CLUSTER_TYPE_BALANCE_RESPONSE   0x0C
#define AVRS_CH_PKT_CLUSTER_TYPE_ROUTE_ADD          0x0D
#define AVRS_CH_PKT_CLUSTER_TYPE_ROUTE_DEL          0x0E
#define AVRS_CH_PKT_CLUSTER_TYPE_ROUTE_FIND         0x0F
#define AVRS_CH_PKT_CLUSTER_TYPE_ROUTE_CHECK        0x10

#define AVRS_CH_PKT_CLUSTER_ARG_TITLE                0x0001
#define AVRS_CH_PKT_CLUSTER_ARG_SETUP                0x0002
#define AVRS_CH_PKT_CLUSTER_ARG_ENCRYPTED            0x0003
#define AVRS_CH_PKT_CLUSTER_ARG_ROLE_ASSIGN          0x0004

#define AVRS_CH_PKT_CLUSTER_ARG_MEMBERS_COUNT        0x0010
#define AVRS_CH_PKT_CLUSTER_ARG_MEMBERS_COUNT_MAX    0x0011
#define AVRS_CH_PKT_CLUSTER_ARG_MEMBER               0x0013

#define AVRS_CH_PKT_CLUSTER_ARG_CODEC_VIDEO          0x0020
#define AVRS_CH_PKT_CLUSTER_ARG_CODEC_AUDIO          0x0021
#define AVRS_CH_PKT_CLUSTER_ARG_REENCODE             0x0022

// Cluster control packet
typedef struct avrs_ch_pkt_cluster{
    uint8_t type; // Operation code or packet type
    byte_t padding[7];
    byte_t args[]; // Operation args in TSD format
} DAP_ALIGN_PACKED avrs_ch_pkt_cluster_t;

#define AVRS_CH_PKT_SESSION_TYPE_OPEN                0x01
#define AVRS_CH_PKT_SESSION_TYPE_UPDATE              0x02
#define AVRS_CH_PKT_SESSION_TYPE_CLOSE               0x03

#define AVRS_CH_PKT_SESSION_TYPE_CONTENT_ADD         0x10
#define AVRS_CH_PKT_SESSION_TYPE_CONTENT_DEL         0x11
#define AVRS_CH_PKT_SESSION_TYPE_CONTENT_UPDATE      0x12

#define AVRS_CH_PKT_SESSION_TYPE_CLUSTER_ADD         0x20
#define AVRS_CH_PKT_SESSION_TYPE_CLUSTER_DEL         0x21
#define AVRS_CH_PKT_SESSION_TYPE_CLUSTER_UPDATE      0x22

#define AVRS_CH_PKT_SESSION_ARG_ID                   0x0001
#define AVRS_CH_PKT_SESSION_ARG_PKEY_HASH            0x0002

// Session control packet
typedef struct avrs_ch_pkt_session{
    uint8_t type; // Operation code or packet type
    byte_t padding[7];
    byte_t args[]; // Operation args in TSD format
} DAP_ALIGN_PACKED avrs_ch_pkt_session_t;



// Content packet
typedef struct avrs_ch_pkt_content{
    uint8_t type;  // Content type
    byte_t padding[3];
    uint32_t content_id; // Content id in session
    byte_t data[]; // Data
} DAP_ALIGN_PACKED avrs_ch_pkt_content_t;

#define AVRS_CH_PKT_CONTENT_TYPE_ACTION_REQUEST      0x01
#define AVRS_CH_PKT_CONTENT_TYPE_ACTION_RESPONSE     0x02
#define AVRS_CH_PKT_CONTENT_TYPE_STATE               0x03
#define AVRS_CH_PKT_CONTENT_TYPE_METADATA            0x04
#define AVRS_CH_PKT_CONTENT_TYPE_INFO                0x05
#define AVRS_CH_PKT_CONTENT_TYPE_AUDIO               0x10
#define AVRS_CH_PKT_CONTENT_TYPE_VIDEO               0x11

typedef struct avrs_ch_pkt_error{
    int code;
    char text[];
} avrs_ch_pkt_error_t;


int avrs_ch_pkt_send_error(dap_stream_ch_t * a_ch, int a_code, const char * a_text);
