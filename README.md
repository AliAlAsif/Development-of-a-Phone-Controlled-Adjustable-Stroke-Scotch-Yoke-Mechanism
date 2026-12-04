# Development of a Phone-Controlled Adjustable Stroke Scotch Yoke Mechanism

[![Bench demonstration showing the Scotch yoke and its web controller](media/scotch-yoke-demo.jpg)](media/scotch-yoke-demo.mp4)

[Watch the 25-second bench demonstration](media/scotch-yoke-demo.mp4) · [Read the full report (PDF)](docs/ME3200_Scotch_Yoke_Report.pdf)

This ME 3200 project at Khulna University of Engineering & Technology converts rotary motion into reciprocating motion. Moving the crank pin along the radial slot sets the stroke. An ESP32 serves a web page that commands the PWM duty of an L298N motor driver connected to an N20 gearmotor.

## Project files

| File | Contents |
| --- | --- |
| [Project report](docs/ME3200_Scotch_Yoke_Report.pdf) | Design calculations, fabrication, wiring, test procedure, and results |
| [SolidWorks assembly](cad/solidworks/Final.SLDASM) | Final assembly and the available native parts in the same folder |
| [Original design](cad/original-design/) | Earlier SolidWorks assembly and its available part files |
| [STEP part](cad/solidworks/Cut-Extrude3.step) | Neutral CAD export of the corresponding part |
| [ESP32 firmware](firmware/ScotchYokeL298N/ScotchYokeL298N.ino) | Local web controls, Stop button, duty history, and command timeout |
| [Stroke trials](data/stroke-trials.csv) and [PWM thresholds](data/start-stop-thresholds.csv) | Measured results in machine-readable form |

Download the repository before opening a SolidWorks assembly so its part files are available locally. If SolidWorks prompts for a part, search the assembly’s folder first.

## Controller setup

Open the Arduino sketch with the ESP32 board package installed. Choose a new access-point password in the sketch before uploading. Join the ESP32’s Wi-Fi network and open the IP address shown in the serial monitor at 115200 baud.

| ESP32 or driver connection | Destination |
| --- | --- |
| GPIO25 | L298N ENA for PWM with the ENA jumper removed |
| GPIO26 / GPIO27 | L298N IN1 / IN2 for the configured direction |
| ESP32 GND | Common ground with L298N |
| L298N OUT1 and OUT2 | N20 motor terminals |

The sketch starts at zero duty. The normal Stop command sets duty to zero, and active drive is disabled after two seconds without a valid command or if the Wi-Fi client disconnects. The plotted quantity is controller-reported PWM duty. Enter a measured supply voltage to display the ideal duty-scaled voltage estimate. Section 3.4 of the report describes the prototype wiring, including its power connections and indicator.

## Bench measurements

Nine crank-pin resets produced **21.5–122.5 mm** of measured slider travel. The signed difference from the ideal stroke of twice the crank radius ranged from **−2.0 to +2.5 mm**.

| Crank radius | Start PWM | Stop PWM |
| --- | ---: | ---: |
| 12 mm | 50% | 40% |
| 30 mm | 65% | 53% |
| 57 mm | 76% | 70% |

These thresholds were measured during clockwise operation at a recorded 7.9 V supply. Stop thresholds were recorded while gradually lowering duty. A separate full-duty run measured approximately **136 rpm** at the uncoupled gearmotor output. Coupled crank speed remains to be measured.

Built and tested by Ali Al Asif.

## License

The [MIT License](firmware/LICENSE) applies to the ESP32 firmware only.
