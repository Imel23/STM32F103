# STM32F103 Bare-Metal Portfolio

A collection of bare-metal STM32F103C8T6 ("Blue Pill") exercises, built
from scratch without HAL, CubeMX, or vendor headers — direct register
access only, cross-referenced against the RM0008 reference manual.

Each subdirectory is a standalone project with its own `Makefile`,
linker script, and startup code.

## Toolchain

- `arm-none-eabi-gcc`
- `st-flash` (or OpenOCD) for flashing over ST-Link V2
- `openocd` for debugging

## Projects

| Project | Description |
|---|---|
| [hello_world](hello_world/) | PC13 LED blink — clock enable, GPIO CRH configuration, BSRR toggling |

## Building a project

```sh
cd <project>
make          # build
make flash    # flash to the board
make debug    # start a GDB server via OpenOCD
```
