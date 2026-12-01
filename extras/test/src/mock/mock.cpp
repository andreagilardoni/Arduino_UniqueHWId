/*
    This file is part of the Arduino_UniqueHWId library.

    Copyright (c) 2026 Arduino SA

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <Arduino_SecureElement.h>
#include "mock.h"

namespace mock {

    uint32_t uid_words[4];
    uint8_t  flash_id[8];
    uint8_t  mac[6];
    int      wifi_begin_result;
    int      se_begin_result;
    std::string se_serial;

    void reset() {
        const uint32_t words[4] = { 0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00 };
        const uint8_t  id[8]    = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
        const uint8_t  m[6]     = { 0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x01 };

        memcpy(uid_words, words, sizeof(uid_words));
        memcpy(flash_id, id, sizeof(flash_id));
        memcpy(mac, m, sizeof(mac));
        wifi_begin_result = WL_CONNECT_FAILED;
        se_begin_result = 1;
        se_serial = "0123456789ABCDEF0123456789ABCDEF01234567";
    }

} // namespace mock

/* STM32 HAL */
uint32_t HAL_GetUIDw0(void) { return mock::uid_words[0]; }
uint32_t HAL_GetUIDw1(void) { return mock::uid_words[1]; }
uint32_t HAL_GetUIDw2(void) { return mock::uid_words[2]; }

/* Renesas FSP */
#if defined(ARDUINO_PORTENTA_C33) || defined(ARDUINO_UNOR4_WIFI)
const bsp_unique_id_t *R_BSP_UniqueIdGet(void) {
    static bsp_unique_id_t id;
    memcpy(id.unique_id_words, mock::uid_words, sizeof(id.unique_id_words));
    return &id;
}
#endif

/* pico-sdk */
extern "C" void flash_get_unique_id(uint8_t *id_out) {
    memcpy(id_out, mock::flash_id, sizeof(mock::flash_id));
}

/* WiFi */
WiFiClass WiFi;

void WiFiClass::setTimeout(unsigned long timeout) {
    (void)timeout;
}

int WiFiClass::begin(const char *ssid, const char *passphrase) {
    (void)ssid;
    (void)passphrase;
    return mock::wifi_begin_result;
}

int WiFiClass::begin(const char *ssid, const char *passphrase, uint8_t security) {
    (void)security;
    return begin(ssid, passphrase);
}

uint8_t *WiFiClass::macAddress(uint8_t *mac) {
    memcpy(mac, mock::mac, sizeof(mock::mac));
    return mac;
}

/* Secure element */
SecureElementClass SecureElement;

int SecureElementClass::begin() {
    return mock::se_begin_result;
}

String SecureElementClass::serialNumber() {
    return String(mock::se_serial);
}
