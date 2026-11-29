<img src="assets/icon.svg" width="64" height="64" alt="">

# Clover

Clover is an ESP-IDF starter for a Muse gadget. It uses the Muse SDK for Bluetooth pairing and Wi-Fi connectivity and adds one command, `clover.uptime`, that reports seconds since boot. You can build it before choosing hardware.

The default board is the **ESP32-C5-DevKitC-1 with 8 MB flash and 8 MB quad PSRAM**. Its onboard RGB LED and BOOT button handle setup. If you choose another board, match its chip, memory, pin configuration and partition table to the [SDK board profile](https://github.com/facebookincubator/muse-gadget-sdk/blob/947151491f4d4b1e1a35e60f3ba437fab024c061/esp32/devices/README.md) before flashing.

## Build

From the project root, fetch the pinned SDK.

```sh
git submodule update --init --recursive
```

Install **ESP-IDF v6.0.3** once. Follow Espressif’s [macOS and Linux prerequisites](https://docs.espressif.com/projects/esp-idf/en/v6.0.3/esp32c5/get-started/linux-macos-setup.html), then run the following commands if you need a new installation.

```sh
mkdir -p ~/esp
git clone --branch v6.0.3 --depth 1 --recursive --shallow-submodules \
  https://github.com/espressif/esp-idf.git ~/esp/esp-idf-v6.0.3
~/esp/esp-idf-v6.0.3/install.sh esp32c5
```

Activate ESP-IDF in each build shell and compile from the Clover project root.

```sh
. ~/esp/esp-idf-v6.0.3/export.sh
idf.py build
```

The application image is `build/muse-gadget-clover.bin`. A build without an SDK token is expected to warn. Provision the token when you have a board.

## Flash and pair

1. Connect the C5 with a USB data cable. Identify its serial port with `python -m serial.tools.list_ports -v` in the activated shell.
2. Run `idf.py -p PORT flash monitor`, replacing `PORT` with the board’s serial port. This writes the bootloader, partition table and application together.
3. Get your token from [Muse SDK tokens](https://gadgets.muse.ai/settings/sdk-tokens). In the board’s serial monitor, enter `>sdk_token=YOUR_TOKEN` on one line, including the leading `>`, and press Enter. The board replies `@sdk_token ok`, saves the token and restarts. Press **Ctrl+]** to exit the monitor.
4. In the Muse app, enable **Settings → Devices → Developer mode**, then select **Add Device** and choose `MuseGadget-XXXXXX`. Follow the Wi-Fi setup prompts and briefly press **BOOT** when the LED pulses blue. Solid green means connected.
5. Ask Muse **“How many seconds has Clover been running? Use clover.uptime.”** The command returns an `uptime_seconds` value such as `42`. Ask again a few seconds later to see it increase.

## Make it yours

Edit [clover_commands.inc](components/clover/include/clover_commands.inc) to register and handle your next command. Return `false` for names your component does not handle so the SDK can dispatch its built-in commands. The SDK describes the hook and reply format in its [product integration guide](vendor/muse-gadget-sdk/esp32/docs/product-integration.md).

[sdkconfig.clover](sdkconfig.clover) sets the Clover model identity and selects the SDK’s partition table and public development signing key. ESP-IDF caches resolved settings in `build/sdkconfig`. After editing defaults, use a fresh build directory, for example `idf.py -B build-fresh build`.
