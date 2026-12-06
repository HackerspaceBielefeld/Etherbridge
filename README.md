# Etherbridge_custom

![alt text](HW-Doc/PCB_Preview.png "Etherbridge PCB")

This repository contains the code for the custom Etherbride-board. This board is base on a STM32H533CET6 MCU in a 48-pin LQFP package. 

Attached to it is a W5500 ethernet chip from Wiznet and a 93LC86 EEPROM. The external clock is provided by a 25MHz crystal oscillator. The W5500 gets its 25 MHz clock via the MCO1-pin from the MCU.

External interfaces are CAN, RS485, an UART as extra serial interface and the SWD port for programming and debugging. Also, a LED is connected to IO-pin PH1.

## Firmware update

The web page (menu "Firmware") takes the build output `Debug/Etherbridge.bin` or `Release/Etherbridge.bin`. The file is written to the unused flash bank and verified (image info, CRC-32), then the banks are swapped (option bit SWAP_BANK) and the device restarts. The new firmware must be confirmed; the page does this automatically once the device is reachable again. Without confirmation within 5 minutes, or after 3 restarts (crash, watchdog), the previous firmware is restored. Until the next update it can also be restored by hand. Details: `Inc/Ota.hpp`.

Increment `FIRMWARE_VERSION_*` in `Inc/ProjectSettings.h` for every release.

**Debug probe (ST-Link) after an update:** the probe always writes the *physical* flash sectors, the bank swap does not apply to it. If bank 2 is in use (shown on the firmware page as "banks swapped"), erase the chip and set SWAP_BANK to 0 (STM32CubeProgrammer, option bytes) before flashing, otherwise the new code lands in the unused bank.

## CAN gateway

The CAN port (FDCAN1, classic CAN, 10 kbit/s to 1 Mbit/s) is forwarded over UDP in the format of [cannelloni](https://github.com/mguentner/cannelloni). Enable it on the web page (menu "CAN") and enter the peer's IP address. On a Linux peer:

```
sudo ip link add dev vcan0 type vcan && sudo ip link set up vcan0
cannelloni -I vcan0 -R <bridge IP> -r 20000 -l 20000 -t 1000
```

`vcan0` then behaves like the CAN bus (`candump vcan0`, `cansend vcan0 123#11223344`). Acceptance filters for the direction CAN to network are set on the same page and applied without a restart (hardware filters: 28 standard, 8 extended). "Listen only" monitors a bus without acknowledging frames. Details: `Inc/CanGateway.hpp`, `Inc/Can.hpp`.

## Schematic

![alt text](HW-Doc/Etherbridge_PCB-MCU.svg "MCU Schematic")

You can find the [full schematic here.](HW-Doc/Etherbridge_PCB.pdf)

## Pinout

| MCU Pin | Signal Name | Function                      | Mode      |
| ------- | ----------- | --------                      | ----      |
| PH0     | MAIN_CLK    | HSE_IN                        |           |
|         |             |                               |           |
| PA1     | RS485_DE    | USART2_DE                     | AF7       |
| PA2     | RS485_TX    | USART2_TX                     | AF7       |
| PA3     | RS485_RX    | USART2_RX                     | AF7       |
|         |             |                               |           |
| PA4     | WZ_RST_N    | W5500 Reset Active Low        | Output    |
| PB12    | WZ_INT_N    | W5500 Int In Active Low       | Input     |
| PB10    | WZ_CS_N     | W5500 Chip Select Active Low  | Output    |
| PA5     | WZ_SCK      | SPI1_CLK                      | AF5       |
| PA6     | WZ_MISO     | SPI1_MISO                     | AF5       |
| PA7     | WZ_MOSI     | SPI1_MOSI                     | AF5       |
| PA8     | WZ_CLK      | MCO1 W5500 Main Clock (25MHz) | AF0       |
|         |             |                               |           |
| PB15    | EEP_CS      | 93LC86 Chip Select            | Output    |
| PB1     | EEP_SCK     | SPI3_SCK                      | AF4       |
| PB0     | EEP_MISO    | SPI3_MISO                     | AF5       |
| PB2     | EEP_MOSI    | SPI3_MOSI                     | AF7       |
| PB13    | EEP_ORG     | MemOrg: low: x8; high: x16    | Output    |
| PB14    | EEP_PE      | Program Enable                | Output    |
|         |             |                               |           |
| PA9     | SER_TX      | USART1_TX                     | AF7       |
| PA10    | SER_RX      | USART1_RX                     | AF7       |
|         |             |                               |           |
| PA11    | CAN_RX      | FDCAN1_RX                     | AF9       |
| PA12    | CAN_TX      | FDCAN1_TX                     | AF9       |
|         |             |                               |           |
| PA13    | SWDIO       | Serial Wire Debug I/O         | AF0       |
| PA14    | SWCLK       | Serial Wire Debug CLK         | AF0       |
| PB3     | SWO         | Serial Wire  Debug Data Out   | AF0       |
|         |             |                               |           |
| PH1     | LED         | Spare Pin with LED            | Output    |
|         |             |                               |           |
| PA0     | IO_PA0      | Spare Pin                     | Analog In |
| PA15    | IO_PA15     | Spare Pin                     | Analog In |
| PB4     | IO_PB4      | Spare Pin                     | Analog In |
| PB5     | IO_PB5      | Spare Pin                     | Analog In |
| PB6     | IO_PB6      | Spare Pin                     | Analog In |
| PB7     | IO_PB7      | Spare Pin                     | Analog In |
| PB8     | IO_PB8      | Spare Pin                     | Analog In |
| PC13    | IO_PC13     | Spare Pin                     | Analog In |
| PC14    | IO_PC14     | Spare Pin                     | Analog In |
| PC15    | IO_PC15     | Spare Pin                     | Analog In |





