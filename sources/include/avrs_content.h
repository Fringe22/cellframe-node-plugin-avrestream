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
#include <MacTypes.h>
#include <dap_hash.h>
#include <dap_cbuf.h>
#include "avrs.h"
#include "avrs_cluster.h"
#include "avrs_session.h"

typedef enum avrs_content_state
{
    CONTENT_STATE_IDLE   =    0x00,
    CONTENT_STATE_PLAYING =   0x01,
    CONTENT_STATE_PAUSED  =   0x02
} avrs_content_state_t;
typedef uint8_t avrs_content_state_packed_t;

typedef struct avrs_content
{
    dap_hash_fast_t hash;
    union{ // Type specifics
        union {
            struct // Local file
            {
                char * path;
            } file;
            struct { // Local Flow
#ifdef DAP_OS_DARWIN
                int index; // Video device index
                char * name; // Video device name
#endif
            } flow;
        } local; // Local content
        struct {
            dap_cbuf_t * cbuf; // Circular buffer with streaming data
            union{
                struct { // Remote file

                } file;
                union { // Remote flow
                    struct {
                        avrs_cluster_member_t * member; // Stream comes from cluster member
                        avrs_cluster_t * cluster;
                        avrs_session_t * session;
                    } native;
                    struct {
                        char * URL;
                    } alien;
                } flow;
            };
        } remote;
    } source;
    bool is_live; // Is it live streaming
    bool is_local; // Has it local source
    bool is_native; // Is it native protocol streaming or not

    char * codec; // Source codec name. NULL means need autodetect
    char * reencode; // Reencode stream. NULL means nothing to do with
} avrs_content_t;

/**
 * @brief avr_content_state_str
 * @param a_state
 * @return
 */
static inline const char* avr_content_state_str(avrs_content_state_t a_state)
{
    switch(a_state){
        case CONTENT_STATE_IDLE: return "IDLE";
        case CONTENT_STATE_PLAYING: return "PLAYING";
        case CONTENT_STATE_PAUSED: return "PAUSED";
        default: return "UNDEFINED";
    }
}

