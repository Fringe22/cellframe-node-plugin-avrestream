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

#include <dap_common.h>
#include <dap_stream_ch_proc.h>

#include "avrs.h"
#include "avrs_cluster.h"
#include "avrs_session.h"
#include "avrs_content.h"

#include "avrs_ch.h"

#define LOG_TAG "avrs_ch"

typedef struct cluster_role{
    dap_hash_fast_t cluster_id;
    avrs_role_t role;
} DAP_ALIGN_PACKED cluster_role_t;

static void s_ch_callback_new(dap_stream_ch_t * a_ch, void * a_arg);
static void s_ch_callback_delete(dap_stream_ch_t * a_ch, void * a_arg);
static void s_ch_callback_pkt_in(dap_stream_ch_t * a_ch, void * a_arg);
static void s_ch_callback_pkt_out(dap_stream_ch_t * a_ch, void * a_arg);

/**
 * @brief avrs_ch_init
 * @return
 */
int avrs_ch_init()
{
    dap_stream_ch_proc_add('A',s_ch_callback_new,s_ch_callback_delete,s_ch_callback_pkt_in,s_ch_callback_pkt_out);
    return 0;
}

/**
 * @brief avrs_ch_deinit
 */
void avrs_ch_deinit()
{

}

/**
 * @brief s_ch_callback_new
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_new(dap_stream_ch_t * a_ch, void * a_arg)
{

}

/**
 * @brief s_ch_callback_delete
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_delete(dap_stream_ch_t * a_ch, void * a_arg)
{

}

/**
 * @brief s_ch_callback_pkt_in
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_pkt_in(dap_stream_ch_t * a_ch, void * a_arg)
{

}

/**
 * @brief s_ch_callback_pkt_out
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_pkt_out(dap_stream_ch_t * a_ch, void * a_arg)
{

}
