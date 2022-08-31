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
#include "avrs.h"
#include "dap_guiid.h"
#include "dap_list.h"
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

static avrs_cluster_t * s_new();
static int s_add(avrs_cluster_t * a_cluster);

/**
 * @brief avrs_cluster_new
 * @param a_options
 * @return
 */
avrs_cluster_t *avrs_cluster_new(avrs_cluster_options_t * a_options)
{
    return avrs_cluster_new_from(dap_guuid_new(), a_options);
}

/**
 * @brief avrs_cluster_new_from
 * @param a_guuid
 * @param a_options
 * @return
 */
avrs_cluster_t *avrs_cluster_new_from(dap_guuid_t a_guuid, avrs_cluster_options_t * a_options)
{
    avrs_cluster_t * l_ret = s_new();
    if(a_options)
        memcpy(&l_ret->options, a_options, sizeof(l_ret->options));

    l_ret->guuid = a_guuid;
    HASH_ADD_KEYPTR(hh, s_clusters, &l_ret->guuid, sizeof(l_ret->guuid), l_ret);
    return l_ret;
}

avrs_cluster_t *avrs_cluster_find(dap_guuid_t a_guuid)
{
    avrs_cluster_t * l_ret = NULL;
    HASH_FIND_PTR(s_clusters,&a_guuid, l_ret);
    return l_ret;
}


/**
 * @brief s_new
 * @return
 */
static avrs_cluster_t * s_new()
{
    avrs_cluster_t * l_ret = DAP_NEW_Z_SIZE(avrs_cluster_t, sizeof(avrs_cluster_t) + sizeof(avrs_cluster_pvt_t));
    return l_ret;
}

/**
 * @brief s_add
 * @param a_cluster
 * @return
 */
static int s_add(avrs_cluster_t * a_cluster)
{
    avrs_cluster_t * l_check = avrs_cluster_find(a_cluster->guuid);
    if(l_check)
        return -1;

    HASH_ADD_KEYPTR(hh, s_clusters, &a_cluster->guuid, sizeof(a_cluster->guuid), a_cluster);
    return 0;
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
avrs_cluster_member_t* avrs_cluster_member_create(avrs_cluster_t * a_cluster, dap_hash_fast_t * a_member_id)
{
    avrs_cluster_member_t * l_member = avrs_cluster_member_find(a_cluster, a_member_id);
    if(l_member){
        char l_member_id_str[DAP_HASH_FAST_SIZE*2+3];
        dap_hash_fast_to_str(a_member_id, l_member_id_str, sizeof(l_member_id_str));
        log_it(L_WARNING, "Trying to add member %s but its already present in cluster ",
                l_member_id_str);
        return NULL;
    }

    l_member = DAP_NEW_Z(avrs_cluster_member_t);
    l_member->cluster = a_cluster;
    memcpy(&l_member->id, a_member_id, sizeof(l_member->id));
    HASH_ADD(hh, a_cluster->members, id, sizeof(l_member->id), l_member);
    return l_member;
}

/**
 * @brief avrs_cluster_member_delete
 * @param a_member
 */
void avrs_cluster_member_delete(avrs_cluster_member_t * a_member)
{
    HASH_DELETE(hh, a_member->cluster->members, a_member);
    DAP_DELETE(a_member);
}

/**
 * @brief avrs_cluster_member_find
 * @param a_cluster
 * @param a_member_id
 * @return
 */
avrs_cluster_member_t* avrs_cluster_member_find(avrs_cluster_t * a_cluster, dap_hash_fast_t * a_member_id)
{
    avrs_cluster_member_t * l_member = NULL;
    HASH_FIND(hh,a_cluster->members,a_member_id, sizeof(*a_member_id), l_member);
    return l_member;
}

