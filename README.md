# HOLO Ring X1 (In Progress)

A smart finger ring prototype designed for palm projection, voice control, gesture detection and Bluetooth phone connectivity.

## Status
- Done: planning, development roadmap, firmware code
- In progress: EasyEDA schematic
- Next: PCB arc shaping, Fusion 360 ring body, DRC checks, PCB order

The features above are design goals, not yet a finished device.

## Build Plan
- Phase 1: development boards in a wristband form for firmware testing
- Phase 2: bare chips on a custom arc-shaped flex PCB in ring form

## Planned Hardware
| Part | Component |
|---|---|
| MCU | Nordic nRF52840 |
| IMU | TDK ICM-42688-P |
| Microphone | Knowles SPH0645LM4H-B |
| Charger | TI BQ25100 |
| LDO | TI TLV70033 |
| Battery | Grepow curved LiPo |
| Wireless charging | Würth Elektronik Qi coil |
| Audio | Tectonic bone conduction transducer |
| Projector | DLP2000 pico projector |

## Firmware
Built on the nRF Connect SDK.

## Repository Layout
```
firmware/
  CMakeLists.txt, prj.conf
  src/main.c        BLE advertising + IMU reading
  src/gesture.c/.h  threshold-based tap / shake detection
  boards/           devicetree overlay (placeholder pins)
```

## Firmware Status
This is an early skeleton, **not yet compiled or tested on hardware**. It advertises over BLE and reads the IMU to detect tap and shake. Voice control, projector control and power management are still to do. Set the real SPI pins in the overlay and check the driver options in `prj.conf` for your nRF Connect SDK version.

Build (nRF Connect SDK): `west build -b nrf52840dk_nrf52840 firmware`
