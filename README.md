# Phone-controlled adjustable-stroke Scotch yoke

[![Bench demonstration showing the Scotch yoke and its web controller](media/scotch-yoke-demo.jpg)](media/scotch-yoke-demo.mp4)

[Watch the 25-second bench demonstration](media/scotch-yoke-demo.mp4)

This ME 3200 project at Khulna University of Engineering & Technology converts rotary motion into reciprocating motion using a 3D-printed Scotch yoke. A movable crank pin sets the stroke. An ESP32 web interface sets the PWM duty for the gearmotor. The demonstration shows the disk and slider moving alongside the controller interface.

## Bench measurements

| Measurement | Result |
| --- | --- |
| Slider travel over nine crank-pin resets | 21.5–122.5 mm |
| Difference from the ideal stroke, twice the crank radius | −2.0 to +2.5 mm |
| Start and stop PWM at 12 mm crank radius | 50% start, 40% stop |
| Start and stop PWM at 57 mm crank radius | 76% start, 70% stop |

The start and stop tests used clockwise rotation at a recorded 7.9 V supply. Stop thresholds were recorded while gradually lowering PWM duty. PWM duty is the commanded drive percentage. Coupled crank speed remains to be measured.

Built and tested by Ali Al Asif.
