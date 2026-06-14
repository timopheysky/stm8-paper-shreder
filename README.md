# stm8-paper-shredder

Firmware for a paper shredder based on the STM8S103F3 microcontroller.

## Hardware

- MCU: STM8S103F3P6 (2 MHz HSI)
- Compiler: Cosmic C (`+model-large-small +c99 +Osize +Wall`)
- IDE: [Embedded IDE (EIDE)](https://github.com/github0null/eide) for VS Code

### Pinout

| Pin | Function |
|-----|----------|
| PB4 | Paper sensor (photodetector, HIGH = paper present) |
| PB5 | Door sensor (HIGH = open) |
| PD3 | Motor current ADC (AIN4) |
| PD2 | Button ADC ladder (AIN3) |
| PD6 | Bin-full sensor (LOW = full) |
| PA1 | Motor relay (direction) |
| PA2 | Motor triac (on/off, open-drain) |
| PA3 | Power LED |
| PC3 | Safety touch LED |
| PC4 | Jam LED |
| PC5 | Overheat LED |
| PC6 | Bin-full LED |
| PC7 | Door-open LED |

### Button ADC ladder

| Button | ADC DRH (8-bit, left-aligned, 5 V) |
|--------|--------------------------------------|
| None   | 255 |
| Reverse | 127 |
| Power  | 0 |

## Firmware

### State machine

```
POWER_OFF ──[POWER]──► FORWARD_TIMED ──[TIMER]──► IDLE
                                │                    │
                             [POWER]              [PAPER_IN]
                                │                    │
                           POWER_OFF          SHREDDING ──[PAPER_OUT]──► FORWARD_TIMED
                                                   │
                                               [POWER]
                                                   │
                                              POWER_OFF

Any active state ──[DOOR_OPEN]──► DOOR_OPEN ──[DOOR_CLOSED]──► IDLE
Any active state ──[BIN_FULL]──► BIN_FULL ──[BIN_CLEAR]──► IDLE
FORWARD_TIMED / SHREDDING ──[OVERHEAT]──► OVERHEAT ──[POWER]──► POWER_OFF
```

### Event priority in `fsm_tick()`

1. **Overheat** — motor current drops below threshold 500 ms after start
2. **Door** — door open/close
3. **Bin full** — bin sensor active LOW
4. **Timer** — forward runout timer
5. **Paper** — photodetector

### Dependencies

The STM8S Standard Peripheral Library (SPL) is required but not included in this repository.
Download it from [ST.com](https://www.st.com) and place it in `Drivers/STM8S_StdPeriph_Driver/`.

## License

[MIT](LICENSE)
