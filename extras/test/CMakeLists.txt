cmake_minimum_required(VERSION 3.14)
project(testArduinoUniqueHWId)

include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.4.0
)

# Arduino_CloudUtils provides the HEX and SHA256 helpers used by the library
FetchContent_Declare(
  Arduino_CloudUtils
  GIT_REPOSITORY https://github.com/arduino-libraries/Arduino_CloudUtils.git
  GIT_TAG        1.2.0
)

FetchContent_MakeAvailable(Catch2 Arduino_CloudUtils)

##########################################################################

set(CMAKE_CXX_STANDARD 11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CLOUDUTILS_SRC ${arduino_cloudutils_SOURCE_DIR}/src)

set(TEST_SRCS
  src/test_uniqueHWId.cpp
)

set(TEST_DUT_SRCS
  ../../src/microId.cpp
  ../../src/networkId.cpp
  ../../src/secureId.cpp
  ../../src/uniqueHWId.cpp
)

set(TEST_DEPS_SRCS
  ${CLOUDUTILS_SRC}/hex/hex.cpp
  ${CLOUDUTILS_SRC}/sha256/sha2.c
)

set(TEST_STUB_SRCS
  src/mock/mock.cpp
)

##########################################################################

add_compile_definitions(HOST)

set(CMAKE_C_FLAGS   "${CMAKE_C_FLAGS} --coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")

set_source_files_properties(${TEST_SRCS} ${TEST_DUT_SRCS} ${TEST_STUB_SRCS}
  PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra;-Werror"
)

# The library selects its implementation with the board macro, so every
# supported hardware path is built as a separate test executable.
function(add_board_test name board_define)
  set(target test${name})
  add_executable(${target} ${TEST_SRCS} ${TEST_DUT_SRCS} ${TEST_DEPS_SRCS} ${TEST_STUB_SRCS})
  target_compile_definitions(${target} PRIVATE ${board_define})
  target_include_directories(${target} PRIVATE
    ../../src
    src/mock
    ${CLOUDUTILS_SRC}
  )
  target_link_libraries(${target} Catch2WithMain)
endfunction()

add_board_test(PortentaH7 ARDUINO_PORTENTA_H7_M7)
add_board_test(PortentaC33 ARDUINO_PORTENTA_C33)
add_board_test(NanoRP2040Connect ARDUINO_NANO_RP2040_CONNECT)
