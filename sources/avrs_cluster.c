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
#include "avrs_cluster.h"
#include "dap_chain_common.h"
#include "dap_common.h"
#include "dap_hash.h"
#include "dap_math_ops.h"
#include "dap_uuid.h"
#include "dap_time.h"
#include "uthash.h"
#define LOG_TAG "avrs_cluster"


typedef struct avrs_cluster_pvt
{
    avrs_cluster_member_t * members;
    avrs_cluster_member_t * owners;
} avrs_cluster_pvt_t;

avrs_cluster_t * s_clusters = NULL;

#define PVT(a)  ( (avrs_cluster_pvt_t *) (a->pvt) )


/**
 * @brief avrs_cluster_new
 * @return
 */
avrs_cluster_t *avrs_cluster_new()
{
    avrs_cluster_t * l_ret = DAP_NEW_Z_SIZE(avrs_cluster_t, sizeof(avrs_cluster_t) + sizeof(avrs_cluster_pvt_t));
    struct {
        uint128_t uuid;
        dap_time_t time;
    } l_id_base = {
        .uuid = dap_uuid_generate_uint128(),
        .time = dap_time_now()
    };
    dap_hash_fast(&l_id_base,sizeof(l_id_base), &l_ret->id);
    HASH_ADD_KEYPTR(hh, s_clusters, &l_ret->id, sizeof(l_ret->id), l_ret);
    return l_ret;
}

/**
 * @brief avrs_cluster_add_member
 * @param a_cluster
 * @param a_net_id
 * @param a_node_addr
 * @param a_avrs_ch
 * @return
 */
int avrs_cluster_add_member(avrs_cluster_t * a_cluster, dap_chain_net_id_t a_net_id, dap_chain_node_addr_t * a_node_addr, avrs_ch_t * a_avrs_ch)
{
    avrs_cluster_member_id_t l_member_id = {
        .net_id = a_net_id,
        .node_addr = *a_node_addr
    };
    avrs_cluster_member_t * l_member = NULL;
    HASH_FIND(hh,PVT(a_cluster)->members,&l_member_id, sizeof(l_member_id), l_member);
    if(l_member){
        log_it(L_WARNING, "Trying to add member %" DAP_UINT64_FORMAT_U"-" NODE_ADDR_FP_STR " but its already present in cluster ",
               a_net_id.uint64, NODE_ADDR_FP_ARGS(a_node_addr) );
        return -1;
    }

    l_member = DAP_NEW_Z(avrs_cluster_member_t);
    memcpy(&l_member->id, &l_member_id, sizeof(l_member->id));
    l_member->remote.avrs_ch = a_avrs_ch;
    HASH_ADD(hh, PVT(a_cluster)->members, id, sizeof(l_member->id), l_member);
    return 0;
}

/**
 * @brief avrs_cluster_deserialize_from_json
 * @param a_json_str
 * @return
 */
avrs_cluster_t *avrs_cluster_deserialize_from_json(const char * a_json_str )
{
    avrs_cluster_t * l_ret = avrs_cluster_new();
    return l_ret;
}

/**
 * @brief avrs_cluster_serialize_to_json
 * @param a_cluster
 * @return
 */
char *avrs_cluster_serialize_to_json(const avrs_cluster_t * a_cluster)
{
    char * l_ret = NULL;
    return l_ret;
}

