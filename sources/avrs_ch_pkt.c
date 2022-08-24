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

#include <dap_tsd.h>
#include "avrs_ch_pkt.h"
#include "dap_common.h"
#include "dap_stream_ch_pkt.h"

#define LOG_TAG "avrs_ch_pkt"

/**
 * @brief avrs_ch_pkt_send_error
 * @param a_ch
 * @param a_code
 * @param a_text
 * @return
 */
int avrs_ch_pkt_send_error(dap_stream_ch_t * a_ch, int a_code, const char * a_text)
{
    size_t l_text_size = strlen(a_text)+1;
    avrs_ch_pkt_error_t * l_err = DAP_NEW_Z_SIZE(avrs_ch_pkt_error_t, sizeof(avrs_ch_pkt_error_t)+l_text_size);
    l_err->code = a_code;
    memcpy(l_err->text, a_text, l_text_size);
    if (dap_stream_ch_pkt_write_unsafe(a_ch,'e',l_err,sizeof(avrs_ch_pkt_error_t)+l_text_size) == sizeof(avrs_ch_pkt_error_t)+l_text_size)
        return 0;
    else
        return -1;
}
