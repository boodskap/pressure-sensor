# Pressure Sensor

A small solar sensor that you can print and build yourself. It measures the water pressure in a pipe at home, and warns when the pressure stays low: an empty tank, a pump that did not start, or a closed valve. It sends by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

![The pressure sensor: a small case with a solar panel strapped to a pipe, beside a tee with a brass stop valve and a steel pressure sender](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).
>
> Have someone qualified check the plumbing before you use it.

## What it does

- **Looks at the pressure once a minute** and reports every 10 minutes: the pressure now, and the lowest and highest since the last report.
- **Warns when the pressure stays low.** The first setting is below 10 kPa for 10 minutes. It also tells when the pressure is back.
- **Notices a broken wire** or a dead sender, and says so instead of showing a wrong pressure.
- **Bought metal holds the water.** The tee, the valve and the sender are ordinary rated plumbing parts. No printed part touches the water or carries its pressure.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  P[Pressure sender on the pipe] -- 3 wires --> A[Solar case]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Choosing the sender](#choosing-the-sender) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Fitting it to the pipe](#fitting-it-to-the-pipe) · [Check it](#check-it) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the pressure sensor on a water pipe: the solar case on its saddle, and beside it the tee with the stop valve and the pressure sender](docs/images/cutaway.png)

![Exploded view of the pressure sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model, with the pipe shown short. They show the [circuit board](#circuit-board); a hand-wired unit has the two radio boards stacked and loose parts instead. Small details on the bought boards are simplified. The sender's cable and the shelf mount for upright pipes and walls are not shown.

## How it works

The sender is a steel part that turns pressure into a voltage: 0.5 V with no pressure and 4.5 V at the top of its range. It needs 5 V and would empty the battery if it stayed on. So the program switches it on through a transistor and a small step-up board for about a fifth of a second each minute.

Two equal resistors halve the signal, because the XIAO cannot take 4.5 V. A voltage below 0.3 V or above 4.7 V cannot come from a healthy sender in its range. After two such looks in a row the sensor reports a fault.

**What to expect:** 10 m of water height gives about 98 kPa, or 1 bar. A tap on the ground floor with the tank's water level 9 m above it should show about 88 kPa while no water runs, and less while it does.

## Choosing the sender

Buy one with a **5 V supply, a 0.5 to 4.5 V output, a G1/4 thread and a stainless steel body**. Its range must lie above the highest pressure your pipe can have, **including the surge when a pump stops or a tap shuts fast**.

| Your pipe | Sender | `scale_per_mille` |
|---|---|---|
| From an overhead tank, up to about 3 m below it | 0 to 0.2 MPa | 400 |
| From an overhead tank, home of a few floors | 0 to 0.5 MPa, as in the parts list | 1000 |
| After a booster pump | 0 to 1 MPa or 1.2 MPa | 2000 or 2400 |

Sellers of these senders give an error of ±1.5% of the range. That is ±7.5 kPa for 0.5 MPa and ±18 kPa for 1.2 MPa, so do not buy a much larger range than you need. [Setting the zero](#check-it) removes part of it. We found no maker's data sheet, so ask your seller for one, with the pressure that the sender withstands and whether it is approved for drinking water.

## Parts and cost

This list is for the hand-wired unit. All together it costs about **₹4,150**. With the [circuit board](#circuit-board) the diodes, transistor, resistors and capacitor come with the board instead; we have not priced the board. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. A plumber's work comes on top. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,041** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| Step-up board, 0.9–5 V to 5 V, at most 35 × 18 × 10 mm ([ElectronicsComp](https://www.electronicscomp.com/dc-dc-boost-module-0.9v-5v-to-5v-600ma-usb-step-up-board-5v-output)) | 1 | 53 |
| 2N3906 transistor ([DNA Technology](https://www.dnatechindia.com/electronic_components_ic/2n-3906-small-signal-pnp-transistor.html)) | 1 | 3 |
| Resistors 100 kΩ (3) and 3.3 kΩ (1), 1% if you can; capacitor 100 nF (1) | | 10 (est.) |
| **Pressure sender**, stainless steel, G1/4, 5 V, 0 to 0.5 MPa, with cable ([Robu](https://robu.in/?p=890217)) | 1 | **1,354** |
| **Plumbing** | | **350 (est.)** |
| Tee for your pipe with a ½ inch brass thread on its branch | 1 | 50 |
| Brass mini ball valve, ½ inch, male × female | 1 | 200 |
| Brass reducing bush, ½ inch male × ¼ inch female (G1/4), and thread tape | 1 | 100 |
| **Printing and assembly** | | **400 (est.)** |
| ASA filament, about 110 g with the saddle or 160 g with the shelf; screws as below; two outdoor cable ties up to 7.5 mm wide; neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink | | 400 |

For a pipe after a booster pump, a [1.2 MPa sender at Hubtronics](https://hubtronics.in/1.2mpa-pressure-sensor) costs about ₹1,125.

**Screws**, stainless:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 4 | Hood |
| M2.5 × 12 mm countersunk, with nuts | 4 | Sunshade to hood |
| M2.5 × 10 mm pan head | 4 | Pipe saddle to base. Longer ones can come through beside the battery |
| *or* M2.5 × 14 mm pan head | 4 | Shelf mount to base. Their heads go into the shelf's hollows |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. [`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) holds everything on one plate of 256 × 256 mm, **including both mounts**, so remove the one that you do not need. [The STEP file](hardware/pressure_sensor.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `pipe_saddle` | 1 | **6, 100%** | For a **level pipe**, 15 to 34 mm across |
| `shelf_mount` | 1 | **6, 50%** | For an **upright pipe or a wall**. Print this one or the saddle. It prints upside down |
| `base`, `sunshade`, `hood` | 1 each | 4, 30% | The solar case, shared with other sensors |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and ASA, which stands the sun. The mount carries the load, so do not print it with fewer walls or less infill. **Never print the tee, the bush or any other part that holds water.**

> [!WARNING]
> **Printed parts before 25 December 2026, 18:30 UTC?**
> - **Do not use a mount printed before 16:45 UTC that day.** The earlier shelf was too thin, and both mounts fell short of our margin in a simulation at 60 °C.
> - **Print the pipe saddle again, solid.** The hood is now 3 mm taller, so a push on it bends the saddle more. At 50% infill it only just reached our goal.
> - **The hood must be the taller one for the circuit board.** A hand-wired unit still fits under the earlier hood. The base, tray, sunshade and spacers have not changed.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would spoil the reading.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

If the pin is not cut, the sensor should report `sensor_fault` and no pressure. We checked that by calculation only.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| 2N3906 emitter (E) | 3V3 |
| 2N3906 base (B) | 3.3 kΩ, then D6 |
| 100 kΩ | Between 2N3906 base and 3V3 |
| 2N3906 collector (C) | Step-up board IN+ |
| Step-up board IN− and OUT− | GND |
| Step-up board OUT+ | Sender's supply wire, often red |
| Sender's ground wire, often black | GND |
| Sender's signal wire, often yellow | 100 kΩ, then the wire on D0 |
| 100 kΩ | Between D0 and GND |
| 100 nF | Between D0 and GND |

**Never join the sender's signal straight to D0.** Up to 4.5 V would come out of it, which can destroy the XIAO. Wire colours differ between makers, so go by your sender's own sheet.

The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [at the top of this page](#pressure-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The 5 V step-up board also stays a bought one: it lies beside the circuit board and joins it with four short wires. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/pressure_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**With this board you do not cut the D0 pin.** The board leaves the radio board's D0 open, so its resistor and button are not connected. Never plug the radio board straight onto the XIAO here.

It also adds something that the hand wiring does not have: a transistor that is meant to keep a battery with its plug the wrong way round away from the XIAO. Check the battery with a meter all the same.

**Files**, in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `pressure_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Changing the board in KiCad 9 |
| [`fabrication/pressure_sensor_gerbers.zip`](hardware/pcb/fabrication/pressure_sensor_gerbers.zip) | The board maker |
| [`fabrication/pressure_sensor_parts_list.csv`](hardware/pcb/fabrication/pressure_sensor_parts_list.csv), `pressure_sensor_placement.csv` | Having the small parts fitted. The shop's part numbers are empty: choose them, and check each part's direction in the maker's preview |
| [`fabrication/pressure_sensor_schematic.pdf`](hardware/pcb/fabrication/pressure_sensor_schematic.pdf), `pressure_sensor_assembly_drawing.pdf` | Building and reviewing |
| `pressure_sensor.step` | The board in the case's own position |
| `board.py`, `fit.json` | The script that made the board, and the fit check |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The sockets, the two radio boards and the wires are soldered by hand. The other parts can be fitted by the maker, or by hand with a fine tip.

**The plugs**

| Marked | Plug | Goes to |
|---|---|---|
| BATTERY | JST PH, 2-pin | Battery. Check + and − with a meter first |
| SOLAR | JST XH, 2-pin | Solar panel, + and − |
| HEAT SW | JST XH, 3-pin, outer two used | Heat switch, either way round |
| SENDER | JST XH, 4-pin | Sender's cable: **G** ground, **S** signal, **G** spare or the cable's screen, **5V** supply |
| STEP-UP | 4 holes for wires | Step-up board: IN+, IN−, OUT+, OUT− |

**The plugs' wires come in no fixed order**, so compare every plug with the letters on the board before you push it in. A 5 V wire on the S pin could damage the XIAO.

**Putting it together**

1. Solder the small parts, then the sockets. The transistor Q2 must have its pins in the order base, emitter, collector: compare the data sheet of the one you bought.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on, with the wires through the two inner holes and + at +. Check that the wires touch nothing else. Solder the 14 pins, then the two wires.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut every pin and wire under the board to 2 mm or less.** The tray's steel screw heads lie close below, so stick insulating (Kapton) tape over them.
5. Before any power, check with a meter that these pairs are not joined: BAT+ and GND, 3V3 and GND, 5V and GND.
6. Power it by USB only, without the battery and the sender, and load the program. Then check that the step-up board gives about 5 V for a moment once a minute. A meter may be too slow to show all of it.
7. Unplug the USB and connect the sender.
8. When all soldering is done and the battery and tray are in, lay the board on 2.5 mm foam tape that does not conduct, over the tray's right side. Fix the step-up board on the left with the same tape. **Do not use cable ties here:** the tray's slots cannot hold the boards, and a tie over the battery would take the room it needs to swell. Soft foam pads between the boards and the hood's roof keep them down instead, so that the closed hood touches them lightly. Stick one of about 10 × 12 mm on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. Stick another on the step-up board, clear of the sunshade's nuts. **Measure the gap to the roof at each place, and take foam 1 to 1.5 mm thicker.** In our 3D model the gap is 5.7 mm over the LoRa board, so its pad is about 7 mm thick. Over a 10 mm high step-up board on 2.5 mm tape it is 9.5 mm, so that pad is about 11 mm thick.
9. Check the battery's polarity with a meter and plug it in **before** you use USB again. With a reversed battery and USB together, the charger could still push a small current into it.

**What we could not confirm:** the height of the radio board's sockets (we took 8.5 mm), the thickness of the two bought boards, the size of your step-up board, and the pin order of the transistor you buy. Measure them before you order. On the computer the board fits in the case, but a pin comes as close as 0.3 mm to a screw head. That is why step 4 matters.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **In a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. In every unit, fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/pressure_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

These steps are for the hand-wired unit. With the [circuit board](#circuit-board), its own steps take the place of steps 3 and 4.

First [cut the D0 pin](#first-cut-the-d0-pin), then load the firmware and try everything on the table. **Finish all soldering before the battery goes into the case.** If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

1. **For a level pipe**, push two cable ties through the saddle's tunnels, then screw the saddle to the base from below with four M2.5 × 10 mm screws. **For an upright pipe or a wall**, screw the shelf to the base from below with four M2.5 × 14 mm screws.
2. Bring the sender's cable in through the base's hole.
3. Solder the transistor, the resistors and the capacitor, and cover each joint with heat-shrink. Before you join the 3.3 kΩ resistor to D6 and before you connect the sender, power the board by USB and touch the resistor's free end to GND. The step-up board's output should then be about 5 V, and 0 V when you let go. Unplug the USB and solder the resistor to D6.
4. Connect the sender. Put a cable tie on its cable inside the case, so that a pull does not reach the solder. Lay the step-up board and the radio stack side by side on the tray, on foam tape that does not conduct, and stick a soft foam pad on each. Make each pad 1 to 1.5 mm thicker than the gap to the hood's roof, and keep it clear of the sunshade's nuts, so that the closed hood lightly holds the boards down. Do not put cable ties round the tray.
5. When all soldering is done, tape the battery to the base with the heat switch touching it. Screw the tray over them with the **three M2.5 × 14 mm** screws.
6. Stick the LoRa antenna flat inside the hood's long wall.
7. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cable's hole with neutral-cure silicone.
8. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.

## Fitting it to the pipe

**Have a plumber do this.** A joint that lets go can flood a home.

1. Shut off the water, switch off the pump so that it cannot start, and open a tap to let the pressure out.
2. Fit the tee into the pipe, with its branch level or pointing a little down, where nobody can step on the valve and sender or knock against them. **If the pipe is metal, ask an electrician first:** old homes may use it as an earth, and a plastic tee would break that connection. Use a tee, valve and bush that are rated for the pipe's pressure and approved for drinking water. Support the pipe on both sides of the tee.
3. **Unplug the cable from the sender**, so that it does not twist. Screw in the ball valve, then the bush, then the sender. A G1/4 thread is straight and does not seal by itself: use the sealing ring that fits your sender and bush, and thread tape only on tapered threads. Hold the part behind with a second spanner, so that the tee is not twisted. Turn the sender by its steel hexagon and never by its plug or cable.
4. Leave the ball valve open, let the water in slowly and look for drops at every joint. Run the pump too, if there is one. Look again after an hour, and the next day. Then plug the cable in.
5. Strap the case to the pipe where the sun reaches the panel, or put four 4 mm **pan head** screws, about 40 mm long, with wall plugs into the wall. Countersunk heads can split the print. Do not hang it where it could fall on somebody. Let the cable hang in a loop below the case and the sender's plug, so that rain drips off.

> [!WARNING]
> **Never unscrew a sender that is under pressure.** It can fly off. Shut the pump and the pipe's stop valve, let the pressure out at a tap, close the small ball valve, and then loosen the sender slowly with your face away from it. A little water is still trapped behind the valve. **Never leave the ball valve closed with the sender on it:** water trapped there swells in the sun, and can burst the parts.

## Check it

1. **Set the zero.** Do this before you fit the sender, while it lies in the open air. Read `liquid_pressure_kpa` and `voltage_mv`. If the voltage is not 500 mV, set `offset` to the correction in kPa: at 0.5 MPa range, each 8 mV is 1 kPa. With 516 mV it shows 2 kPa too much, so set −2. A sender that sits a little under 500 mV shows 0, so use the voltage and not the pressure.
2. **Compare it with a gauge.** Screw a pressure gauge onto a garden tap on the same pipe and at the same height, with no water running. If the difference grows with the pressure, change `scale_per_mille` a little.
3. **Try the warning.** Close the pipe's stop valve, open a tap, and wait. With the first settings the warning should come after 10 to 12 minutes.
4. **Try the fault.** Unplug the sender. After two to three minutes `sensor_fault` should be yes. On the table, also take off each of its three wires in turn. By our reckoning a broken ground wire gives a fault or a pressure near the top of the range, so do not trust a sudden very high reading before you have looked at the plug.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings, give it a name, and check these:

| Setting | At first | What it does |
|---|---|---|
| **Time between readings** (`period_s`) | 600 s | How often it reports. Warnings come sooner |
| **Warn below** (`low_kpa`) | 10 kPa | 0 turns the warning off. Look at a normal day first, then choose about half of the lowest pressure you see |
| **Minutes before warning** (`alarm_delay_min`) | 10 | How long the pressure has to stay low |
| **Reading multiplied by** (`scale_per_mille`) | 1000 | The sender's range: 400 for 0.2 MPa, **1000 for 0.5 MPa**, 2000 for 1 MPa, 2400 for 1.2 MPa |
| **Added to the reading** (`offset`) | 0 | Kilopascals to add, for the zero |

A 0.5 MPa sender can be 7.5 kPa off, so set the zero before you trust a limit as low as 10 kPa.

It reports:

| Name | Meaning |
|---|---|
| `liquid_pressure_kpa` | Pressure now. 100 kPa is 1 bar, or about 14.5 psi |
| `liquid_pressure_2_kpa` | Lowest since the last report |
| `liquid_pressure_3_kpa` | Highest since the last report |
| `alarm` | The pressure has stayed low |
| `sensor_fault` | No sensible answer from the sender: a broken wire, a short, no 5 V, a pressure above its range, or a D0 pin that was not cut. The pressure is then left out |
| `voltage_mv` | The sender's own voltage, for setting the zero |
| `temperature_c` | Inside the case |
| `battery_mv`, `charging`, `battery_low` | Its battery |

For a warning about **too much** pressure, set an upper limit for this sensor on the receiver's page. It is compared only with the pressure at each report, so it can miss a peak in between: look at `liquid_pressure_3_kpa` for that. **Above the sender's range you get `sensor_fault` and no pressure.** So treat a fault as possible high pressure until a gauge says otherwise.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set low_kpa 20`. Close the Serial Monitor and the sensor starts again with them.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between readings, 1 to 720 |
| `{"low_kpa": 20}` | `00 2B 28` | Warn below 20 kPa |
| `{"alarm_delay_min": 20}` | `00 1A 28` | But only after 20 minutes |
| `{"scale_per_mille": 2400}` | `00 06 C0 25` | For a sender of 1.2 MPa |
| `{"offset": -5}` | `00 05 09` | Takes 5 kPa off the pressure |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**These are estimates. Nothing has been measured.** Reporting every 10 minutes to the home receiver should use about 4 mAh a day, and looking at the pressure every minute about 2 mAh more. At 6 mAh a day, a 500 mAh cell would last **roughly two months without any sun**, allowing for some loss. This assumes that the [D0 pin is cut](#first-cut-the-d0-pin), or that you use the circuit board: otherwise the radio board's resistor would use about 3 to 4 mAh a day more. In direct sun the panel should refill a day's use within an hour. In a shaded shaft it may not keep up, so look at `battery_mv` in the first weeks. LoRaWAN over a long distance uses more.

Below 3.55 V it reports only once an hour, but still sends warnings. Below 3.3 V it switches the sender off, **sends nothing and gives no warnings** until the sun has charged it. So look into it when the receiver has not heard from it for a while. To charge by USB, take the hood off in a dry place. The heat switch stops charging by the sun above 40 °C, but not charging by USB.

## Limits and cautions

- **Not a safety device.** Do not let it switch a pump or a valve. Reports can get lost. A pump, a pressure tank or a water heater needs its own rated pressure switch and relief valve.
- **Cold water only.** Never fit it to a boiler, a geyser, gas, steam or a swimming pool's chemicals.
- **It misses water hammer.** A surge lasts a fraction of a second and the sensor looks once a minute. A surge can still damage the sender.
- **No suction.** It shows 0 when the pipe sucks air.
- **A closed ball valve looks like a steady pressure,** because the water behind it is trapped. Leave the valve open, with its lever in line, whenever the sender is on.
- **Drinking water.** Use only fittings and a sender approved for it. We have not confirmed that approval for the parts listed here.
- **Frost** can burst the valve and the sender. Drain them where it freezes. A lithium cell must not be charged below 0 °C either, and nothing here prevents that.
- **Strength is only simulated.** We simulated a brief push or pull of 100 N on the case, about 10 kg, with the mount at 60 °C. A typical ASA print held it with an estimated margin of 3.2 for the shelf on a wall, 4.3 for the shelf on a pipe and 3.1 for the saddle, with the force at the hood's top. Our goal was 2. No print was tested, and one with badly bonded layers can break at less than that push. Screws, wall plugs, cable ties, the case and the pipe were left out. Do not lean on it or use it as a handle.
- **Standing water.** The water in the branch hardly moves. Keep the branch short, and let the tap run for a moment after work on the pipe.
- **Battery.** Do not use a swollen, dented or unprotected cell.
- **The case** sheds rain but is not sealed against standing water. Keep it off places that flood.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the water pressure sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 240 x 225 x 135 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The reading against a calibrated gauge, over the whole range, in heat and cold, and again after some months.
- The circuit board: nobody has made one yet.
- The step-up board and the transistor: starting on a low battery, and the time the sender really needs.
- The assembled fittings at 1.5 times the working pressure, and with repeated surges.
- Rain, a hot roof, radio range, battery life in shade, and the fit of the printed parts.

**Improve**

- Use a sender with a data sheet, a drinking water certificate and a low-voltage digital output. That does away with the step-up board and most of the loose parts.
- Add a hardware watchdog, so that a stuck program cannot leave the sender on and empty the battery.
- Tell the difference between a broken wire and a pressure above the range.
- Watch for quick surges with a small circuit that stays awake.
- Learn the normal pressure of each home, and find slow leaks from the way it falls at night with the supply shut.
- Go from the [circuit board](#circuit-board) here to one board with its own certified radio module and step-up circuit, use a sealed plug for the sender, and protect its wires against surges from lightning.
- Seal the case with a gasket and a vent. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Pressure instruments | IEC 61298 for testing, IEC 60770 for transmitters, calibration by an NABL laboratory in India |
| Parts in drinking water | NSF/ANSI/CAN 61, BS 6920, and the BIS standards for the pipe and fittings used |
| Pipe threads | ISO 228-1 (G) and ISO 7-1 (R). Do not mix them with NPT |
| Water and dust | IEC 60529 (IP rating) |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Electrical safety and EMC | IEC 62368-1, EN 301 489 |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/pressure_sensor`](firmware/pressure_sensor) | The program. `pressure_sensor.ino` and `pressure_math.h` are about the pressure. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, files for the board maker, schematic |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
