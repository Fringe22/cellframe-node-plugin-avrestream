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
#include <stdint.h>
#include "uthash.h"

#include <dap_chain_common.h>
#include <dap_common.h>
#include <dap_hash.h>
#include <dap_math_ops.h>
#include <dap_sign.h>
#include <dap_uuid.h>
#include <dap_time.h>

#include "avrs_session.h"
#include "avrs_cluster.h"

#define LOG_TAG "avrs_cluster"


typedef struct avrs_cluster_pvt
{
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
    } l_hash_base = {
        .uuid = dap_uuid_generate_uint128(),
        .time = dap_time_now()
    };
    dap_hash_fast(&l_hash_base,sizeof(l_hash_base), &l_ret->hash);
    HASH_ADD_KEYPTR(hh, s_clusters, &l_ret->hash, sizeof(l_ret->hash), l_ret);
    return l_ret;
}

void avrs_cluster_delete(avrs_cluster_t * a_cluster)
{
    // TODO s_cluster_by_id compression and optimization when delete
}

/**
 * @brief avrs_cluster_member_add
 * @param a_cluster
 * @param a_member_sign
 * @param a_member_role
 * @return
 */
avrs_cluster_member_t* avrs_cluster_member_create(avrs_cluster_t * a_cluster, dap_sign_t * a_member_sign, avrs_role_t a_member_role)
{
    avrs_cluster_member_t * l_member = NULL;
    dap_hash_fast_t l_member_id = {};
    dap_sign_get_pkey_hash(a_member_sign, &l_member_id);

    HASH_FIND(hh,a_cluster->members,&l_member_id, sizeof(l_member_id), l_member);
    if(l_member){
        char l_member_id_str[DAP_HASH_FAST_SIZE*2+3];
        dap_hash_fast_to_str(&l_member_id, l_member_id_str, sizeof(l_member_id_str));
        log_it(L_WARNING, "Trying to add member %s but its already present in cluster ",
                l_member_id_str);
        return NULL;
    }

    l_member = DAP_NEW_Z(avrs_cluster_member_t);
    memcpy(&l_member->hash, &l_member_id, sizeof(l_member->hash));
    HASH_ADD(hh, a_cluster->members, hash, sizeof(l_member->hash), l_member);
    HASH_ADD(hh_servers, a_cluster->members_servers, hash, sizeof(l_member->hash), l_member);
    return l_member;
}

/**
 * @brief avrs_cluster_member_delete
 * @param a_member
 */
void avrs_cluster_member_delete(avrs_cluster_member_t * a_member)
{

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

