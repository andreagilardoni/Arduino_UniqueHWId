/*
    This file is part of the Arduino_UniqueHWId library.

    Copyright (c) 2026 Arduino SA

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

/* Values returned by the mocked hardware, set by the tests */

#pragma once

#include <stdint.h>
#include <string>

namespace mock {

    extern uint32_t uid_words[4];      /* STM32 / Renesas MCU unique id */
    extern uint8_t  flash_id[8];       /* RP2040 QSPI flash unique id */
    extern uint8_t  mac[6];            /* WiFi MAC address */
    extern int      wifi_begin_result; /* WiFi.begin() return value */
    extern int      se_begin_result;   /* SecureElement.begin() return value */
    extern std::string se_serial;      /* SecureElement.serialNumber() */

    /* Restore the default values */
    void reset();

} // namespace mock
