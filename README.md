# 👁️ NeuroSight

Dual OLED Display Controller for ESP32 - A VR/AR display system with individual eye control.

## Features

- Two independent 1.3" OLED displays (128x64) for each eye
- Local web server hosted on ESP32
- Drawing canvas for each display
- Individual brightness control for each OLED
- Touch/mouse drawing support
- Real-time display updates

## Hardware Connections

### I2C Bus (Shared)
| Pin | ESP32 | Function |
|-----|-------|----------|
| SCL | GPIO 22 | I2C Clock |
| SDA | GPIO 21 | I2C Data |

### OLED 1 (Left Eye) - Address 0x3C
| Pin | ESP32 |
|-----|-------|
| GND | GND |
| VCC | 3.3V |
| SCL | GPIO 22 |
| SDA | GPIO 21 |

### OLED 2 (Right Eye) - Address 0x3D
⚠️ **IMPORTANT**: Bridge the ADDR pad on the back of OLED 2 to change address from 0x3C to 0x3D

| Pin | ESP32 |
|-----|-------|
| GND | GND |
| VCC | 3.3V |
| SCL | GPIO 22 |
| SDA | GPIO 21 |

## Required Libraries

Install these libraries in Arduino IDE:

1. **WiFi** (built-in)
2. **WebServer** (built-in)
3. **Wire** (built-in)
4. **Adafruit GFX Library**
   - Arduino Library Manager → Search "Adafruit GFX"
5. **Adafruit SSD1306**
   - Arduino Library Manager → Search "Adafruit SSD1306"

## Installation & Setup

### 1. Upload Code to ESP32

1. Open `NeuroSight_ESP32.ino` in Arduino IDE
2. Select your board: **Tools → Board → ESP32 Arduino → ESP32 Dev Module**
3. Select correct COM port
4. Click Upload

### 2. Connect to NeuroSight

1. Power on your ESP32
2. Wait for serial monitor to show:
   ```
   ✓ HTTP server started
   ✓ Ready to receive connections!

   Open browser to:
   http://192.168.4.1
   ```
3. Connect your phone/computer to WiFi: **NeuroSight**
4. Password: **neurosight123**
5. Open browser and go to: **http://192.168.4.1**

### 3. Using the Interface

- **Draw**: Click/touch and drag on canvas to draw white pixels
- **Erase**: Switch to eraser to remove pixels
- **Brightness**: Use slider to adjust display brightness (0-255)
- **Send to Display**: Click to send current canvas to the OLED
- **Clear**: Clear the current canvas
- **Send Both**: Update both displays simultaneously

## Files

| File | Description |
|------|-------------|
| `NeuroSight_ESP32.ino` | ESP32 firmware with web server |
| `website.html` | Standalone HTML for testing |
| `Materials.txt` | Hardware connection reference |

## Troubleshooting

### Display not showing:
- Check I2C wiring (SDA/SCL)
- Verify OLED 2 ADDR pad is bridged
- Run I2C scanner to detect addresses

### Can't connect to WiFi:
- ESP32 creates its own AP - don't connect to other networks
- Password: `neurosight123`
- Wait ~10 seconds after power-on for AP to start

### Website not loading:
- Clear browser cache
- Try different browser
- Check Serial Monitor for errors

### Images not displaying correctly:
- Make sure canvas is drawn on before sending
- Check base64 encoding in Serial Monitor

## Serial Monitor Output

Open Serial Monitor at 115200 baud to see:

```
=================================
       NeuroSight Starting
=================================

Initializing OLED displays...
✓ OLED 1 (0x3C) initialized successfully
✓ OLED 2 (0x3D) initialized successfully

Setting up WiFi Access Point...
AP IP address: 192.168.4.1
Connect to: NeuroSight
Password: neurosight123

✓ HTTP server started
✓ Ready to receive connections!

=================================
      Open browser to:
      http://192.168.4.1
=================================
```

## License

MIT License - Free to use and modify
