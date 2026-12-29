# can_prj

STM32F407VET6 + Waveshare SN65HVD230 over CAN. The pc sends a framed msg, the board parses it & sends it back, w/ [embedkit](https://github.com/Krzysiek-Mistrz/embedkit) doing the framing.

![setup](docs/img/setup.jpg)

**Status:** verified on hardware -> 300/300 echo ok w/ Waveshare USB-CAN-A.

![terminal](docs/img/terminal.png)

## How it works

```
can_echo.py <-usb-> USB-CAN-A <-CAN-> SN65HVD230 <-> CAN1 RX irq -> ringbuf -> frame_parser -> on_frame
```

- `Core/Src/transport_can.c`: CAN as an embedkit `transport_t`, long msgs r split into 8 B CAN frames
- `Core/Src/main.c`: feeds the parser & echoes good frames
- frame: `0x7E | len | payload | crc8`
- CAN1 500 kbit/s, ids: pc -> board `0x123`, board -> pc `0x321`

## Wiring

| SN65HVD230 | goes to |
|---|---|
| 3V3 | 3V3 |
| GND | GND, common w/ the adapter |
| CAN TX | PB9 |
| CAN RX | PB8 |
| CANH | CANH of USB-CAN-A |
| CANL | CANL of USB-CAN-A |

TX & RX r not crossed like uart. We use PB8 / PB9 cause PA11 / PA12 r wired 2 the usb socket. The 120 Ω switch on the adapter is ON.

## Build & flash

Needs `arm-none-eabi-gcc`, CMake 3.22+ and Ninja. embedkit is a submodule in the repo root:

```sh
git submodule update --init
cd can_prj
cmake --preset Debug
cmake --build --preset Debug
```

DFU: BT0 2 3V3, replug usb, flash, remove BT0, press RST.

```sh
STM32_Programmer_CLI -c port=usb1 -w build/Debug/can_prj.elf -v
```

## Testing

The adapter is a CH340 serial port w/ its own protocol, not SocketCAN. Needs `pyserial`.

```sh
python3 can_echo.py /dev/ttyUSB0
```

## If theres no echo

- CANH / CANL swapped, no common GND or no 120 Ω
- CAN TX / CAN RX swapped
- breakpoint in `HAL_CAN_RxFifo0MsgPendingCallback`, no hit -> bitrate or wiring
- `LEC` field of `hcan1.Instance->ESR`: 3 = nobody acks us, 5 = transceiver doesnt drive the bus
