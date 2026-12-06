#ifndef UTILS_H
#define UTILS_H

#include <cstdint>
#include <array>
#include <charconv>
#include <string_view>

inline uint64_t to_int(std::string_view s) {
  uint64_t value = 0;
  std::from_chars(s.data(), s.data() + s.size(), value);
  return value;
}

inline uint64_t to_octal(uint64_t num) {
  uint64_t result = 0;
  uint64_t factor = 1;
  while (num > 0) {
    result += (num % 8) * factor;
    num /= 8;
    factor *= 10;
  }
  return result;
}

inline uint64_t replace_digits(uint64_t num, uint64_t a, uint64_t b) {
  uint64_t result = 0;
  uint64_t factor = 1;
  do {
    uint64_t digit = num % 10;
    if (digit == a) digit = b;
    result += digit * factor;
    num /= 10;
    factor *= 10;
  } while (num > 0);
  return result;
}

template <uint16_t K>
constexpr uint64_t pow10() {
  static_assert(K < 20, "pow10<K> supports K in [0, 19]");
  if constexpr (K == 0) return 1ULL;
  else return pow10<K - 1>() * 10ULL;
}

template <std::size_t... I>
constexpr auto make_pow10_table(std::index_sequence<I...>) {
  return std::array<uint64_t, sizeof...(I)>{ pow10<I>()... };
}
inline constexpr auto POW10 = make_pow10_table(std::make_index_sequence<20>{});

inline int int_log2_64(uint64_t x) {
  return 63 - std::countl_zero(x | 1);
}

/**
 * Reference:
 * Daniel Lemire, "Computing the number of digits of an integer even faster,"
 * in Daniel Lemire's blog, June 3, 2021,
 * https://lemire.me/blog/2021/06/03/computing-the-number-of-digits-of-an-integer-even-faster/.
 */
inline int fast_digit_count32(uint32_t x) {
  static uint64_t table[] = {
    4294967296,  8589934582,  8589934582,  8589934582,  12884901788,
    12884901788, 12884901788, 17179868184, 17179868184, 17179868184,
    21474826480, 21474826480, 21474826480, 21474826480, 25769703776,
    25769703776, 25769703776, 30063771072, 30063771072, 30063771072,
    34349738368, 34349738368, 34349738368, 34349738368, 38554705664,
    38554705664, 38554705664, 41949672960, 41949672960, 41949672960,
    42949672960, 42949672960};
  return uint32_t((x + table[int_log2_64(x)]) >> 32);
}

/**
 * Reference:
 * Daniel Lemire, "Counting the digits of 64-bit integers,"
 * in Daniel Lemire's blog, January 7, 2025,
 * https://lemire.me/blog/2025/01/07/counting-the-digits-of-64-bit-integers/.
 */
inline int fast_digit_count64(uint64_t x) {
  static int digits[65] = {19, 19, 19, 19, 18, 18, 18,
                           17, 17, 17, 16, 16, 16,
                           16, 15, 15, 15, 14, 14, 14,
                           13, 13, 13, 13, 12, 12,
                           12, 11, 11, 11, 10, 10, 10,
                           10, 9,  9,  9,  8,  8,
                           8,  7,  7,  7,  7,  6,  6,
                           6,  5,  5,  5,  4,  4,
                           4,  4,  3,  3,  3,  2,  2,
                           2,  1,  1,  1,  1,  1};
  static uint64_t table[65] = {9999999999999999999ULL,
                               9999999999999999999ULL,
                               9999999999999999999ULL,
                               9999999999999999999ULL,
                               999999999999999999ULL,
                               999999999999999999ULL,
                               999999999999999999ULL,
                               99999999999999999ULL,
                               99999999999999999ULL,
                               99999999999999999ULL,
                               9999999999999999ULL,
                               9999999999999999ULL,
                               9999999999999999ULL,
                               9999999999999999ULL,
                               999999999999999ULL,
                               999999999999999ULL,
                               999999999999999ULL,
                               99999999999999ULL,
                               99999999999999ULL,
                               99999999999999ULL,
                               9999999999999ULL,
                               9999999999999ULL,
                               9999999999999ULL,
                               9999999999999ULL,
                               999999999999ULL,
                               999999999999ULL,
                               999999999999ULL,
                               99999999999ULL,
                               99999999999ULL,
                               99999999999ULL,
                               9999999999ULL,
                               9999999999ULL,
                               9999999999ULL,
                               9999999999ULL,
                               999999999ULL,
                               999999999ULL,
                               999999999ULL,
                               99999999ULL,
                               99999999ULL,
                               99999999ULL,
                               9999999ULL,
                               9999999ULL,
                               9999999ULL,
                               9999999ULL,
                               999999ULL,
                               999999ULL,
                               999999ULL,
                               99999ULL,
                               99999ULL,
                               99999ULL,
                               9999ULL,
                               9999ULL,
                               9999ULL,
                               9999ULL,
                               999ULL,
                               999ULL,
                               999ULL,
                               99ULL,
                               99ULL,
                               99ULL,
                               9ULL,
                               9ULL,
                               9ULL,
                               9ULL,
                               0ULL};
  const int log = std::countl_zero(x);
  const uint64_t low = table[log];
  const uint64_t high = digits[log];
  return (x > low) + high;
}

template <typename T>
inline int fast_digit_count(T x) {
  if constexpr (sizeof(T) == 4)
    return fast_digit_count32(x);
  else if constexpr (sizeof(T) == 8)
    return fast_digit_count64(x);
  else
    static_assert(sizeof(T) == 4 || sizeof(T) == 8, "Unsupported type size");
}

#endif
