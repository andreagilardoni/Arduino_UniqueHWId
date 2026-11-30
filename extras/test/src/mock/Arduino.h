/*
    This file is part of the Arduino_UniqueHWId library.

    Copyright (c) 2026 Arduino SA

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

/*
 * Minimal host replacement of the Arduino core: only what the library and
 * its Arduino_CloudUtils dependencies use.
 */

#pragma once

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <string>

class String : public std::string {
public:
    String() {}
    String(const char *s) : std::string(s) {}
    String(const std::string &s) : std::string(s) {}

    String substring(unsigned int from, unsigned int to) const {
        if (from >= size()) {
            return String();
        }
        return String(substr(from, to - from));
    }

    void toUpperCase() {
        for (char &c : *this) {
            c = (char)toupper((unsigned char)c);
        }
    }
};

#if defined(ARDUINO_PORTENTA_H7_M7) || \
    defined(ARDUINO_NICLA_VISION)   || \
    defined(ARDUINO_OPTA)           || \
    defined(ARDUINO_GIGA)
/* STM32 HAL */
uint32_t HAL_GetUIDw0(void);
uint32_t HAL_GetUIDw1(void);
uint32_t HAL_GetUIDw2(void);
#endif

#if defined(ARDUINO_PORTENTA_C33) || \
    defined(ARDUINO_UNOR4_WIFI)
/* Renesas FSP */
typedef struct {
    uint32_t unique_id_words[4];
} bsp_unique_id_t;

const bsp_unique_id_t *R_BSP_UniqueIdGet(void);
#endif
