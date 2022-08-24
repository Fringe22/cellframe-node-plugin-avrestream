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
#include "avrs.h"

typedef struct avrs_content
{
    avrs_content_type_t type;
    union{ // Type specifics
        union {
            struct // Local file
            {
            } file;
            struct { // Local Flow
#ifdef DAP_OS_DARWIN
                int index; // Video device index
                char * name; // Video device name
#endif
            } flow;
        } local;
        union {
            struct { // Remote file

            } file;
            struct { // Remote flow

            } flow;

        } remote;
    };
    const char * codec; // Source codec name. NULL means need autodetect
    const char * reencode; // Reencode stream. NULL means nothing to do with
} avrs_content_t;

