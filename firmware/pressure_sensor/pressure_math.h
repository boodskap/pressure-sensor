// Arithmetic and rules of the water pressure sensor. It uses no Arduino code, so it can also be
// tested on a computer.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace pressure {

// The sender gives 0.5 V at no pressure and 4.5 V at its full range.
constexpr int32_t kZeroMv = 500;
constexpr int32_t kSpanMv = 4000;
constexpr int32_t kFullKpa = 500;  // with scale_per_mille 1000

// Well outside that range something is wrong: no power, a broken wire, a short, or more pressure
// than the sender is made for. An uncut D0 pin reads above 5000 mV at any pressure.
constexpr int32_t kLowestMv = 300;
constexpr int32_t kHighestMv = 4700;

// Mean of the middle half of the readings. Leaves out strays, and evens out the ripple of a pump.
// Sorts the list in place.
inline uint16_t middleMean(uint16_t* values, size_t count) {
  if (count == 0) return 0;
  for (size_t i = 1; i < count; i++) {
    const uint16_t v = values[i];
    size_t j = i;
    for (; j > 0 && values[j - 1] > v; j--) values[j] = values[j - 1];
    values[j] = v;
  }
  const size_t from = count / 4, to = count - from;
  uint32_t sum = 0;
  for (size_t i = from; i < to; i++) sum += values[i];
  return static_cast<uint16_t>((sum + (to - from) / 2) / (to - from));
}

// 12 bits over 3.0 V, behind a divider that halves the sender's voltage
inline int32_t senderMv(uint16_t raw) { return (static_cast<int32_t>(raw) * 6000 + 2048) / 4096; }

inline bool plausible(int32_t mv) { return mv >= kLowestMv && mv <= kHighestMv; }

// Pressure above the air's, in tenths of a kPa. offsetKpa is added at the end. The sender cannot
// measure suction, so anything below 0 is 0.
inline int32_t tenthsKpa(int32_t mv, int32_t scalePerMille, int32_t offsetKpa) {
  const int64_t top = static_cast<int64_t>(mv - kZeroMv) * kFullKpa * 10 * scalePerMille;
  const int64_t bottom = static_cast<int64_t>(kSpanMv) * 1000;
  const int64_t v = (top + (top < 0 ? -bottom : bottom) / 2) / bottom + static_cast<int64_t>(offsetKpa) * 10;
  return v < 0 ? 0 : v > INT32_MAX ? INT32_MAX : static_cast<int32_t>(v);
}

// Says "low" once the pressure has stayed below the limit for a while, so that a tap or a flush
// does not set it off. It ends when the pressure is clearly back.
class LowWatch {
 public:
  bool update(int32_t tenths, int32_t lowKpa, uint32_t delayMs, uint32_t now) {
    const int32_t limit = lowKpa * 10;
    if (lowKpa <= 0) {
      below_ = low_ = false;
    } else if (low_) {
      // A tenth more than the limit, and at least 2 kPa
      if (tenths >= limit + (limit / 10 > 20 ? limit / 10 : 20)) below_ = low_ = false;
    } else if (tenths >= limit) {
      below_ = false;
    } else {
      if (!below_) since_ = now;
      below_ = true;
      low_ = now - since_ >= delayMs;
    }
    return low_;
  }
  // Without a good reading there is nothing to say about the pressure.
  void unknown() { below_ = low_ = false; }
  bool low() const { return low_; }

 private:
  bool below_ = false, low_ = false;
  uint32_t since_ = 0;
};

// Lowest and highest pressure since the last report that arrived
class Extremes {
 public:
  void add(int32_t v) {
    if (!any_ || v < lowest_) lowest_ = v;
    if (!any_ || v > highest_) highest_ = v;
    any_ = true;
  }
  void forget() { any_ = false; }
  bool any() const { return any_; }
  int32_t lowest() const { return lowest_; }
  int32_t highest() const { return highest_; }

 private:
  bool any_ = false;
  int32_t lowest_ = 0, highest_ = 0;
};

// Two bad looks in a row make a fault, and one good look ends it.
class FaultWatch {
 public:
  bool update(bool good) {
    bad_ = good ? 0 : bad_ < 2 ? bad_ + 1 : 2;
    return fault();
  }
  bool fault() const { return bad_ >= 2; }

 private:
  uint8_t bad_ = 0;
};

}  // namespace pressure
