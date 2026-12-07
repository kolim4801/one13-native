// JA2 Native Port: SHA-256 (FIPS 180-4) for the language manifest check (BACKLOG H-10, D-040). Own code.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace ja2n {
struct Sha256 {
  Sha256();
  void update(const void *data, size_t n);
  std::string hex(); // finalises; call once
 private:
  void block(const uint8_t *p);
  uint32_t h[8]; uint8_t buf[64]; size_t used = 0; uint64_t bits = 0;
};
// Hex digest of a whole file, "" if it cannot be read.
std::string sha256_file(const std::string &path);
}
