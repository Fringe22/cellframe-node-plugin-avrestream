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

    l_session = DAP_NEW_Z_SIZE(avrs_session_t,sizeof(avrs_session_t));


    l_session->cluster_id_size_max = 0x0f;
    l_session->cluster = DAP_NEW_Z_SIZE(avrs_cluster_t*,sizeof(avrs_cluster_t*)* l_session->cluster_id_size_max);

    l_session->content_id_size_max = 0xff;
    l_session->content = DAP_NEW_Z_SIZE(avrs_content_t*,sizeof(avrs_content_t*)* l_session->content_id_size_max);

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
    DAP_DELETE(a_session->cluster );
    DAP_DELETE(a_session->content );
}

/**
 * @brief avrs_session_content_pkt_data_size
 * @param a_session
 * @param a_content_id
 * @return
 */
size_t avrs_session_content_pkt_data_size(avrs_session_t *a_session, size_t a_content_id)
{
    return 0;
}

/**
 * @brief avrs_session_content_pkt_data_copy
 * @param a_session
 * @param a_content_id
 * @param a_pkt_data
 * @return
 */
size_t avrs_session_content_pkt_data_copy(avrs_session_t *a_session, size_t a_content_id, void * a_pkt_data)
{
    return 0;
}

/**
 * @brief avrs_session_content_pkt_type
 * @param a_session
 * @param a_content_id
 * @return
 */
uint8_t avrs_session_content_pkt_type(avrs_session_t *a_session,  size_t a_content_id)
{
    return 0;
}

/**
 * @brief avrs_session_content_pkt_next
 * @param a_session
 * @param a_content_id
 * @return
 */
size_t avrs_session_content_pkt_next(avrs_session_t *a_session,  size_t a_content_id)
{
   return 0;
}

/**
 * @brief avrs_session_content_postproc
 * @param a_session
 */
void avrs_session_content_postproc(avrs_session_t *a_session)
{

}
