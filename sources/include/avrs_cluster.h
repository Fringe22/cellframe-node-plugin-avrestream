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
#include <dap_hash.h>
#include <dap_sign.h>
#include <dap_list.h>
#include "uthash.h"

#include "avrs.h"
#include "avrs_session.h"

typedef struct avrs_cluster_member_addr{
    dap_chain_net_id_t net_id;
    dap_chain_node_addr_t node_addr;
} avrs_cluster_member_addr_t; // Member ID

typedef struct avrs_cluster_member
{
    dap_hash_fast_t id; // Based on its pkey hash
    avrs_cluster_member_addr_t addr; // Member addr

    struct avrs_cluster * cluster;
    UT_hash_handle hh, hh_servers;
} avrs_cluster_member_t;

typedef struct avrs_cluster
{
    dap_hash_fast_t id;
    UT_hash_handle hh;

    avrs_cluster_member_t * members;
    avrs_cluster_member_t * members_servers;
    dap_list_t * members_balancers;
    byte_t pvt[];
} avrs_cluster_t;

avrs_cluster_t *avrs_cluster_new();
void avrs_cluster_delete(avrs_cluster_t * a_cluster);
avrs_cluster_member_t* avrs_cluster_member_create(avrs_cluster_t * a_cluster, dap_sign_t * a_member_sign, avrs_role_t a_member_role);
void avrs_cluster_member_delete(avrs_cluster_member_t * a_member);

avrs_cluster_t *avrs_cluster_deserialize_from_json(const char * a_json_str );
char *avrs_cluster_serialize_to_json(const avrs_cluster_t * a_cluster);
