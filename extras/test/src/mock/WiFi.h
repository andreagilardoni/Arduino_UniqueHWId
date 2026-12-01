/*
    This file is part of the Arduino_UniqueHWId library.

    Copyright (c) 2026 Arduino SA

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#pragma once

#include <Arduino.h>

#define WL_MAC_ADDR_LENGTH 6
#define ENC_TYPE_TKIP      2

enum {
    WL_IDLE_STATUS     = 0,
    WL_CONNECT_FAILED  = 4,
    WL_NO_SHIELD       = 255,
};

class WiFiClass {
public:
    void setTimeout(unsigned long timeout);
    int begin(const char *ssid, const char *passphrase);
    int begin(const char *ssid, const char *passphrase, uint8_t security);
    uint8_t *macAddress(uint8_t *mac);
};

extern WiFiClass WiFi;
