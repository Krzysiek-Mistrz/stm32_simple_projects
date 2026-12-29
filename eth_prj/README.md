# eth_prj

STM32F407VET6 + Waveshare LAN8720 over RMII, lwIP w/o RTOS. The board gets a static ip, answers ping and echoes framed udp packets on port 7, w/ [embedkit](https://github.com/Krzysiek-Mistrz/embedkit) doing the framing.

![setup](docs/img/setup.jpg)

**Status:** verified on hardware -> ping and framed echo, 100 Mbit full duplex.

![terminal](docs/img/terminal.png)

## How it works

```
eth_echo.py <-udp-> LAN8720 <-RMII-> ETH & lwIP <-> transport_udp <-> frame_parser -> on_frame
```

- `Core/Src/main.c`: finds the phy over MDIO, watches the link, feeds the parser
- `Core/Src/transport_udp.c`: udp as an embedkit `transport_t` -> packets go into a ringbuf, we read them as bytes
- frame on the wire: `0x7E | len | payload | crc8`, bad frames get no answer
- CubeMX leaves `ethernet_link_check_state` empty 4 a custom phy, so `link_poll` does that job
- CubeMX didnt generate `HAL_ETH_MspInit`, it lives in the `USER CODE 1` block of `stm32f4xx_hal_msp.c`

## Wiring

| LAN8720 | STM32 |
|---|---|
| 3V3 | 3V3 |
| GND | GND |
| NINT/RETCLK | PA1 |
| MDIO | PA2 |
| CRS | PA7 |
| MDC | PC1 |
| RX0 | PC4 |
| RX1 | PC5 |
| TX-EN | PB11 |
| TX0 | PB12 |
| TX1 | PB13 |

Keep the wires short, RMII runs at 50 MHz. The 50 MHz clock comes 4m the module on NINT/RETCLK.

## Build & flash

Needs `arm-none-eabi-gcc`, CMake 3.22+ and Ninja. embedkit is a submodule in the repo root:

```sh
git submodule update --init
cd eth_prj
cmake --preset Debug
cmake --build --preset Debug
```

DFU: BT0 2 3V3, replug usb, flash, remove BT0, press RST.

```sh
STM32_Programmer_CLI -c port=usb1 -w build/Debug/eth_prj.elf -v
```

## Testing

Cable 4m the module straight 2 the pc. Give the wired port an address once, here its `eno1`:

```sh
nmcli con add type ethernet ifname eno1 con-name stm ipv4.method manual ipv4.addresses 192.168.50.1/24 ipv6.method disabled
nmcli con up stm
```

```sh
ping -c 3 192.168.50.10
python3 eth_echo.py
```

Cleanup: `nmcli con delete stm`.

## When it doesnt work

| Symptom | Check |
|---|---|
| `ip route get 192.168.50.10` doesnt say `dev eno1` | the wired port has no address, run `nmcli con up stm` |
| `ip link show eno1` says `NO-CARRIER` | cable, module power |
| stuck in `Error_Handler` inside `HAL_ETH_Init` | no 50 MHz on PA1 -> NINT/RETCLK wire |
| stuck in `Error_Handler` after `phy_find` | MDIO & MDC wires |
| link up, no ping | TX-EN, TX0, TX1, CRS, RX0, RX1 wires |
