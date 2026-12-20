# Laboratory Activity 9: ESP32 Wi-Fi Manager (Individual)

**Student name:** [ENTER YOUR NAME]  
**Assigned number:** [ENTER YOUR NUMBER, e.g. 07]  
**Required setup AP SSID:** `BCA188-ESP32-XX` (replace XX with your assigned number)  
**Board actually tested:** [ESP32 DevKit V1 / ESP32-S3]  
**Programming software:** [Arduino IDE / VS Code PlatformIO]

> IMPORTANT: The values in the observations table and the screenshots must come from your own actual ESP32 testing. Do not submit the expected behavior as a claimed test result.

## 1. Objectives / what you'll learn

1. Set up tzapu's WiFiManager on one ESP32.
2. Open the on-board captive Wi-Fi setup portal at `192.168.4.1`.
3. Save 2.4 GHz Wi-Fi credentials on the board and automatically reconnect on restart.
4. Connect the same flashed firmware to a **different** Wi-Fi network without reprogramming.
5. Practice wrong-password recovery, BOOT-button reset, and changing the configuration AP name.

## 2. Hardware and software (matching the lab handout)

| Quantity | Material | Notes |
| --- | --- | --- |
| 1 | ESP32 board | ESP32 DevKit V1 recommended; ESP32-S3 alternative |
| 1 | USB **data** cable | Match your board's USB connector; charging-only cable won't upload |
| 1 | Computer | With Arduino IDE (handout) or VS Code + PlatformIO (included alternative) |
| 1 | Phone | To open the configuration portal and to create a hotspot |
| 2 | 2.4 GHz Wi-Fi networks | Home router and phone hotspot are examples |
| - | `WiFiManager` by **tzapu** | Version 2.0.17 used here |

No external sensor, resistor, relay, breadboard, or jumper wiring is needed.

![Detailed lab wiring and Wi-Fi flow](docs/CIRCUIT_DIAGRAM.png)

The only physical cable connects **computer USB** to **ESP32 USB**. The ESP32's on-board **BOOT (GPIO0) button** is pressed, not wired externally. ESP32 ↔ phone/router communication is over Wi-Fi, not electrical wires.

## 3. Required code settings

The code is in `src/main.cpp` (PlatformIO) and `Arduino_IDE/Lab9_WiFiManager/Lab9_WiFiManager.ino` (Arduino IDE).

**Before uploading, change the SSID to your assigned number:**

```cpp
const char *PORTAL_AP_NAME = "BCA188-ESP32-XX";  // e.g. BCA188-ESP32-07
```

**The handout specifically requires the following line before `wm.autoConnect(...)` in setup:**

```cpp
wm.setConfigPortalTimeout(180);
```

Our program also restarts the ESP32 when `autoConnect(...)` returns `false` after failure/timeout. This explicitly implements the handout's three-minute restart behavior. WiFiManager saves the selected Wi-Fi network on the ESP32; **your Wi-Fi password is never placed in this source file**.

## 4A. Run with PlatformIO in VS Code (recommended for your setup)

1. Extract the ZIP, then open the **`Lab9_ESP32_WiFi_Manager`** folder in VS Code using **File > Open Folder**. Open the folder containing `platformio.ini`, **not** only the `src` folder.
2. Make sure the **PlatformIO IDE** extension is installed and initialized.
3. Connect one ESP32 DevKit V1 to the computer using a USB data cable.
4. In VS Code, edit `src/main.cpp`: change `BCA188-ESP32-XX` to your actual assigned number.
5. Open PowerShell or VS Code Terminal in this project folder, run:

   ```powershell
   pio device list
   pio run -e esp32dev
   pio run -e esp32dev -t upload --upload-port COM3
   pio device monitor -p COM3 -b 115200
   ```

   Replace **COM3** with the USB COM port reported for your DevKit (it may be COM4, COM5, etc.). Close the Serial Monitor before uploading again (Ctrl+C).

6. To use an ESP32-S3 **instead**, connect its USB serial port and use:

   ```powershell
   pio run -e esp32s3
   pio run -e esp32s3 -t upload --upload-port COM6
   pio device monitor -p COM6 -b 115200
   ```

   `COM6` is only an example matching an observed CH343 USB serial adapter; use `pio device list` to verify your actual port. If your S3 model is not compatible with the generic `esp32-s3-devkitc-1` board definition, use the actual S3 board ID instead. Some S3 boards use native USB-CDC and require separate USB mode settings.

7. If the monitor is blank, press the physical **EN/RST** button once. If serial output is still absent on an S3 native USB connection, check its Arduino USB CDC settings; on a CH343/CP210x USB-to-UART connection, use that COM port.

**Do not run `pio test`:** the screenshot assigns hands-on Wi-Fi practice tasks, not a PlatformIO unit-test requirement.

## 4B. Run with Arduino IDE (the exact tool named in your lab handout)

1. Install the Arduino IDE and ESP32 board support: **Tools > Board > Boards Manager**, search **`esp32` by Espressif Systems**, and install it.
2. Use **Sketch > Include Library > Manage Libraries** to install **`WiFiManager` by tzapu**, version 2.0.17 if offered.
3. Open `Arduino_IDE/Lab9_WiFiManager/Lab9_WiFiManager.ino`.
4. Change `BCA188-ESP32-XX` to your assigned AP SSID in the sketch.
5. For ESP32 DevKit V1 choose **Tools > Board > esp32 > ESP32 Dev Module**. For an S3 choose its correct **ESP32S3 Dev Module** or exact S3 board.
6. Set **Tools > Port** to your board's COM port, click **Upload**, and open **Serial Monitor** at **115200 baud**.
7. If the port is unavailable, close any other serial monitor or terminal that has it open.

**Use one method, not both at the same time.** Both source files implement the same program. When changing the AP name, edit the source for whichever development tool you actually upload with.

## 5. First run: connect your ESP32 to your home Wi-Fi

1. After uploading, open the Serial Monitor at **115200**. The board first tries remembered Wi-Fi settings; on a brand-new/cleared board it opens the setup portal.
2. On your phone, open **Wi-Fi settings**, and join the temporary ESP32 network named **`BCA188-ESP32-[YOUR NUMBER]`**. This is initially an open temporary setup network (it has no Wi-Fi password).
3. Your phone may say **Connected without internet**. Stay connected to the ESP32 network; turn off phone mobile data temporarily if captive portal routing switches networks.
4. Open a browser and enter **`http://192.168.4.1`**. (Use `http`, not `https`.)
5. Tap **Configure WiFi** or **WiFi**, select your home **2.4 GHz** network, enter the correct password, and save.
6. On success, the ESP32 leaves its setup AP and joins your router. The Serial Monitor prints `=== WIFI CONNECTED ===`, your network name and the **IP address assigned by the router** (typically `192.168.x.x`, not necessarily `192.168.4.1`).
7. Take the two screenshots required for submission: **(a)** your phone showing the ESP32 setup page and **(b)** the Serial Monitor showing the successful connection and real assigned IP address.

If the board was previously configured, its setup AP will **not** necessarily appear: it first reconnects to stored Wi-Fi. To reopen it, use the 3-second BOOT reset described below (while already connected).

## 6. Practice tasks (complete all 4, in handout order)

### Task 1 — Wrong password

1. With the setup portal visible, select a 2.4 GHz network but enter an **incorrect** password.
2. Observe the Wi-Fi connection failure in the Serial Monitor / portal.
3. The portal has a **180-second timeout**. If connection is not completed, the program restarts the board and attempts setup again. Timeout timing can vary with Wi-Fi scan/connect time.
4. Record what actually happened. Reconnect to the portal and enter the correct password when ready.

> If already connected when starting Task 1: hold BOOT for 3 seconds, release, and reopen the portal first. This erases saved Wi-Fi credentials.

### Task 2 — Reset settings using BOOT button

1. While the ESP32 is **running and already connected**, press and hold the physical **BOOT** button for **at least 3 seconds**.
2. Release it. The code calls `wm.resetSettings()`, erases saved Wi-Fi credentials, then restarts.
3. The ESP32 can no longer connect automatically with its cleared credentials, so it shows its temporary `BCA188-ESP32-XX` network again.
4. Record the Serial Monitor reset message and what appeared in your phone's Wi-Fi list.

**Important:** BOOT reset detection runs after `autoConnect` has finished. If you are in the still-blocking setup portal, BOOT detection will not run until the portal returns; complete setup first. Do not hold BOOT while manually pressing EN/RST, because GPIO0 LOW at boot can enter firmware-download mode.

### Task 3 — Change the configuration AP name

1. In the source file you're using, replace `BCA188-ESP32-XX` with a different AP name. Example: `BCA188-ESP32-07-TEST` (use your assigned number).
2. Upload again **without changing other logic**.
3. If the board reconnects to previously stored Wi-Fi immediately, hold BOOT for **3 seconds** and release so the saved settings clear and its portal is visible.
4. Refresh the phone's Wi-Fi list and verify your **new** AP name is shown.
5. Record the old and new AP names. For final submission, restore the handout's **`BCA188-ESP32-[YOUR NUMBER]`** format if required by your instructor and reupload.

### Task 4 — Different network (phone hotspot)

1. Configure the phone's hotspot to use **2.4 GHz** and turn it on. Use a **different SSID** from your home router.
2. On the ESP32, hold **BOOT for 3 seconds** and release to erase old Wi-Fi settings. A simple EN/RST press alone does **not** erase the previous network, so this reset is essential when changing networks.
3. Wait for the ESP32 setup AP to reappear. Join it from a phone and open `http://192.168.4.1`.
4. Choose your phone hotspot's SSID, enter its correct password, and save. If one phone cannot stay connected to both its own hotspot and the ESP32 portal, use a **second phone** or your **computer's Wi-Fi** to configure the board.
5. Check Serial Monitor for `=== WIFI CONNECTED ===`, the hotspot SSID and assigned IP. Take a screenshot.
6. Confirm that **no new upload** was needed: the ESP32 program stayed unchanged; only its stored connection credentials changed.

## 7. Results table (fill in with actual observed results)

| Task | What to do (from handout) | What you observe (fill in yourself) |
| --- | --- | --- |
| 1. Wrong password | Enter a wrong password on the setup page. | [What did Serial Monitor show? Did portal remain/restart?] |
| 2. Reset settings | Hold BOOT for 3 seconds while board is running. | [Did saved credentials clear? Did AP reappear?] |
| 3. Change the name | Change the network name, upload, check phone's Wi-Fi list. | [Old SSID → new SSID: ...] |
| 4. Different network | Reset board, then connect to phone hotspot. | [Hotspot SSID: ...; IP: ...; no reupload?] |

## 8. Evidence required for individual GitHub submission

Create two real screenshots and put them in `docs/screenshots/`:

- `01_setup_page.png` — ESP32 setup page displayed on your phone.
- `02_connected_serial.png` — Serial Monitor showing successful connection, the connected network name, and the actual IP address.

**Do not upload home Wi-Fi or hotspot passwords.** Crop/blur sensitive network details if required, but preserve the genuine connection/IP evidence.

After saving screenshots, uncomment these Markdown lines in README (or use directly):

```markdown
![ESP32 configuration portal on phone](docs/screenshots/01_setup_page.png)
![Serial Monitor with actual Wi-Fi IP](docs/screenshots/02_connected_serial.png)
```

## 9. One-sentence explanation requested by the instructor

**Why could the board connect to another Wi-Fi network without a code change?** WiFiManager stores the Wi-Fi credentials selected through its web portal in the ESP32's persistent flash memory, so the same firmware can connect to a new network using updated stored credentials instead of a hardcoded SSID and password.

## 10. GitHub upload steps

1. Create an **individual** GitHub repository, e.g. `ESP32-Lab9-WiFi-Manager`.
2. Open Terminal/PowerShell in the project folder containing `platformio.ini`.
3. Replace the placeholders in this README, fill the four **actual** observed results, add the two real screenshots, and check the AP SSID is correct.
4. Run the following commands (replace the GitHub username and repo):

```powershell
git init
git add .
git commit -m "Lab 9: WiFiManager project, tests, and evidence"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/ESP32-Lab9-WiFi-Manager.git
git push -u origin main
```

5. Copy the real GitHub repo URL into your lab's submission box.

If you want commits showing progress, make them after setup/source code, after Practice Tasks 1-2, after Tasks 3-4, and after attaching your final two screenshots. Only commit evidence you've actually captured.

## 11. Troubleshooting

- **No COM port:** Make sure USB cable transfers data; verify USB UART driver (CH340/CH343/CP210x); run `pio device list`.
- **Access denied to COM port:** Close both PlatformIO and Arduino Serial Monitor before uploading.
- **ESP32-S3 serial blank:** Check that you're on the board's USB-to-UART COM port; press EN/RST after monitor opens. Native USB configurations may require enabling USB CDC on boot.
- **Cannot find `BCA188-ESP32-XX`:** Previously saved Wi-Fi may have connected immediately. Press BOOT for 3 seconds and release while the main program is running.
- **Phone disconnects from ESP32 hotspot:** Select **Stay connected without internet**, disable automatic mobile data switching, and use `http://192.168.4.1`.
- **Cannot see home/hotspot Wi-Fi:** Confirm the router/hotspot broadcasts **2.4 GHz**. ESP32 DevKit V1 Wi-Fi is not 5 GHz.
- **Wrong password seems stuck:** Wait for 180-second portal timeout and retry; check ESP32 Serial Monitor. If needed reset saved credentials with BOOT after the connection eventually succeeds.
- **After changing the AP name, phone sees old name:** Confirm you uploaded the same project you edited, then use BOOT reset and refresh your Wi-Fi list.
- **Time-out nuance:** The 180 seconds applies to the configuration portal. Wi-Fi scanning/connection and reboot delays add time to the observed overall cycle.
- **BOOT (GPIO0) behaves differently on a custom S3:** Verify which onboard button actually connects to GPIO0 on your particular board and adjust the pin in code if needed.

## 12. References

- Lab 9 instructor screenshot supplied for this project.
- WiFiManager source and documentation: https://github.com/tzapu/WiFiManager
- Official PlatformIO ESP32-S3 board ID: https://docs.platformio.org/en/latest/boards/espressif32/esp32-s3-devkitc-1.html
