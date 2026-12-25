// Solar water pressure sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a 5 V pressure sender.
// Looks at the pressure once a minute, reports every ten minutes, and tells at once when the
// pressure stays low, comes back, or the sender stops answering. Sleeping, radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include "pressure_math.h"
#include "sensor_node.h"

constexpr uint8_t PIN_SIGNAL = D0;        // half of the sender's voltage, through two resistors
                                          // Cut the XIAO's D0 pin: the radio board pulls it to 3V3
constexpr uint8_t PIN_SENDER_POWER = D6;  // PNP transistor: LOW switches the step-up board and the sender on

constexpr uint32_t SETTLE_MS = 100;  // for the step-up board, the sender and the capacitor on the signal

pressure::LowWatch lowWatch;
pressure::Extremes extremes;
pressure::FaultWatch faultWatch;

int32_t senderMv = 0;      // as last measured
int32_t tenthsKpa = -1;    // the same as a pressure, or -1 if it makes no sense
uint32_t lookedAt = 0;

bool lowTold = false, faultTold = false;  // as the receiver knows them
bool lowSent = false, faultSent = false;  // as in the report on its way

int32_t measureSender() {
  uint16_t readings[32];
  pinMode(PIN_SIGNAL, INPUT);
  digitalWrite(PIN_SENDER_POWER, LOW);
  delay(SETTLE_MS);
  for (uint16_t& r : readings) {
    r = analogRead(PIN_SIGNAL);  // sensor_node.h has set 12 bits over 3.0 V
    delay(3);
  }
  digitalWrite(PIN_SENDER_POWER, HIGH);
  pinMode(PIN_SIGNAL, INPUT_PULLDOWN);
  return pressure::senderMv(pressure::middleMean(readings, sizeof(readings) / sizeof(readings[0])));
}

void look() {
  senderMv = measureSender();
  lookedAt = millis();
  const bool good = pressure::plausible(senderMv);
  faultWatch.update(good);
  tenthsKpa = good ? pressure::tenthsKpa(senderMv, setting(sensorlink::kScale), setting(sensorlink::kOffset)) : -1;
  if (good) {
    extremes.add(tenthsKpa);
    lowWatch.update(tenthsKpa, setting(sensorlink::kLowKpa), setting(sensorlink::kAlarmDelayMin) * 60000UL, lookedAt);
  } else if (faultWatch.fault()) {
    lowWatch.unknown();
  }
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  digitalWrite(PIN_SENDER_POWER, HIGH);
  pinMode(PIN_SENDER_POWER, OUTPUT);
  digitalWrite(PIN_SENDER_POWER, HIGH);
  pinMode(PIN_SIGNAL, INPUT_PULLDOWN);
}

void measure(sensorlink::Report& report, float chipC) {
  look();
  lowSent = lowWatch.low();
  faultSent = faultWatch.fault();
  if (tenthsKpa >= 0) report.values.add(sensorlink::kLiquidPressure, tenthsKpa);
  // Also after a single bad look, so that a warning is never taken as told without being sent
  if (!faultSent) report.values.add(sensorlink::kAlarm, lowSent);
  report.values.add(sensorlink::kSensorFault, faultSent);
  // The second and third pressure are the lowest and the highest since the last report. They go
  // out only together with the first, so that their numbers always mean the same.
  if (tenthsKpa >= 0 && extremes.any()) {
    report.values.add(sensorlink::kLiquidPressure, extremes.lowest());
    report.values.add(sensorlink::kLiquidPressure, extremes.highest());
  }
  report.values.add(sensorlink::kVoltage, senderMv);
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));
}

// Asked every two seconds during sleep.
bool reportNow() {
  static bool tooEmpty = false;
  if (millis() - lookedAt >= LOOK_EVERY_MS) {
    // Leave the sender off when the battery is nearly empty: its 5 V would drain it further, and
    // with too little voltage it would give wrong readings.
    tooEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (tooEmpty) lookedAt = millis();
    else look();
  }
  if (tooEmpty) return false;
  return lowWatch.low() != lowTold || faultWatch.fault() != faultTold;
}

void reported(bool delivered) {
  if (!delivered) return;
  lowTold = lowSent;
  faultTold = faultSent;
  extremes.forget();
}

void setup() { beginNode(); }
void loop() { runNode(); }
