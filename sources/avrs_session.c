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
#include "avrs_content.h"

#include "avrs_session.h"
#include "dap_common.h"
#include "dap_sign.h"
#include "uthash.h"
#include <stdint.h>

#define LOG_TAG "avrs_session"

typedef struct avrs_session_pvt{
    // Cluster dynamic array
    avrs_cluster_t ** cluster;
    avrs_cluster_member_t ** cluster_member; // Pointer to its member for this cluster
    size_t cluster_id_size;
    size_t cluster_id_size_max;

    // Content dynamic array
    avrs_content_t **content;
    size_t content_id_size;
    size_t content_id_size_max;

} avrs_session_pvt_t;
#define PVT(a) ((avrs_session_pvt_t*)(a->_pvt))

static avrs_session_t * s_sessions = NULL;

/**
 * @brief avrs_session_new
 * @param a_cluster
 * @param a_id
 * @return
 */
avrs_session_t * avrs_session_new( dap_sign_t * a_sign_id)
{
    dap_hash_fast_t l_id={};
    avrs_session_t * l_session = NULL;
    dap_sign_get_pkey_hash(a_sign_id, &l_id);
    HASH_FIND(hh,s_sessions, &l_id, sizeof(l_id), l_session);
    if(l_session){ // Already present
        return NULL;
    }

    l_session = DAP_NEW_Z_SIZE(avrs_session_t,sizeof(avrs_session_t) + sizeof(avrs_session_pvt_t));
    avrs_session_pvt_t * l_session_pvt = PVT(l_session);


    l_session_pvt->cluster_id_size_max = 0x0f;
    l_session_pvt->cluster = DAP_NEW_Z_SIZE(avrs_cluster_t*,sizeof(avrs_cluster_t*)* l_session_pvt->cluster_id_size_max);

    l_session_pvt->content_id_size_max = 0xff;
    l_session_pvt->content = DAP_NEW_Z_SIZE(avrs_content_t*,sizeof(avrs_content_t*)* l_session_pvt->content_id_size_max);

    return l_session;
}

/**
 * @brief avrs_session_find
 * @param a_sign_id
 * @return
 */
avrs_session_t * avrs_session_find( dap_sign_t * a_sign_id)
{
    dap_hash_fast_t l_id={};
    avrs_session_t * l_session = NULL;
    dap_sign_get_pkey_hash(a_sign_id, &l_id);
    HASH_FIND(hh,s_sessions, &l_id, sizeof(l_id), l_session);
    return l_session;
}

/**
 * @brief avrs_session_delete
 * @param a_session
 */
void avrs_session_delete(avrs_session_t * a_session)
{
    avrs_session_pvt_t * l_session_pvt = PVT(a_session);
    DAP_DELETE(l_session_pvt->cluster );
    DAP_DELETE(l_session_pvt->content );
}

/**
 * @brief avrs_session_get_content
 * @param a_session
 * @param a_content_id
 * @return
 */
avrs_content_t * avrs_session_get_content(avrs_session_t *a_session, uint32_t a_content_id)
{
    if(a_content_id < PVT(a_session)->content_id_size_max )
        return PVT(a_session)->content[a_content_id];
    else
        return NULL;
}

/**
 * @brief avrs_session_get_cluster
 * @param a_session
 * @param a_cluster_id
 * @return
 */
avrs_cluster_t * avrs_session_get_cluster(avrs_session_t *a_session, uint32_t a_cluster_id)
{
    if(a_cluster_id < PVT(a_session)->cluster_id_size_max )
        return PVT(a_session)->cluster[a_cluster_id];
    else
        return NULL;

}
