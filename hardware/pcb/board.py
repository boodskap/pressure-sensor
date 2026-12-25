"""Water pressure sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run

# An L beside the bought 5 V step-up board, which lies on the tray at x -33.5 to 1.5, y -19.2 to -1.2.
# It ends at x = -11.1, because the step-up board's cable tie comes up through the tray at x = -13
b = Board("pressure_sensor", "Pressure sensor board",
          outline=[(2.2, -20), (34, -20, 4.5), (34, 20, 4.5), (-11.1, 20), (-11.1, -0.7), (2.2, -0.7, 0)],
          texts=[("SOLAR", -6.6, 10.75), ("SENDER", -4.35, 9.1),
                 ("STEP-UP", 5.9, -2.6, {"size": 0.8}), ("OUT+", 7.4, -10.28, {"size": 0.8}), ("OUT-", 7.4, -12.82, {"size": 0.8})],
          notes=["Pins as in pressure_sensor.ino: D0 half of the sender's signal, D6 sender power (LOW = on), D7 free.",
                 "The sender gives 0.5 to 4.5 V. R6 and R7 halve it, so D0 never sees more than about 2.5 V."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="SIGNAL_HALF", d6="SENDER_ON", d7=None)
b.battery(plug=(4.9, 4.2), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 15.4), switch=(1.2, 15.4), zener=(12.5, -6.6), schottky=(16.1, -6.6), zener_rot=90, schottky_rot=90)

# Sender power: 3V3 through a PNP transistor to the bought step-up board, on for about 0.2 s a minute
P = "Sender power, through the bought 5 V step-up board"
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "Q2_B", 2: "+3V3", 3: "BOOST_PWR"},
      (21.1, -12.4), 0, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", P)
b.res("R4", "3.3k", {1: "SENDER_ON", 2: "Q2_B"}, (24.5, -12.4), 90, block=P)
b.res("R5", "100k", {1: "+3V3", 2: "Q2_B"}, (27.1, -12.4), 90, block=P)
b.wires("J4", 4, "STEP-UP", {1: "BOOST_PWR", 2: "GND", 3: "SENDER_PWR", 4: "GND"}, (4.2, -5.2), 0,
        {1: "IN+", 2: "IN-"}, P)

# Sender cable, and the divider that halves its signal
S = "Pressure sender, 0.5 to 4.5 V"
b.jst("J5", "XH", 4, "SENDER", {1: "GND", 2: "SIGNAL", 3: "GND", 4: "SENDER_PWR"}, (-8.1, 3.7), 0, {1: "G", 2: "S", 3: "G", 4: "5V"}, S)
b.res("R6", "100k", {1: "SIGNAL", 2: "SIGNAL_HALF"}, (20.3, -4.6), 0, block=S)
b.res("R7", "100k", {1: "SIGNAL_HALF", 2: "GND"}, (20.3, -8.2), 0, block=S)
b.cap("C3", "100nF", {1: "SIGNAL_HALF", 2: "GND"}, (24.4, -4.6), 0, block=S)
b.radio_caps(c10u=(28.1, -5.0), c100n=(24.2, -9.2), rot10=90)
run(b)
