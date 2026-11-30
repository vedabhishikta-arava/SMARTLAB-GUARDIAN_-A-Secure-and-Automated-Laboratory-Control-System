
# 🔐 SmartLab Guardian-Secure and Automated Laboratory Control System


**An ARM7 Embedded C project for secure laboratory access, scheduled
equipment control, IR-based operation and interrupt-driven emergency
handling.**

![LPC2148](https://img.shields.io/badge/MCU-LPC2148%20ARM7-123B66?style=for-the-badge)
![Embedded
C](https://img.shields.io/badge/Language-Embedded%20C-0B7285?style=for-the-badge)
![Keil](https://img.shields.io/badge/IDE-Keil%20µVision-5C3D99?style=for-the-badge)
![Status](https://img.shields.io/badge/Project-Embedded%20Systems-16865B?style=for-the-badge)


------------------------------------------------------------------------
## 📑 Table of Contents

1. [Project at a glance](#-project-at-a-glance)
2. [Project Objectives](#-project-objectives)
3. [Key features](#-key-features)
4. [Hardware connection diagram](#-hardware-connection-diagram)
   - [GPIO pin map](#-gpio-pin-map)
5. [Working Priniciple](#-working-principle)
6. [System workflow](#-system-workflow)
7. [IR remote command mapping](#-ir-remote-command-mapping)
8. [External interrupt mapping](#-external-interrupt-mapping)
9. [Hardware requirements](#-hardware-requirements)
10. [Software requirements](#-software-requirements)
11. [Source-code organization](#-source-code-organization)
12. [Build and flash](#-build-and-flash)
13. [Future Enhancements](#-Future-Enhancements)
14. [Project summary](#-project-summary)

---
## ✨ Project at a glance

SmartLab Guardian is built around the **LPC2148 ARM7 microcontroller**.
It combines keypad-based password authentication, Real-Time Clock (RTC)
scheduling, infrared remote control, LCD status display and two
external-interrupt inputs.

The system checks whether a user is authorized and whether the
laboratory is within its configured operating period. During permitted
hours, an IR TV remote can control two output indicators. An emergency
switch invokes the emergency handling routine, while a separate switch
opens the menu for RTC and laboratory-time editing.


## 🎯 Project Objectives

- Develop a secure laboratory access system using keypad-based password authentication.
- Implement independent control of two electrical devices through an LPC2148 ARM7 microcontroller.
- Integrate IR remote control using RC5 protocol for wireless device operation.
- Utilize the Real-Time Clock (RTC) to monitor laboratory timings and restrict device operation based on configured time boundaries.
- Implement external interrupts for menu operations and emergency handling.
- Provide real-time feedback through an LCD by displaying date, time, access messages and device status.
- Incorporate a buzzer for emergency alerts and warning indications.
- Develop a modular Embedded C application using GPIO, timers, interrupts and peripheral interfacing.

## 🧩 Key features

  
  🔑 Keypad authentication :           Accepts a numeric password; entered
                                      digits are masked on the LCD

  🕒 RTC scheduling   :                Checks the current time against
                                      configured laboratory start/end
                                      hours

  📺 IR remote control    :            Receives RC5 remote commands
                                      through the TSOP1738 receiver

  💡 Two output channels    :          Controls Device 1 and Device 2
                                      indicators independently

  🚨 Emergency interrupt    :          Switches both controlled outputs
                                      OFF and activates the buzzer
                                      warning

  ⚙️ RTC/menu interrupt      :         Opens the menu to edit RTC and
                                      laboratory timings
                                      
  🖥️ LCD feedback : Displays time, date, weekday, access messages and device status
 

------------------------------------------------------------------------

## 🔌 Hardware connection diagram

The diagram below is based on the pin assignments in the project
source/header files. 

![SmartLab Guardian hardware
connections](assets/smartlab-hardware-connections.png)

### GPIO pin map

| Peripheral / signal | LPC2148 connection | Source definition |
|---|---|---|
| LCD D0–D7 | P0.8–P0.15 | `LCD_DATA = 8` |
| LCD RS | P0.16 | `LCD_RS = 16` |
| LCD EN | P0.17 | `LCD_EN = 17` |
| LCD RW | P0.18 | `LCD_RW = 18` |
| Keypad rows R0–R3 | P1.16–P1.19 | `ROW0` – `ROW3` |
| Keypad columns C0–C3 | P1.20–P1.23 | `COL0` – `COL3` |
| Device 1 / LED1 | P0.5 | `D1_LED = 5` |
| Device 2 / LED2 | P0.6 | `D2_LED = 6` |
| Buzzer | P0.25 | `BUZZ = 25` |
| RTC/menu switch | P0.1 / EINT0 | `EINT0_PIN_0_1` |
| Emergency switch | P0.3 / EINT1 | `EINT1_PIN_0_3` |

------------------------------------------------------------------------

## ⚙️ Working Principle

The LPC2148 acts as the central controller and processes inputs from the keypad, RTC, IR receiver and external switches. Based on these inputs, it controls the output indicators, LCD and buzzer.

### 1. System Initialization

When the system is powered ON, the LPC2148 initializes the required peripherals:

- 16×2 LCD
- 4×4 matrix keypad
- Internal RTC
- GPIO pins
- IR receiver
- External interrupts (EINT0 and EINT1)

The LCD displays the welcome message and prompts the user to enter the password.

### 2. Password Authentication

The user enters a four-digit password through the 4×4 matrix keypad. The entered digits are displayed in masked form on the LCD and compared with the stored password.

- **Incorrect password:** The LCD displays `PWD FAIL` and prompts the user to try again.
- **Correct password:** The LCD displays `PWD SUCCESS`, `LAB ACCESS GRANTED` and `WELCOME TO LAB`.

After successful authentication, the system proceeds to laboratory time validation.

### 3. RTC-Based Laboratory Time Validation

The LPC2148 uses its internal Real-Time Clock (RTC) to maintain and read the current time.

The current RTC hour is compared with the configured laboratory opening and closing hours.

- **Within permitted hours:** Normal device operation is allowed.
- **Outside permitted hours:** Both output indicators remain OFF, and the LCD displays the laboratory-closed status.

The system continues checking the RTC time until the configured laboratory operating period is reached.

### 4. Infrared Remote-Based Device Control

During permitted laboratory hours, the user can control two output devices using a compatible TV remote.

The TSOP1738 infrared receiver receives the transmitted signal and provides the demodulated signal to the LPC2148. The IR/RC5 decoding routine identifies the transmitted command.

The decoded command is mapped to the following operations:

| RC5 Command | Operation |
|:---:|---|
| 1 | Device 1 ON |
| 2 | Device 1 OFF |
| 3 | Device 2 ON |
| 4 | Device 2 OFF |

The two output indicators are controlled independently, and their status is reflected on the LCD.

#### RC5 Protocol and Manchester Coding

RC5 is an infrared communication protocol commonly used in television and consumer electronic remote controls. It transmits commands using a structured data frame.

A standard RC5 frame consists of **14 bits**:

- 2 start bits
- 1 toggle bit
- 5 address bits
- 6 command bits

The toggle bit changes state between successive key presses, helping the receiver distinguish a new key press from a continued or repeated press.

**Manchester Coding:**

RC5 uses Manchester (biphase) encoding to represent binary data. Each bit period is divided into two equal time intervals, with a transition occurring in the middle of every bit.

- One binary value is represented by a LOW-to-HIGH transition.
- The other binary value is represented by a HIGH-to-LOW transition.

The direction of the transition determines whether the transmitted bit is 0 or 1. The transition in the middle of each bit also helps the receiver maintain synchronization with the incoming data.

The remote transmits the encoded data using an infrared carrier signal. The TSOP1738 receiver detects the modulated infrared signal, filters the carrier and produces a demodulated digital output for the microcontroller to decode.

The decoded command value is then used by the application to perform the corresponding device operation.

### 5. RTC and Laboratory Time Editing – EINT0

The EINT0 external interrupt, connected to P0.1, is used to enter the configuration menu.

The menu provides two options:

1. **RTC Edit:** Allows the user to modify the RTC time (HH/MM/SS).
2. **Lab Time Edit:** Allows the user to configure the laboratory opening and closing times.

The interrupt service routine sets a software flag. The main application checks this flag and executes the corresponding menu operation.

### 6. Emergency Operation – EINT1

The EINT1 external interrupt, connected to P0.3, is assigned for emergency handling.

When the emergency switch is pressed:

- Both output indicators are switched OFF.
- The buzzer is activated.
- The LCD displays the emergency status message.

The interrupt service routine sets a flag, and the main application performs the emergency operation.

### 7. Continuous Monitoring

During normal operation, the LPC2148 continuously monitors the IR receiver and external interrupt requests.

This allows the system to respond to remote-control commands, RTC and laboratory time editing requests, and emergency switch activation.

Thus, SmartLab Guardian integrates access authentication, time-based laboratory control, infrared communication and interrupt-driven emergency handling into a single embedded system.

## 🔄 System workflow

``` mermaid
flowchart TD
    A([Power ON]) --> B["Initialize LCD, keypad, RTC,<br/>GPIO, IR receiver and interrupts"]
    B --> C["Prompt user for password"]
    C --> D{"Password correct?"}
    D -- No --> E["Display access denied"]
    E --> C
    D -- Yes --> F["Check RTC against<br/>laboratory operating hours"]
    F --> G{"Within permitted hours?"}
    G -- No --> H["Keep Device 1 and Device 2 OFF<br/>Display LAB CLOSED"]
    H --> F
    G -- Yes --> I["Permit normal operation"]
    I --> J["Receive and decode IR command"]
    J --> K["Update Device 1 / Device 2 state"]
    K --> I
    I -. "EINT0" .-> L["Open menu:<br/>edit RTC / lab timings"]
    L --> I
    I -. "EINT1" .-> M["Emergency handling"]
    M --> N["Switch both outputs OFF<br/>Activate buzzer and display warning"]
```

## 🎮 IR remote command mapping

The main application uses the decoded RC5 command value as follows:

The main application uses the decoded RC5 command value as follows:

| RC5 command | Action |
|---|---|
| `1` | Device 1 ON |
| `2` | Device 1 OFF |
| `3` | Device 2 ON |
| `4` | Device 2 OFF |


## ⚡ External interrupt mapping

| Interrupt | LPC2148 pin | Application role |
|---|---|---|
| EINT0 | P0.1 | Opens the menu for RTC and laboratory timing edits |
| EINT1 | P0.3 | Emergency handling: turns both controlled outputs OFF and activates the buzzer |

  -----------------------------------------------------------------------

The ISR routines set flags. The main application checks those flags and
performs the corresponding menu or emergency operation.

------------------------------------------------------------------------

## 🧰 Hardware requirements

-   LPC2148 ARM7 development board
-   16×2 LCD
-   4×4 matrix keypad
-   RTC (on-chip LPC2148 peripheral)
-   TSOP1738 IR receiver
-   Compatible TV remote
-   Two LEDs with suitable current-limiting resistors (used as device
    indicators)
-   Buzzer
-   Two switches for EINT0 and EINT1
-   Suitable regulated power supply and common ground

## 💻 Software requirements

-   Embedded C
-   Keil µVision
-   Flash Magic (for programming the target board)

## 🗂️ Source-code organization

The following modules were used during project development. Keep the
names in this table aligned with the filenames in your repository.

| File / module | Responsibility |
|---|---|
| `main.c` | Initialization, authentication flow, time check, IR command handling and main loop |
| `lcd.c`, `lcd.h` | LCD initialization and character/string/numeric display routines |
| `lcd_defines.h` | LCD command and pin definitions |
| `kpm.c`, `kpm.h` | Keypad initialization, row/column scanning and numeric input |
| `kpm_defines.h` | Keypad row and column pin definitions |
| `password.c`, `password.h` | Password entry through keypad |
| `password_test.c` | Password comparison / validation test logic, if included |
| `rtc.c`, `rtc.h` | RTC initialization, read, set and display functions |
| `rtc_defines.h` | RTC control and prescaler definitions |
| `time_edit.c`, `time_edit.h` | RTC editing, lab start/end time editing and time-boundary check |
| `interrupts0and1.c`, `interrupts0and1.h` | EINT0/EINT1 setup and interrupt service routines |
| `delay.c`, `delay.h` | Software delay routines |
| `defines.h`, `types.h` | Register bit-manipulation macros and common data types |
| `tsop.c` | IR receiver input and RC5 frame decoding |

------------------------------------------------------------------------

## 🛠️ Build and flash

1.  Open the project in **Keil µVision**.
2.  Add the required `.c` source files to the target and make sure the
    header files are available in the include path.
3.  Select the LPC2148 target and verify the clock, startup code and
    project configuration for the board.
4.  Build the project.
5.  Resolve build errors and review compiler warnings.
6.  Generate the HEX output file.
7.  Connect the LPC2148 board and use **Flash Magic** to program the HEX
    file.
8.  Reset the board and test each function individually:
    -   keypad password entry
    -   RTC display and time editing
    -   laboratory time-window check
    -   RC5 remote commands
    -   EINT0 menu operation
    -   EINT1 emergency operation and buzzer

------------------------------------------------------------------------
## 🚀 Future Enhancements

- Add RFID-based authentication for an additional layer of access control.
- Integrate GSM or Wi-Fi communication for remote monitoring and notifications.
- Maintain access logs with date and time details for tracking laboratory entry.
- Introduce multiple user passwords with different access permissions.
- Add battery backup to maintain RTC operation during power interruptions.
- Develop a PC-based monitoring interface to view laboratory status and control connected devices.
- Incorporate sensor-based monitoring for laboratory safety and environmental conditions.


------------------------------------------------------------------------

## 📌 Project summary

SmartLab Guardian demonstrates the integration of **Embedded C, GPIO
interfacing, keypad scanning, LCD control, RTC programming, IR/RC5
decoding, software timing and external interrupts** on the LPC2148 ARM7
microcontroller.

---
**Built with Embedded C · LPC2148 ARM7 · Keil µVision**
---
