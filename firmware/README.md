# GIPS-16 firmware

ESP-IDF 6.1.1 project for ESP32-C5. The SDK version is pinned in
`main/idf_component.yml`.



## Build, flash and debug in VS Code

1. Assuming that you already have VS Code install
2. Install the Espressif ESP-IDF extension.
3. Open this `firmware/` folder in VS Code.
4. Configure the extension to use ESP-IDF 6.1.1 and select target
   `esp32c5` if prompted.
5. Connect the board with a USB data cable and select its USB Serial/JTAG
   COM port for **Flash** and **Monitor**.
6. For **Debug**, use OpenOCD config `board/esp32c5-builtin.cfg`.
7. Use the extension's **Build**, **Flash**, **Monitor** and **Debug** actions.

The board uses its built-in USB Serial/JTAG interface. The same USB
connection carries firmware updates, JTAG debugging and the CLI. No separate
UART or JTAG adapter is needed.



## CLI commands

Open **Monitor** in the ESP-IDF extension after flashing, then use:

| Command | Action |
| --- | --- |
| `help` | List commands |
| `wifi` | Scan and list 2.4 GHz and 5 GHz networks |
| `dsp` | Request the next display column |
| `dsp off` | Clear the display request |
| `rtc` | Read the RTC time |
| `rtc set YYYY-MM-DD HH:MM:SS` | Set the RTC time |
