/*
 * Authors:
 * Dmitriy A. Gerasimov <gerasimov.dmitriy@demlabs.net>
 * DeM Labs Inc.   https://demlabs.net
 * Copyright  (c) 2022
 * All rights reserved.

 This file is part of Cellframe SDK

 DAP AVReStream Pluginis free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 DAP AVReStream Plugin is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with any Cellframe SDK based project.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <stdio.h>
#include "dap_common.h"
#include "dap_config.h"

#define LOG_TAG "avrestream"

int plugin_init(dap_config_t * a_plugin_config, char ** a_error_str)
{
    log_it(L_NOTICE, "AVReStream Plugin version %s loaded", DAP_VERSION );
    printf("Debug mode = %s\n", dap_config_get_item_str_default(g_config,"general","debug_mode","UNDEFINED"));
    return 0;
}

void plugin_deinit()
{
    log_it(L_NOTICE, "AVReStream Plugin unloaded");
}
