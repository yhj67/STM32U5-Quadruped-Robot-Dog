# STM32U5 Intelligent Quadruped Robot Dog

Offline voice control × four-servo coordination × embedded control

A quadruped robot dog built on the STM32U575RIT6. An offline ASRPRO voice module recognizes Chinese commands and sends them over UART to the STM32, which drives four SG90 servos with timer PWM to perform each action.

> Course team project (2026-09-24, built in 3 days), Group 4.
> My role (Yang Haojie): software development and UART communication.

## What it does

- 7 demonstrable actions: stand, sit, lie down, walk forward, handshake, shake, and more
- 8 offline voice commands (ASRPRO, USART3, 115200 8N1): 站立 / 坐下 / 趴下 / 前进 / 握手 / 抖动 / 开灯 / 关灯
- Diagonal-leg gait: legs 1/3 and 2/4 swing alternately, 5 cycles per "forward" command
- Mirrored servos: legs 2 and 4 are mounted reversed, corrected in code with `180 - Angle`

## Hardware

| Part | Details |
|---|---|
| MCU | STM32U575RIT6, Cortex-M33 @ 160 MHz, 2 MB Flash / 786 KB SRAM |
| Servos | SG90 × 4, 180°, 50 Hz PWM (TIM3 CH1/CH2: PC6/PC7, TIM15 CH1/CH2: PB14/PB15) |
| Voice | ASRPRO v2.0 offline recognition, UART output, 8 custom command words |
| Debug UART | USART1 (PA9/PA10), 115200 8N1 |
| Voice UART | USART3 (PA5/PA7), 115200 8N1 |

PWM: 20 ms period; 0.5 ms = 0°, 1.5 ms = 90° (standing), 2.5 ms = 180°.
Timer: 160 MHz clock, prescaler 160-1 → 1 MHz count, period 20000, compare 500–2500.

## Software

```
dog1.ioc              STM32CubeMX 6.8.1 project
Core/Src/main.c       Main loop: UART IDLE framing + strcmp dispatch + Dog_* actions
Core/Src/Servo.c      Servo PWM angle control
Core/Inc/PetAction.*  Extended action library (not yet integrated into the Keil build)
MDK-ARM/dog1.uvprojx  Keil MDK-ARM V5.32 project
```

Flow: voice → ASRPRO recognition → USART3 → STM32 parsing → PWM output → servo action, with buzzer feedback. Reception uses interrupts plus UART IDLE-line framing.

## Build & run

1. Install STM32CubeMX 6.8.1, STM32Cube FW_U5 V1.2.0, Keil MDK-ARM V5.32.
2. Open `MDK-ARM/dog1.uvprojx` in Keil, build, and flash via ST-Link.
3. Wire the four SG90 servos and the ASRPRO module per the pin table; test each servo individually first.
4. Say "站立" or "前进", or watch debug output on USART1 (115200).

Verified: 0 compile errors, 30.31 KB ROM / 4.14 KB RAM, 7/7 actions pass, all 8 voice commands match.

## Known limitations (honest post-mortem)

1. Blocking actions: `HAL_Delay()` means new voice commands cannot interrupt a running action.
2. The extended `PetAction.c` library is not yet part of the Keil build.
3. 61 compiler warnings remain (encoding, missing `string.h`, pointer casts).
4. No IMU: motion is open-loop, no self-balancing.
5. Simple protocol: raw `strcmp` on strings, no frame header, checksum, or command IDs.
6. Servos and MCU share one supply; wiring reliability is a risk.

Next steps: non-blocking state-machine scheduling, MPU6050 attitude feedback, framed protocol with checksum, separate servo power, bus servos.

## License

Original code: MIT (see `LICENSE`). STM32 HAL files remain under STMicroelectronics' license.
