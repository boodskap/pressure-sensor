// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/pressure_sensor/pressure_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

int main() {
  using namespace pressure;
  // Strays on both sides are left out.
  uint16_t a[] = {1000, 4095, 1002, 0, 1001, 1001, 999, 1003};
  CHECK(middleMean(a, 8) == 1001);
  uint16_t one[] = {7};
  CHECK(middleMean(one, 1) == 7);
  CHECK(middleMean(one, 0) == 0);

  CHECK(senderMv(0) == 0);
  CHECK(senderMv(2048) == 3000);
  CHECK(senderMv(4095) > 5900);
  CHECK(!plausible(0));     // no power or a broken wire
  CHECK(plausible(500));
  CHECK(plausible(4500));
  CHECK(!plausible(5000));  // short to the supply, or far too much pressure

  // The XIAO's D0 pin was not cut: the radio board's 10 k to 3V3 lifts D0, whatever the pressure
  // is. That has to be a fault and never a pressure, also on a nearly empty battery (3V3 at 3.0 V).
  for (int rail = 3000; rail <= 3400; rail += 100) {
    for (int sender = 0; sender <= 5000; sender += 100) {
      const double d0 = (rail / 10.0 + sender / 100.0) / (1 / 10.0 + 1 / 100.0 + 1 / 100.0);  // mV
      const int raw = d0 >= 3000 ? 4095 : static_cast<int>(d0 * 4096 / 3000);
      CHECK(!plausible(senderMv(raw)));
    }
    const double unplugged = rail * 100.0 / 110.0;
    CHECK(!plausible(senderMv(static_cast<uint16_t>(unplugged >= 3000 ? 4095 : unplugged * 4096 / 3000))));
  }
  CHECK(!plausible(senderMv(0)));  // the button on the radio board, which joins D0 to GND

  CHECK(tenthsKpa(500, 1000, 0) == 0);
  CHECK(tenthsKpa(2500, 1000, 0) == 2500);   // 250 kPa on a sender of 0.5 MPa
  CHECK(tenthsKpa(4500, 1000, 0) == 5000);
  CHECK(tenthsKpa(4500, 2400, 0) == 12000);  // 1.2 MPa
  CHECK(tenthsKpa(4500, 2000, 0) == 10000);  // 1 MPa
  CHECK(tenthsKpa(4500, 400, 0) == 2000);    // 0.2 MPa
  CHECK(tenthsKpa(540, 1000, -5) == 0);      // reads 5 kPa in the open air, set right
  CHECK(tenthsKpa(400, 1000, 0) == 0);       // suction
  CHECK(tenthsKpa(460, 1000, 5) == 0);
  CHECK(tenthsKpa(4700, 1000000, 1000000) > 0);  // the widest settings do not overflow
  CHECK(tenthsKpa(300, 1000000, -1000000) == 0);

  const uint32_t minute = 60000, delay = 10 * minute;
  LowWatch w;
  uint32_t t = 4294967295u - 3 * minute;  // the clock starts again on the way
  CHECK(!w.update(50, 10, delay, t));
  CHECK(!w.update(50, 10, delay, t += 9 * minute));
  CHECK(w.update(50, 10, delay, t += minute));
  CHECK(w.update(110, 10, delay, t += minute));   // not clearly back yet
  CHECK(!w.update(120, 10, delay, t += minute));
  // A tap that opens now and then
  CHECK(!w.update(50, 10, delay, t += minute));
  CHECK(!w.update(100, 10, delay, t += 9 * minute));
  CHECK(!w.update(50, 10, delay, t += minute));
  CHECK(!w.update(50, 10, delay, t += 9 * minute));
  CHECK(w.update(50, 10, delay, t += minute));
  CHECK(!w.update(50, 0, delay, t += minute));  // turned off
  // With a high limit it ends a tenth above it.
  CHECK(w.update(1000, 200, 0, t));
  CHECK(w.update(2100, 200, 0, t));
  CHECK(!w.update(2200, 200, 0, t));
  w.update(0, 10, 0, t);
  w.unknown();
  CHECK(!w.low());

  Extremes e;
  CHECK(!e.any());
  e.add(300); e.add(100); e.add(200);
  CHECK(e.any() && e.lowest() == 100 && e.highest() == 300);
  e.forget();
  e.add(250);
  CHECK(e.lowest() == 250 && e.highest() == 250);

  FaultWatch f;
  CHECK(!f.update(false));
  CHECK(f.update(false));
  CHECK(f.update(false));
  CHECK(!f.update(true));

  std::printf(failures ? "%d checks failed\n" : "Pressure arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
