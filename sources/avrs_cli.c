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

#include <dap_cli_server.h>

#include "avrs_session.h"
#include "avrs_cluster.h"
#include "avrs_content.h"
#include "avrs_balancer.h"

#include "avrs_cli.h"

#define LOG_TAG "avrs_cli"
static int s_command_handler(int a_argc, char **a_argv, char **a_str_reply);

/**
 * @brief avrs_cli_init
 * @return
 */
int avrs_cli_init()
{
    dap_cli_server_cmd_add("avrestream", s_command_handler, "AVReStream service",
               "AVReStream service :\n"
               );
    return 0;
}

/**
 * @brief avrs_cli_deinit
 */
void avrs_cli_deinit()
{

}

/**
 * @brief s_command_handler
 * @param a_argc
 * @param a_argv
 * @param a_str_reply
 * @return
 */
static int s_command_handler(int a_argc, char **a_argv, char **a_str_reply)
{
    return 0;
}
