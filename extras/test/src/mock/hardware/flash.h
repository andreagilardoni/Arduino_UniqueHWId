/*
    This file is part of the Arduino_UniqueHWId library.

    Copyright (c) 2026 Arduino SA

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

/* Host replacement of the pico-sdk hardware/flash.h (included as C) */

#pragma once

#include <stdint.h>

#define FLASH_UNIQUE_ID_SIZE_BYTES 8

void flash_get_unique_id(uint8_t *id_out);
