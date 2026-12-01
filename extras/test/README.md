# Unit tests

The tests build the library on the host with mocked hardware (`src/mock`) and
check the ids produced for each supported hardware path. The library picks its
implementation with the board macro, so each board is a separate executable
(see `add_board_test()` in `CMakeLists.txt`).

The expected ids and hashes are fixed on purpose: a change there changes the
id of every board of that kind.

## Build and run

```
cmake -S extras/test -B extras/test/build
make -C extras/test/build
extras/test/build/bin/testPortentaH7
extras/test/build/bin/testPortentaC33
extras/test/build/bin/testNanoRP2040Connect
```

## Adding tests

Tests use [Catch2](https://github.com/catchorg/Catch2/tree/devel/docs).
Add new test sources to `TEST_SRCS` and library sources to `TEST_DUT_SRCS` in
`extras/test/CMakeLists.txt`. To cover another board, add its mocks to
`src/mock`, its expected values to `src/test_uniqueHWId.cpp` and an
`add_board_test()` line.
