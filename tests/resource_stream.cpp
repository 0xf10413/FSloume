#include "rc_manager.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Seek in a resource", "[resource]") {
  const char *resource[] = {"abc", nullptr};
  ResourceStream stream(resource, 3);
  char byte = 0;

  // The last byte
  CHECK(stream.seek(2) == 2);
  CHECK(stream.read(&byte, 1) == 1);
  CHECK(byte == 'c');

  // The end: nothing left to read
  CHECK(stream.seek(3) == 3);
  CHECK(stream.tell() == 3);
  CHECK(stream.read(&byte, 1) == 0);

  // After the end: stops at the end
  CHECK(stream.seek(4) == 3);

  // The stream can still go back
  CHECK(stream.seek(0) == 0);
  CHECK(stream.read(&byte, 1) == 1);
  CHECK(byte == 'a');
}
