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

#include "avrs_content.h"
#include "dap_strfuncs.h"
#include "uthash.h"

#define LOG_TAG "avrs_content"

/**
 * @brief avrs_content_new
 * @param a_flags
 * @param a_flows
 * @return
 */
avrs_content_t * avrs_content_new(uint32_t a_flags, const char a_flows[])
{
    avrs_content_t * l_ret = DAP_NEW_Z(avrs_content_t);

    l_ret->flows_number = strlen(a_flows);
    l_ret->flows = dap_strdup(a_flows);
    l_ret->flow_codecs = DAP_NEW_Z_SIZE(char*, sizeof(char*) * l_ret->flows_number);
    l_ret->flow_reencodes = DAP_NEW_Z_SIZE(char*, sizeof(char*) * l_ret->flows_number);
    return l_ret;
}

/**
 * @brief avrs_content_delete
 * @param a_content
 */
void avrs_content_delete(avrs_content_t * a_content)
{
    assert(a_content);
    if(a_content->flows)
        DAP_DELETE(a_content->flows);
    if(a_content->flow_codecs)
        DAP_DELETE(a_content->flow_codecs);
    if(a_content->flow_reencodes)
        DAP_DELETE(a_content->flow_reencodes );

    avrs_cluster_content_remove(a_content);
    DAP_DELETE(a_content);
}
