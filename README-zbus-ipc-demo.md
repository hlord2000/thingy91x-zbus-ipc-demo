# Thingy:91 X zbus IPC demo

This branch demonstrates a two-SoC Thingy:91 X firmware setup where:

- the nRF9151 Asset Tracker application publishes a zbus request channel,
- the nRF5340 keeps running `nrf/applications/connectivity_bridge`,
- the connectivity bridge reserves UART1 for a COBS-framed `ipc_service` serial backend,
- zbus proxy-agent mirrors the request/response channels across the UART link.

The external module changes are packaged for `west patch`.

## Fetch and patch

```bash
west init -m https://github.com/hlord2000/thingy91x-zbus-ipc-demo thingy91x-zbus-ipc-demo-workspace
cd thingy91x-zbus-ipc-demo-workspace
west update
west patch apply -sm project
```

`west patch apply` applies:

- Zephyr zbus proxy-agent patches from PR 96086.
- Zephyr zbus proxy-agent follow-up patches from PR 106172.
- Zephyr serial `ipc_service` backend patches from PR 107464.
- A small demo patch that lets the proxy-agent IPC endpoint bind asynchronously.
- An `nrf` patch that adds the responder to `connectivity_bridge`.

## Build

```bash
west build -p always -b thingy91x/nrf9151/ns project/app -d build/thingy91x_zbus_hello
west build -p always -b thingy91x/nrf5340/cpuapp nrf/applications/connectivity_bridge -d build/thingy91x_connectivity_bridge_zbus
```

## Flash

Flash the nRF5340 connectivity bridge when the physical switch is set to the nRF5340:

```bash
west flash --recover -d build/thingy91x_connectivity_bridge_zbus
```

The nRF9151 application can be programmed through the Thingy USB MCUboot bridge exposed by the nRF5340 firmware:

```bash
nrfutil device program \
  --serial-number THINGY91X_8C78CA1E615 \
  --firmware build/thingy91x_zbus_hello/dfu_application.zip \
  --options target=nRF91,mcu_end_state=NRFDL_MCU_STATE_APPLICATION
```

## Expected serial output

Open the first Thingy CDC port at 115200 baud. The nRF9151 should periodically log:

```text
nRF9151 sent zbus IPC request N: hello from nRF9151
nRF9151 received zbus IPC response N: hello from nRF5340
```
