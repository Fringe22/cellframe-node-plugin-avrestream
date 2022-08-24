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
#include <dap_enc_key.h>
#include "avrs_ch.h"

#include "avrs_cluster.h"
typedef struct avrs_session{
    dap_hash_fast_t id; // ID is remote client's pkey hash to identifiy strong this
    dap_enc_key_t * enc_key; // If it has its own encryption for p2p streaming without reencoding

    avrs_ch_t * avrs_ch; // If NULL connection is not present on current node

} avrs_session_t;
