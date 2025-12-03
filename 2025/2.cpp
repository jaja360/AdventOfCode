#include <charconv>
#include <iostream>
#include <print>
#include <ranges>
#include <sstream>
#include <string_view>

#include "utils.h"

using namespace std;
constexpr int MaxNumberOfBlock = 20;  // 2 for part 1, 20 for part 2

bool areAllBlocksSame(uint64_t n, uint64_t digitsPerBlock, uint64_t nBlocks) {
  uint64_t block = n % POW10[digitsPerBlock];
  for (uint64_t i = 1; i < nBlocks; ++i) {
    n /= POW10[digitsPerBlock];
    if (n % POW10[digitsPerBlock] != block) return false;
  }
  return true;
}

bool isInvalid(uint64_t n) {
  const uint64_t nDigits = fast_digit_count(n);
  for (int k = 2; k <= MaxNumberOfBlock; ++k) {
    if (nDigits % k != 0) continue;
    const uint64_t digitsPerBlock = nDigits / k;

    if (areAllBlocksSame(n, digitsPerBlock, k)) return true;
  }
  return false;
}

uint64_t treatRange(uint64_t begin, uint64_t end) {
  std::print("treating range from {} to {}\n", begin, end);
  uint64_t count = 0;
  for (uint64_t i = begin; i <= end; ++i) count += i * isInvalid(i);
  return count;
}

int main() {
  string line;
  getline(cin, line);
  std::stringstream ss(line);
  std::string token;

  uint64_t count = 0;
  while (std::getline(ss, token, ',')) {
    uint64_t a, b;
    char dash;
    std::stringstream t(token);
    t >> a >> dash >> b;
    count += treatRange(a, b);
  }

  std::print("Total count: {}\n", count);
}
