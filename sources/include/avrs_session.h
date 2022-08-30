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
#include "uthash.h"
#include <dap_common.h>
#include <dap_hash.h>
#include <dap_enc_key.h>
#include <dap_sign.h>
#include "avrs.h"
#include "avrs_ch.h"

typedef struct avrs_content avrs_content_t;
typedef struct avrs_cluster avrs_cluster_t;
typedef struct avrs_session{
    dap_hash_fast_t id; // ID is remote client's pkey hash to identifiy strong this

    dap_enc_key_t * enc_key; // If it has its own encryption for p2p streaming without reencoding
    avrs_ch_t * avrs_ch;

    UT_hash_handle hh;
    byte_t _pvt[];
} avrs_session_t;

avrs_session_t * avrs_session_new( dap_sign_t * a_sign_id);
avrs_session_t * avrs_session_find( dap_sign_t * a_sign_id);
void avrs_session_delete(avrs_session_t * a_session);

avrs_content_t * avrs_session_get_content(avrs_session_t *a_session, uint32_t a_content_id);
avrs_cluster_t * avrs_session_get_cluster(avrs_session_t *a_session, uint32_t a_cluster_id);
