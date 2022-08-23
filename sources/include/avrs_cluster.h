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
#include <dap_chain_common.h>
#include <dap_pkey.h>
#include <avrs_ch.h>
#include "uthash.h"
#include "dap_hash.h"

typedef struct avrs_cluster_member_id{
    dap_chain_net_id_t net_id;
    dap_chain_node_addr_t node_addr;
} avrs_cluster_member_id_t; // Member ID

typedef struct avrs_cluster_member
{
    avrs_cluster_member_id_t id; // Member ID

    // Remote client
    struct {
        avrs_ch_t * avrs_ch; // open channel (if present)
    } remote;

    UT_hash_handle hh;
    UT_hash_handle hh_owners; // If owner
} avrs_cluster_member_t;

typedef struct avrs_cluster
{
    dap_hash_fast_t id;
    UT_hash_handle hh;
    byte_t pvt[];
} avrs_cluster_t;

avrs_cluster_t *avrs_cluster_new();
int avrs_cluster_add_member(avrs_cluster_t * a_cluster, dap_chain_net_id_t a_net_id, dap_chain_node_addr_t * a_node_addr, avrs_ch_t * a_avrs_ch);

avrs_cluster_t *avrs_cluster_deserialize_from_json(const char * a_json_str );
char *avrs_cluster_serialize_to_json(const avrs_cluster_t * a_cluster);
