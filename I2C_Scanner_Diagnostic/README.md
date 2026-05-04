# NeuroSight Display Troubleshooting Guide

## Current Issues
1. **Both displays show the same thing** - Both are using I2C address 0x3C
2. **Static QR pattern stuck** - Initial test pattern isn't being updated

---

## Step 1: Run the Diagnostic Sketch

1. Open `I2C_Scanner_Diagnostic.ino` in Arduino IDE
2. Upload to your ESP32
3. Open Serial Monitor at **115200 baud**
4. Follow the instructions in the serial output

**What to look for:**
- If you see "2 device(s)" at addresses 0x3C and 0x3D → Displays are correctly configured
- If you see "1 device" at 0x3C → Both displays are using the same address

---

## Step 2: Fix the I2C Address (CRITICAL)

The second display **MUST** have its ADDR pad bridged to use address 0x3D.

### How to Bridge the ADDR Pad:

On the **back** of your second OLED display:
1. Look for small pads labeled "ADDR" or "0x3D"
2. There are usually two small metal pads close together
3. Bridge them by:
   - **Option A (Recommended)**: Use a small dab of solder to connect the two pads
   - **Option B (Temporary)**: Use a tiny piece of wire to connect them

**Visual guide:**
```
  Before:              After:
  ┌─────┐              ┌─────┐
  │ •   │  ADDR pad    │███  │  Solder bridge
  │   • │              │  ███│  connecting the pads
  └─────┘              └─────┘
```

**WARNING:** Only bridge the ADDR pad on **ONE** display (the one you want as Display 2)

---

## Step 3: Verify Wiring

Ensure your displays are wired correctly:

| Display Pin | ESP32 Pin |
|-------------|-----------|
| SDA         | GPIO 21   |
| SCL         | GPIO 22   |
| VCC         | 3.3V      |
| GND         | GND       |

**Important:** Both displays share the same I2C pins (SDA/SCL)

---

## Step 4: Power Considerations

- Each OLED display can draw up to 20mA
- Two displays = 40mA total
- ESP32 can provide ~150mA on 3.3V pin
- **If displays flicker or don't work**, you may need external power

---

## Step 5: Test Again

After bridging the ADDR pad:
1. Re-upload the diagnostic sketch
2. Check Serial Monitor for "2 device(s)" at 0x3C and 0x3D
3. Each display should show different test patterns
4. Re-upload the main NeuroSight sketch
5. Test drawing from the web interface

---

## Common Problems & Solutions

| Problem | Solution |
|---------|----------|
| Both displays show same thing | Bridge ADDR pad on Display 2 |
| One display doesn't light up | Check wiring and power |
| Static pattern stuck | Check Serial Monitor for error messages |
| Displays flicker | Add external 3.3V power supply |
| No devices detected on I2C scan | Check SDA/SCL wiring |

---

## Expected Results (Working Setup)

When everything is working:
1. **Diagnostic shows**: 2 I2C devices (0x3C and 0x3D)
2. **Display 1**: Shows your left eye drawing
3. **Display 2**: Shows your right eye drawing
4. **Brightness controls**: Work independently for each display

---

## Still Having Issues?

Check the Serial Monitor output at 115200 baud for error messages like:
- `ERROR: OLED 1 (0x3C) allocation failed!`
- `ERROR: OLED 2 (0x3D) allocation failed!`

These will tell you exactly which display isn't being detected.
