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
#include <dap_strfuncs.h>
#include <dap_list.h>
#include <dap_stream_ch_proc.h>

#include "avrs.h"
#include "avrs_cluster.h"
#include "avrs_session.h"
#include "avrs_content.h"
#include "avrs_ch_pkt.h"

#include "avrs_ch.h"
#include "avrs_ch_cluster.h"
#include "dap_guiid.h"
#include "dap_hash.h"
#include "dap_sign.h"
#include "dap_stream_ch.h"
#include "dap_stream_ch_pkt.h"
#include "dap_tsd.h"

#define LOG_TAG "avrs_ch"

typedef struct avrs_ch_pvt{
    avrs_session_t * session;
} avrs_ch_pvt_t;

#define PVT(a) ((avrs_ch_pvt_t*)(a->_pvt))

static void s_ch_callback_new(dap_stream_ch_t * a_ch, void * a_arg);
static void s_ch_callback_delete(dap_stream_ch_t * a_ch, void * a_arg);
static void s_ch_callback_pkt_in(dap_stream_ch_t * a_ch, void * a_arg);
static void s_ch_callback_pkt_out(dap_stream_ch_t * a_ch, void * a_arg);

static inline void s_pkt_in_content(avrs_ch_t * a_avrs_ch, avrs_ch_pkt_content_t * a_pkt, size_t a_pkt_data_size);
static inline void s_pkt_in_session(avrs_ch_t * a_avrs_ch, avrs_ch_pkt_session_t * a_pkt, size_t a_pkt_args_size);
static inline void s_pkt_in_retcode(avrs_ch_t * a_avrs_ch, int32_t a_code, const char * a_text);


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
    avrs_ch_t * l_avrs_ch = DAP_NEW_Z_SIZE(avrs_ch_t,sizeof(avrs_ch_t) + sizeof(avrs_ch_pvt_t));
    avrs_ch_pvt_t * l_avrs_ch_pvt = PVT(l_avrs_ch);
    a_ch->internal = l_avrs_ch;
}

/**
 * @brief s_ch_callback_delete
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_delete(dap_stream_ch_t * a_ch, void * a_arg)
{
    avrs_ch_t * l_avrs_ch = AVRS_CH(a_ch);
    avrs_ch_pvt_t * l_avrs_ch_pvt = PVT(l_avrs_ch);
}

/**
 * @brief s_ch_callback_pkt_in
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_pkt_in(dap_stream_ch_t * a_ch, void * a_arg)
{
    dap_stream_ch_pkt_t * l_ch_pkt = (dap_stream_ch_pkt_t *) a_arg;
    avrs_ch_t * l_avrs_ch = AVRS_CH(a_ch);
    if(l_ch_pkt){
        log_it(L_CRITICAL, "Received NULL packet in pkt_in callback");
        return;
    }
    switch (l_ch_pkt->hdr.type ){
        case 'C':{ // Cluster control packet
            if(l_ch_pkt->hdr.size < sizeof(avrs_ch_pkt_cluster_t) ){
                log_it(L_WARNING, "Too small ch packet data size %u thats smaller then minimal cluster packet size %zd",
                       l_ch_pkt->hdr.size, sizeof(avrs_ch_pkt_cluster_t));
                break;
            }
            avrs_ch_pkt_cluster_t * l_pkt = (avrs_ch_pkt_cluster_t *) l_ch_pkt->data;
            size_t l_pkt_args_size = l_ch_pkt->hdr.size - sizeof(avrs_ch_pkt_cluster_t);
            avrs_ch_pkt_in_cluster(l_avrs_ch,l_pkt, l_pkt_args_size);
        };
        case 'S':{ // Session control packet
            if(l_ch_pkt->hdr.size < sizeof(avrs_ch_pkt_session_t) ){
                log_it(L_WARNING, "Too small ch packet data size %u thats smaller then minimal session packet size %zd",
                       l_ch_pkt->hdr.size, sizeof(avrs_ch_pkt_session_t));
                break;
            }
            avrs_ch_pkt_session_t * l_pkt = (avrs_ch_pkt_session_t *) l_ch_pkt->data;
            size_t l_pkt_args_size = l_ch_pkt->hdr.size - sizeof(avrs_ch_pkt_session_t);
            s_pkt_in_session(l_avrs_ch,l_pkt, l_pkt_args_size);
        };
        case 'c':{ // Content packet
            if(!PVT(l_avrs_ch)->session ){// No session, we do nothing
                debug_if( g_avrs_debug_more, L_WARNING, "Current stream channel connection has no active AVRS session");
                break;
            }
            if(l_ch_pkt->hdr.size < sizeof(avrs_ch_pkt_content_t) ){
                log_it(L_WARNING, "Too small ch packet data size %u thats smaller then minimal content packet size %zd",
                       l_ch_pkt->hdr.size, sizeof(avrs_ch_pkt_content_t));
                break;
            }

            avrs_ch_pkt_content_t * l_pkt = (avrs_ch_pkt_content_t *) l_ch_pkt->data;
            size_t l_pkt_data_size = l_ch_pkt->hdr.size - sizeof(avrs_ch_pkt_content_t);
            s_pkt_in_content(l_avrs_ch, l_pkt, l_pkt_data_size);
        };
        case 'r':{ // Ret code
            if(l_ch_pkt->hdr.size < sizeof(avrs_ch_pkt_retcode_t) ){
                log_it(L_WARNING, "Too small ch packet data size %u thats smaller then minimal retcode packet size %zd",
                       l_ch_pkt->hdr.size, sizeof(avrs_ch_pkt_retcode_t));
                break;
            }
            avrs_ch_pkt_retcode_t * l_pkt = (avrs_ch_pkt_retcode_t *) l_ch_pkt->data;
            size_t l_pkt_text_size = l_ch_pkt->hdr.size - sizeof(avrs_ch_pkt_retcode_t);
            if(l_pkt_text_size){
                if(l_pkt->text[l_pkt_text_size] != '\0' ){
                    log_it(L_WARNING, "Retcode %d has text that is not null terminated string", l_pkt->code);
                    break;

                }
                s_pkt_in_retcode(l_avrs_ch, l_pkt->code, l_pkt->text);
            }else
                s_pkt_in_retcode(l_avrs_ch, l_pkt->code, "");

        }
        default: debug_if(g_avrs_debug_more, L_WARNING, "Unknown packet with subtype %c", l_ch_pkt->hdr.type);
    }
}

/**
 * @brief s_pkt_in_retcode
 * @param a_avrs_ch
 * @param a_pkt
 */
static inline void s_pkt_in_retcode(avrs_ch_t * a_avrs_ch, int32_t a_code, const char * a_text)
{
    switch(a_code){
        case 0: log_it(L_NOTICE, "Remote: success \"%s\" (code %d)", a_text, a_code);
        default: log_it(L_WARNING, "Remote: unknown error \"%s\"(code %d)", a_text, a_code);
    }
}




/**
 * @brief s_tsd_sign_pkt_verify
 * @param a_avrs_ch
 * @param a_tsd_sign
 * @param a_tsd_offset
 * @param a_pkt
 * @param a_pkt_hdr_size
 * @param a_pkt_args_size
 * @return
 */
bool avrs_ch_tsd_sign_pkt_verify(avrs_ch_t * a_avrs_ch, dap_tsd_t * a_tsd_sign, size_t a_tsd_offset, const void * a_pkt, size_t a_pkt_hdr_size, size_t a_pkt_args_size)
{
    dap_sign_t * l_pkt_sign = (dap_sign_t*) a_tsd_sign->data;
    if(a_tsd_sign->size +sizeof(*a_tsd_sign)> a_pkt_args_size - a_tsd_offset ){
        log_it(L_WARNING, "Corrupted TSD section SIGN in packet!");
        avrs_ch_pkt_send_retcode(a_avrs_ch->ch, AVRS_ERROR_SIGN_INCORRECT, "PKT_ARG_SIGN_CORRUPTED");
        return false;
    }
    size_t l_pkt_sign_size_max = a_pkt_args_size - a_tsd_offset - sizeof(*a_tsd_sign);

    int l_ret;
    if( (l_ret = dap_sign_verify_all (l_pkt_sign,l_pkt_sign_size_max, a_pkt, a_pkt_hdr_size + a_tsd_offset ) ) != 0 ){
        switch(l_ret){
            case -3:
                log_it(L_WARNING, "TSD section is smaller than signature's header, possible corrupted!");
                avrs_ch_pkt_send_retcode(a_avrs_ch->ch, AVRS_ERROR_SIGN_INCORRECT, "PKT_TSD_TOO_SMALL");
                break;
            case -2:
                log_it(L_WARNING, "Sign has too big size fields inside, bigger than space left for sign!");
                avrs_ch_pkt_send_retcode(a_avrs_ch->ch, AVRS_ERROR_SIGN_INCORRECT, "PKT_ARG_SIGN_CORRUPTED");
            break;
            case -1:
                log_it(L_WARNING, "Packet doesn't pass signature verification, possible corrupted!");
                avrs_ch_pkt_send_retcode(a_avrs_ch->ch, AVRS_ERROR_SIGN_INCORRECT, "PKT_SIGN_DOESNT_PASS_VERIFICATION");
            break;
            default:
                log_it(L_WARNING, "Packet doesn't pass signature verification by unknown reaseon");
                avrs_ch_pkt_send_retcode(a_avrs_ch->ch, AVRS_ERROR_SIGN_INCORRECT, "PKT_SIGN_PROBLEM_UNKNOWN");
        }
        return false;
    }

    return true;
}

/**
 * @brief s_pkt_in_content
 * @param a_avrs_ch
 * @param a_pkt
 * @param a_pkt_data_size
 */
static inline void s_pkt_in_content(avrs_ch_t * a_avrs_ch, avrs_ch_pkt_content_t * a_pkt, size_t a_pkt_data_size)
{
    avrs_content_t * l_content = avrs_session_get_content(PVT(a_avrs_ch)->session, a_pkt->content_id);
    if( !l_content){
        avrs_ch_pkt_send_retcode(a_avrs_ch->ch, AVRS_ERROR_CONTENT_UNAVAILBLE, "NO_CONTENT_ID");
    };

}

/**
 * @brief s_pkt_in_session
 * @param a_avrs_ch
 * @param a_pkt
 * @param a_pkt_args_size
 */
static inline void s_pkt_in_session(avrs_ch_t * a_avrs_ch,avrs_ch_pkt_session_t * a_pkt, size_t a_pkt_args_size)
{
    switch(a_pkt->type){
        case AVRS_CH_PKT_SESSION_TYPE_OPEN:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_UPDATE:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CLOSE:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CONTENT_ADD:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CONTENT_DEL:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CONTENT_UPDATE:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CLUSTER_ADD:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CLUSTER_DEL:{
        } break;
        case AVRS_CH_PKT_SESSION_TYPE_CLUSTER_UPDATE:{
        } break;
        default:{

        }
    }
}

/**
 * @brief s_ch_callback_pkt_out
 * @param a_ch
 * @param a_arg
 */
static void s_ch_callback_pkt_out(dap_stream_ch_t * a_ch, void * a_arg)
{
    dap_stream_ch_pkt_t * l_ch_pkt = (dap_stream_ch_pkt_t *) a_arg;
    avrs_ch_t * l_avrs_ch = AVRS_CH(a_ch);
    if(l_ch_pkt){
        log_it(L_CRITICAL, "Received NULL packet in pkt_in callback");
        return;
    }
    avrs_session_t * l_session = PVT(l_avrs_ch)->session;
    if(! l_session){
        log_it(L_WARNING, "Session is not open, nothing to stream out");
        dap_stream_ch_set_ready_to_write_unsafe(a_ch, false);
        return;
    }
    for(size_t i = 0; i < l_session->content_id_size; i++ ){
        size_t l_pkt_data_size = avrs_session_content_pkt_data_size(l_session, i);
        avrs_ch_pkt_content_t *l_pkt = DAP_NEW_STACK_SIZE(avrs_ch_pkt_content_t, sizeof(avrs_ch_pkt_content_t)+ l_pkt_data_size);
        l_pkt->content_id = i;
        l_pkt->type = avrs_session_content_pkt_type(l_session, i);
        l_pkt_data_size = avrs_session_content_pkt_data_copy(l_session, i, l_pkt->data);

        avrs_session_content_pkt_next(l_session, i);
    }
    avrs_session_content_postproc(l_session);
}
