/*
    This file is part of the Arduino_UniqueHWId library.

    Copyright (c) 2026 Arduino SA

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

/*
 * The board id is used to identify devices: the expected bytes and hashes
 * below are fixed on purpose. If one of these tests fails, the id of every
 * board of that kind changes. Expected values were computed independently
 * from the mock values in mock.cpp.
 */

#include <catch2/catch_test_macros.hpp>

#include <vector>

#include <Arduino_UniqueHWId.h>
#include "mock.h"

#if defined(ARDUINO_PORTENTA_H7_M7)
/* bswap32 of the three STM32 UID words */
static const std::vector<uint8_t> expected_micro_id = {
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC,
};
/* ECCX08 serial: first 9 bytes */
static const std::vector<uint8_t> expected_secure_id = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0x01,
};
static const char expected_hash[] =
    "067577f9b446ffa047a5621851f56925a95aa3d5560e3143bce887b3cc73efcc";
#define NETWORK_BEGIN_CHECKS_SHIELD 1

#elif defined(ARDUINO_PORTENTA_C33)
/* bswap32 of the four Renesas unique id words */
static const std::vector<uint8_t> expected_micro_id = {
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
    0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00,
};
/* SE050 serial: first 18 bytes */
static const std::vector<uint8_t> expected_secure_id = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0x01,
    0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0x01, 0x23,
};
static const char expected_hash[] =
    "af712c3726bf54f5f1184e9d9e092f55975a3869e50dbe0aeeec9e65724257a1";
#define NETWORK_BEGIN_CHECKS_SHIELD 0

#elif defined(ARDUINO_NANO_RP2040_CONNECT)
/* bswap32 of the two 32-bit words of the QSPI flash unique id */
static const std::vector<uint8_t> expected_micro_id = {
    0x04, 0x03, 0x02, 0x01, 0x08, 0x07, 0x06, 0x05,
};
/* ECCX08 serial: first 9 bytes */
static const std::vector<uint8_t> expected_secure_id = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0x01,
};
static const char expected_hash[] =
    "5f1c5e46df343c3171d4882528f41d31a18eda6805e12567bf76b15df72b9b4a";
#define NETWORK_BEGIN_CHECKS_SHIELD 1

#else
#error "No board selected for the test"
#endif

static const std::vector<uint8_t> expected_network_id = {
    0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x01,
};

/* The library writes the MCU id as native 32-bit words */
static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__, "expected values assume a little-endian host");

TEST_CASE("Id sizes", "[sizes]") {
    REQUIRE(UC_UID_SIZE == expected_micro_id.size());
    REQUIRE(NETWORK_ID_SIZE == expected_network_id.size());
    REQUIRE(CRYPTO_SN_SIZE == expected_secure_id.size());
    REQUIRE(UniqueHWId::BOARD_PROVISIONING_ID_SIZE ==
            UC_UID_SIZE + NETWORK_ID_SIZE + CRYPTO_SN_SIZE);
}

TEST_CASE("Microcontroller id", "[microId]") {
    mock::reset();

    WHEN("the buffer is large enough") {
        std::vector<uint8_t> id(UC_UID_SIZE);
        REQUIRE(microId::get(id.data(), id.size()));
        REQUIRE(id == expected_micro_id);
    }

    WHEN("the buffer is too small") {
        std::vector<uint8_t> id(UC_UID_SIZE - 1);
        REQUIRE_FALSE(microId::get(id.data(), id.size()));
    }
}

TEST_CASE("Network id", "[networkId]") {
    mock::reset();
    networkId nId;

    WHEN("the WiFi module answers") {
        REQUIRE(nId.begin());
    }

#if NETWORK_BEGIN_CHECKS_SHIELD
    WHEN("the WiFi module is missing") {
        mock::wifi_begin_result = WL_NO_SHIELD;
        REQUIRE_FALSE(nId.begin());
    }
#endif

    WHEN("the buffer is large enough") {
        std::vector<uint8_t> id(NETWORK_ID_SIZE);
        REQUIRE(nId.get(id.data(), id.size()));
        REQUIRE(id == expected_network_id);
    }

    WHEN("the buffer is too small") {
        std::vector<uint8_t> id(NETWORK_ID_SIZE - 1);
        REQUIRE_FALSE(nId.get(id.data(), id.size()));
    }
}

TEST_CASE("Secure element id", "[secureId]") {
    mock::reset();
    secureId sId;

    WHEN("the secure element answers") {
        REQUIRE(sId.begin());
    }

    WHEN("the secure element is missing") {
        mock::se_begin_result = 0;
        REQUIRE_FALSE(sId.begin());
    }

    WHEN("the buffer is large enough") {
        std::vector<uint8_t> id(CRYPTO_SN_SIZE);
        REQUIRE(sId.get(id.data(), id.size()));
        REQUIRE(id == expected_secure_id);
    }

    WHEN("the buffer is too small") {
        std::vector<uint8_t> id(CRYPTO_SN_SIZE - 1);
        REQUIRE_FALSE(sId.get(id.data(), id.size()));
    }
}

TEST_CASE("Unique hardware id", "[uniqueHWId]") {
    mock::reset();
    UniqueHWId uId;
    std::vector<uint8_t> id(UniqueHWId::BOARD_PROVISIONING_ID_SIZE);

    WHEN("begin() was not called") {
        REQUIRE_FALSE(uId.get(id.data(), id.size()));
    }

    WHEN("the secure element is missing") {
        mock::se_begin_result = 0;
        REQUIRE_FALSE(uId.begin());
        REQUIRE_FALSE(uId.get(id.data(), id.size()));
        REQUIRE(uId.get() == "");
    }

    WHEN("all the ids are available") {
        REQUIRE(uId.begin());

        THEN("the raw id is the concatenation of the MCU, network and secure element ids") {
            std::vector<uint8_t> expected;
            expected.insert(expected.end(), expected_micro_id.begin(), expected_micro_id.end());
            expected.insert(expected.end(), expected_network_id.begin(), expected_network_id.end());
            expected.insert(expected.end(), expected_secure_id.begin(), expected_secure_id.end());

            REQUIRE(uId.get(id.data(), id.size()));
            REQUIRE(id == expected);
        }

        THEN("the buffer must hold the full raw id") {
            std::vector<uint8_t> small(UniqueHWId::BOARD_PROVISIONING_ID_SIZE - 1);
            REQUIRE_FALSE(uId.get(small.data(), small.size()));
        }

        THEN("the string id is the SHA256 of the raw id") {
            REQUIRE(uId.get() == expected_hash);
        }
    }
}
