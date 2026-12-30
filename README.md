# Arduino 5-Finger Bionic Robotic Hand Starter Kit (MG90S + Sensor Shield V5)

Open-source Arduino Uno R3 `<Servo.h>` starter firmware, Sensor Shield V5 pinout map, isolated 5V 3A power architecture, and tendon calibration guide for a 3D-printed 5-finger tendon-driven bionic robotic hand.

Built and maintained by **[Avesh Technologies](https://aveshtech.in)** (Mohali / Chandigarh, Punjab, India).

- **Product & Complete Hardware Kit (DIY ₹6,299 / Assembled ₹7,198):** [aveshtech.in/products/arduino-bionic-hand-robotics-kit/](https://aveshtech.in/products/arduino-bionic-hand-robotics-kit/)
- **Machine-Readable Markdown Spec:** [?format=md](https://aveshtech.in/products/arduino-bionic-hand-robotics-kit/?format=md)
- **30-Second Workshop Assembly Clip:** [aveshtech.in/videos/reel-customer-robotic-hand/](https://aveshtech.in/videos/reel-customer-robotic-hand/) *(mechanical assembly footage showing finger fitting, joint inspection, and palm close-ups; not a powered servo demonstration)*

> **Educational prototype notice:** This project is an educational robotics and prosthetic-kinematics prototype for B.Tech / Diploma labs, exhibitions, and makers. It is not a certified medical device or clinical prosthetic.

---

## Bill of Materials

| Component | Role |
| :--- | :--- |
| Arduino Uno R3 (ATmega328P) + USB Cable | Host microcontroller generating 5x 50 Hz PWM servo signals |
| Sensor Shield V5 | Isolated 5-servo header breakout with screw-terminal external power bus |
| 5x MG90S Metal-Gear Micro Servos | Independent finger tendon actuators (Thumb, Index, Middle, Ring, Pinky) |
| 3D-Printed Articulated Hand Parts | Life-scale (~28 x 16 x 12 cm) hinged phalanges, palm, and forearm mount |
| Braided Dyneema Tendon Lines + Return Elastics | Low-stretch flexor tendons paired with passive elastic extension return |
| Dedicated 5V 3A DC Barrel PSU | External regulated servo rail preventing MCU brownouts under load |

---

## Reference Pinout (Sensor Shield V5, `SEL` Jumper Removed)

Always remove the **SEL** power jumper on Sensor Shield V5 before feeding the dedicated 5V 3A DC barrel supply into the shield's external screw terminal. Keep a common GND link between the PSU and Arduino Uno R3.

| Finger / Subsystem | Arduino Uno Pin | Power Rail | Notes |
| :--- | :--- | :--- | :--- |
| Thumb Servo (MG90S) | `D3` (PWM) | External 5V 3A | Zero horn angle before tying Dyneema line |
| Index Finger Servo (MG90S) | `D5` (PWM) | External 5V 3A | Pinch, point, and fist channel |
| Middle Finger Servo (MG90S) | `D6` (PWM) | External 5V 3A | Paired with index for peace gesture |
| Ring Finger Servo (MG90S) | `D9` (PWM) | External 5V 3A | Hardware Timer1 PWM |
| Pinky Finger Servo (MG90S) | `D10` (PWM) | External 5V 3A | Stagger moves 15 to 25 ms to limit inrush |
| Bulk Decoupling (Optional) | Shield VCC / GND | External 5V 3A | Add 470uF to 1000uF electrolytic cap if ripple appears |

*Note: Match final pin order and rest angles to your delivered `/my-kit` wiring PDF before attaching tendons.*

---

## Why 5x MG90S Metal-Gear Servos Instead of Entry SG90 Builds?

| Feature | This Architecture (5x MG90S Metal-Gear) | Entry SG90 Plastic-Gear Builds |
| :--- | :--- | :--- |
| Servo gear train | Metal gears for repeated tendon load | Nylon gears (higher stripping risk under stall) |
| Independent control | 5 separate PWM channels (`D3`, `D5`, `D6`, `D9`, `D10`) | Often 1 to 2 coupled servos |
| Power architecture | Dedicated 5V 3A barrel PSU via Sensor Shield V5 | Often relies on USB 5V (causes Uno resets) |
| Tendon lines | Braided low-stretch Dyneema + return elastics | Standard nylon thread (stretches over time) |

---

## 5-Step Build & Tendon Calibration Sequence

1. **Dry-fit printed joints:** Check every hinge pin and phalanx channel for smooth motion by hand before mounting servos.
2. **Center all 5 MG90S servos first:** Flash [`bionic_hand_starter/bionic_hand_starter.ino`](./bionic_hand_starter/bionic_hand_starter.ino) with horns detached so each servo rests at `OPEN_DEG` (15 degrees).
3. **Isolate servo power:** Stack Sensor Shield V5 on Uno R3, remove the `SEL` jumper, connect the dedicated 5V 3A barrel PSU to the screw terminal, and verify common GND continuity.
4. **Thread Dyneema tendons and return elastics:** Route each braided line from fingertip to servo horn with mild tension while fingers lie open, then attach opposing elastics.
5. **Tune `CLOSED_DEG` per finger:** Raise one finger limit at a time until each finger closes smoothly into a fist without buzzing against mechanical stops.

---

## Future Upgrade Paths

Because `A0` to `A5` analog pins and UART remain free on Arduino Uno R3, you can extend this build with:
- **Flex-Sensor Mirror Glove:** Compare with [Sign Language to Speech & Text Smart Glove](https://aveshtech.in/projects/sign-language-speech-text-smart-glove/)
- **Wireless Multi-Axis Pick-and-Place:** Compare with [Smart Gesture-Controlled Robotic Arm over Wi-Fi](https://aveshtech.in/projects/smart-gesture-controlled-robotic-arm-wifi/)
- **OpenCV / MediaPipe Vision Control:** Stream 5 target finger angles over USB serial from Python
- **More Builds & Guides:** [Robotics & Servo Arm Hub](https://aveshtech.in/projects/robotics-rovers-arms/) · [Arduino Robotics & Servo Projects Guide](https://aveshtech.in/guides/best-arduino-robotics-servo-projects-india/) · [DIY Robotics & Drone Kits Guide](https://aveshtech.in/guides/best-diy-robotics-drone-kits-india/)

---

## License

MIT License. See [LICENSE](./LICENSE).
