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

#include <assert.h>
#include <pthread.h>
#include <glib.h>
#include <gst/gst.h>
#include <gst/app/app.h>
//#include <gst/app/gstappsrc.h>
#include <uthash.h>

#include <dap_list.h>
#include <dap_strfuncs.h>

#include "avrs_content.h"
#include "dap_common.h"
#include "gst/app/gstappsink.h"
#include "gst/app/gstappsrc.h"
#include "gst/gstbin.h"
#include "gst/gstbus.h"
#include "gst/gstcaps.h"
#include "gst/gstelement.h"
#include "gst/gstobject.h"
#include "gst/gstpipeline.h"

#define LOG_TAG "avrs_content"
struct content_gst{
    avrs_content_t * content;
    GstPipeline *pipe;
    GstElement *pipe_element;
    GstBus * bus;
    guint bus_watch_id;
    union{
        GstAppSrc **app_src; // NULL if not present, number same as flows number
        GstAppSink **app_sink;
    };
};
enum content_gst_app { CONTENT_GST_APP_SINK, CONTENT_GST_APP_SRC};


typedef struct avrs_content_pvt {
    struct content_gst in;
    struct content_gst out;
} avrs_content_pvt_t;

#define PVT(a)  ((avrs_content_pvt_t*)  (a)->pvt )

static GMainLoop *s_gst_loop = NULL;

static gboolean s_pipeline_bus_call (GstBus *a_bus, GstMessage *a_msg, gpointer a_data);

/**
 * @brief avrs_content_init
 * @return
 */
int avrs_content_init()
{
    int argc = 1;
    GError * l_gerr = NULL;
    // GStreamer init
    if( gst_init_check (NULL, NULL, & l_gerr) == FALSE ){
        if (l_gerr){
            log_it(L_CRITICAL, "GStreamer initialization error: \"%s\"", l_gerr->message);
            g_error_free (l_gerr);
        }
        return -1;
    }

    s_gst_loop = g_main_loop_new (NULL, FALSE);
    return 0;
}

/**
 * @brief avrs_content_deinit
 */
void avrs_content_deinit()
{

}
/**
 * @brief avrs_content_new
 * @param a_flags
 * @param a_flows
 * @return
 */
avrs_content_t * avrs_content_new()
{
    avrs_content_t * l_ret = DAP_NEW_Z_SIZE(avrs_content_t, sizeof(avrs_content_t) +sizeof(avrs_content_pvt_t));
    pthread_rwlock_init(&l_ret->rwlock, NULL);
    PVT(l_ret)->in.content = l_ret;
    PVT(l_ret)->out.content = l_ret;
    return l_ret;
}

/**
 * @brief avrs_content_delete
 * @param a_content
 */
void avrs_content_delete(avrs_content_t * a_content)
{
    assert(a_content);
    if(a_content->cluster)
        avrs_cluster_content_remove(a_content);

    if(a_content->flows)
        DAP_DELETE(a_content->flows);
    if(a_content->flow_codecs)
        DAP_DELETE(a_content->flow_codecs);


    pthread_rwlock_destroy(&a_content->rwlock);
    DAP_DELETE(a_content);
}

void avrs_content_set_flows(avrs_content_t * a_content, const char * a_flows)
{
    assert(a_flows);
    size_t l_flows_count = strlen(a_flows);
    assert(l_flows_count);
    if(a_content->flows_count){
        // Realloc codecs array
        a_content->flow_codecs = DAP_REALLOC(a_content->flow_codecs , sizeof(*a_content->flow_codecs)* l_flows_count);
        if(a_content->flows_count < l_flows_count){
            memset ( a_content->flow_codecs +a_content->flows_count,0, (l_flows_count - a_content->flows_count)
                     * sizeof(*a_content->flow_codecs) );
        }
        // Realloc for input (if present)
        if(PVT(a_content)->in.pipe ){
            PVT(a_content)->in.app_sink = DAP_REALLOC(PVT(a_content)->in.app_sink, sizeof(*PVT(a_content)->in.app_sink)
                                                      * l_flows_count);
            if(a_content->flows_count < l_flows_count)
                memset ( PVT(a_content)->in.app_sink +a_content->flows_count,0, (l_flows_count - a_content->flows_count)
                         * sizeof(*PVT(a_content)->in.app_sink) );

        }
        // Realloc for output (if present)
        if(PVT(a_content)->out.pipe ){
            PVT(a_content)->out.app_sink = DAP_REALLOC(PVT(a_content)->out.app_sink, sizeof(*PVT(a_content)->out.app_sink)
                                                      * l_flows_count);
            if(a_content->flows_count < l_flows_count)
                memset ( PVT(a_content)->out.app_sink +a_content->flows_count,0, (l_flows_count - a_content->flows_count)
                         * sizeof(*PVT(a_content)->out.app_sink) );

        }
    }else{
        a_content->flow_codecs = DAP_NEW_Z_SIZE(char*, sizeof(char*)* l_flows_count);
    }
    a_content->flows_count = l_flows_count;

}

/**
 * @brief s_pipeline_bus_call
 * @param bus
 * @param msg
 * @param data
 * @return
 */
static gboolean s_pipeline_bus_call (GstBus *a_bus, GstMessage *a_msg, gpointer a_data)
{
    struct content_gst * l_content_gst = (struct content_gst *) a_data;
    switch (GST_MESSAGE_TYPE (a_msg)) {
        case GST_MESSAGE_ERROR: {
            GError *l_err = NULL;
            gchar *l_debug = NULL;

            gst_message_parse_error (a_msg, &l_err, &l_debug);
            g_assert(l_err);
            log_it(L_ERROR, "GStreamer pipeline rrror: %s\n", l_err->message);
            g_error_free (l_err);
            if(l_debug)
                g_free (l_debug);

            gst_element_set_state ( l_content_gst->pipe_element , GST_STATE_READY);
          break;
        } break;
        case GST_MESSAGE_CLOCK_LOST:
            /* Get a new clock */
            gst_element_set_state ( l_content_gst->pipe_element, GST_STATE_PAUSED);
            gst_element_set_state ( l_content_gst->pipe_element, GST_STATE_PLAYING);
        break;
        default: break;
    }
    return TRUE;
}
/**
 * @brief s_connect_with_gstreamer
 * @param a_content
 * @param a_content_gst
 * @param a_gst_str
 * @return
 */
static int s_connect_with_gstreamer(avrs_content_t * a_content, enum content_gst_app a_content_gst_type, struct content_gst * a_content_gst,  const char * a_gst_str )
{
    GError * l_error = NULL;
    int l_errcode = 0;

    // Check if its already initialized
    if(a_content_gst->pipe){
        log_it(L_ERROR, "GST pipe is aready initialized ");
        l_errcode = -1;
        goto lb_err;
    }
    a_content_gst->pipe_element =  gst_parse_launch(a_gst_str, &l_error);
    if(!a_content_gst->pipe){
        assert(l_error);
        log_it(L_ERROR, "Parse error: \"%s\" (code %d)", l_error->message, l_error->code);
        l_errcode = -2;
        goto lb_err;
    }
    a_content_gst->pipe = GST_PIPELINE (a_content_gst->pipe_element);

    a_content_gst->bus = gst_pipeline_get_bus ( a_content_gst->pipe );
    if(!a_content_gst->bus){
        log_it(L_ERROR, "Can't get bus from pipeline");
        l_errcode = -2;
        goto lb_err;
    }

    gst_bus_add_signal_watch (a_content_gst->bus);
    g_signal_connect (a_content_gst->bus, "message", G_CALLBACK (s_pipeline_bus_call), a_content_gst);


    switch(a_content_gst_type){
        case CONTENT_GST_APP_SINK:
            a_content_gst->app_sink = DAP_NEW_Z_SIZE( typeof(*a_content_gst->app_sink), sizeof(*a_content_gst->app_sink)
                                           *a_content->flows_count);
        break;
        case CONTENT_GST_APP_SRC:
                a_content_gst->app_src = DAP_NEW_Z_SIZE( typeof(*a_content_gst->app_src), sizeof(*a_content_gst->app_src)
                                               *a_content->flows_count);
        break;
        default: // Unexpectable
            assert(0);
            l_errcode = -10;
            goto lb_err;
    }

    // Parse sink/src
    for (size_t i = 0; i < a_content->flows_count; i++){
        char l_flow_str[16];

        //Try to compose flow element name
        if( snprintf(l_flow_str,sizeof(l_flow_str),"flow_%c", a_content->flows[i] ) <= 0) {
            log_it(L_ERROR, "Wrong flow character 0x%02X", a_content->flows[i] );
            l_errcode = -2;
            goto lb_err;
        }

        // Try to get element with specified name
        GstElement * l_app = gst_bin_get_by_name( GST_BIN(a_content_gst->pipe_element), l_flow_str);
        if( ! l_app ){
            log_it(L_ERROR, "No \"%s\" bin element in pipeline", l_flow_str);
            l_errcode = -3;
            goto lb_err;
        }

        switch(a_content_gst_type){
            case CONTENT_GST_APP_SINK: // Try to cast element as app_sink
                if( !(a_content_gst->app_sink[i] = GST_APP_SINK( l_app ) ) ){
                    log_it(L_ERROR, "%s is not \"app_sink\" element",l_flow_str);
                    l_errcode = -4;
                    goto lb_err;
                }
            break;
            case CONTENT_GST_APP_SRC: // Try to cast element as app_src
                if( !(a_content_gst->app_src[i] = GST_APP_SRC( l_app ) ) ){
                    log_it(L_ERROR, "%s is not \"app_src\" element",l_flow_str);
                    l_errcode = -4;
                    goto lb_err;
                }
            break;
        }
    }

    return 0;
lb_err:
    // Clear memory

    if(a_content_gst->pipe){
        gst_object_unref(a_content_gst->pipe);
        a_content_gst->pipe = NULL;
        a_content_gst->pipe_element = NULL;
    }
    if(a_content_gst->bus){
        gst_object_unref(a_content_gst->bus);
        a_content_gst->bus = NULL;
    }

    switch(a_content_gst_type){
        case CONTENT_GST_APP_SINK:
            if (a_content_gst->app_sink){
                for(size_t i=0; i < a_content->flows_count; i++)
                    if(a_content_gst->app_sink[i])
                        gst_object_unref( a_content_gst->app_sink[i] );
                DAP_DELETE(a_content_gst->app_sink);
            }
        break;
        case CONTENT_GST_APP_SRC:
            if (a_content_gst->app_src){
                for(size_t i=0; i < a_content->flows_count; i++)
                    if(a_content_gst->app_src[i])
                        gst_object_unref( a_content_gst->app_src[i] );
                DAP_DELETE(a_content_gst->app_src);
            }
        break;
        default: assert(0);
    }

    return l_errcode;
}

/**
 * @brief Connect content input and output data flows with GStreamer pipelines
 * @details GStreamer pipelines should be started from "app_src" item for out and ended with "app_sink" for input
 * @details For different flows app_src and app_sink items should be named with the same name as flows have with prefix
 * @details flow, like "flow_a", "flow_b", "flow_v", "flow_z" and etc
 * @param a_content
 * @param GStreamer pipeline for output data flows
 * @param GStreamer pipeline for input data flows
 * @return 0 if success
 */
int avrs_content_pipeline_connect(avrs_content_t * a_content, const char * a_gst_out, const char * a_gst_in)
{
    if(a_gst_out){
        int l_ret = s_connect_with_gstreamer(a_content, CONTENT_GST_APP_SRC, &PVT(a_content)->in, a_gst_out );
        if(l_ret)
            return l_ret;
    }
    if(a_gst_in){
        int l_ret = s_connect_with_gstreamer(a_content, CONTENT_GST_APP_SINK, &PVT(a_content)->out, a_gst_in );
        if(l_ret)
            return l_ret;
    }
    return 0;
}

/**
 * @brief avrs_content_flow_in_set_caps
 * @param a_content
 * @param a_flow_id
 * @param a_flow_caps
 * @return
 */
int avrs_content_flow_in_set_caps(avrs_content_t * a_content, uint8_t a_flow_id, const char * a_flow_caps )
{
    if( a_flow_id >= a_content->flows_count){
        log_it(L_WARNING, "Flow ID %u is too big (total count is %zd)", a_flow_id, a_content->flows_count);
        return -1;
    }
    GstAppSrc * l_app_src = PVT(a_content)->in.app_src[a_flow_id];
    assert( l_app_src);
    GstCaps * l_caps = gst_caps_from_string( a_flow_caps);
    if( !l_caps){
        log_it(L_WARNING, "Can't parse caps string \"%s\"", a_flow_caps);
        return -2;
    }
    gst_app_src_set_caps(l_app_src, l_caps);
    gst_object_unref(l_caps);
    return 0;
}

/**
 * @brief avrs_content_flow_out_get_caps
 * @param a_content
 * @param a_flow_id
 * @return Caps string
 */
char* avrs_content_flow_out_get_caps(avrs_content_t * a_content, uint8_t a_flow_id )
{
    if( a_flow_id >= a_content->flows_count){
        log_it(L_WARNING, "Flow ID %u is too big (total count is %zd)", a_flow_id, a_content->flows_count);
        return NULL;
    }
    GstAppSink * l_app_sink = PVT(a_content)->out.app_sink[a_flow_id];
    assert( l_app_sink);

    GstCaps * l_caps =gst_app_sink_get_caps(l_app_sink);
    if( !l_caps){
        log_it(L_WARNING, "Can't get caps from sink");
        return NULL;
    }
    char * l_ret = gst_caps_to_string(l_caps);
    gst_object_unref(l_caps);
    return l_ret;
}



/**
 * @brief avrs_content_data_push
 * @param a_content
 * @param a_flow_id
 * @param a_data
 * @param a_data_size
 * @return
 */
int avrs_content_data_push(avrs_content_t * a_content, uint8_t a_flow_id, const void * a_data, size_t a_data_size)
{
    if( a_flow_id >= a_content->flows_count){
        log_it(L_WARNING, "Flow ID %u is too big (total count is %zd)", a_flow_id, a_content->flows_count);
        return -666;
    }
    GstAppSrc * l_app_src = PVT(a_content)->in.app_src[a_flow_id];
    assert( l_app_src);

    GstBuffer * l_buffer = gst_buffer_new_memdup(a_data,a_data_size);
    GstFlowReturn l_ret = gst_app_src_push_buffer(l_app_src, l_buffer);
    if( l_ret == GST_FLOW_OK)
        return 0;
    else
        return l_ret;
}
