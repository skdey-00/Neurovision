# Quick Start: Two-Wire I2C Solution

## The Problem
Both your displays have the same I2C address (0x3C) and there's no ADDR pad to change one of them.

## The Solution
Use **two separate I2C buses**! Each display gets its own pair of GPIO pins. The ESP32 supports this natively with `Wire` and `Wire1`.

---

## What You Need to Do

### Step 1: Rewire Display 2
**Display 1 stays the same:**
- SDA → GPIO 21
- SCL → GPIO 22
- VCC → 3.3V
- GND → GND

**Display 2 (IMPORTANT - Change the wiring!):**
- SDA → **GPIO 18** ⬅️ WAS GPIO 21
- SCL → **GPIO 19** ⬅️ WAS GPIO 22
- VCC → 3.3V (same as Display 1)
- GND → GND (same as Display 1)

### Step 2: Upload Diagnostic Tool
1. Open `I2C_Scanner_Diagnostic/Dual_I2C_Diagnostic.ino`
2. Upload to ESP32
3. Open Serial Monitor at **115200 baud**
4. Check if both displays are detected
5. Verify each shows different animations

### Step 3: Upload Main Sketch
1. Open `NeuroSight_ESP32/NeuroSight_ESP32.ino`
2. Upload to ESP32
3. Connect to WiFi: "NeuroSight" (password: neurosight123)
4. Go to: http://192.168.4.1
5. Draw on the canvases - each should control its own display!

---

## Wiring Diagram

```
ESP32                    Display 1 (Left)    Display 2 (Right)
────────────────────────────────────────────────────────────
GPIO 21 (SDA Bus 1) ──────→ SDA
GPIO 22 (SCL Bus 1) ──────→ SCL

GPIO 18 (SDA Bus 2) ───────────────────────→ SDA
GPIO 19 (SCL Bus 2) ───────────────────────→ SCL

3.3V ─────────────────────→ VCC ────────────→ VCC
GND ──────────────────────→ GND ────────────→ GND
```

---

## Files Modified

✅ `NeuroSight_ESP32/NeuroSight_ESP32.ino` - Updated to use dual I2C buses
✅ `I2C_Scanner_Diagnostic/Dual_I2C_Diagnostic.ino` - New diagnostic tool
✅ `DUAL_I2C_WIRING.md` - Detailed wiring guide
✅ `QUICK_START.md` - This file

---

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Both displays show same thing | Display 2 still using GPIO 21/22 - rewire to GPIO 18/19 |
| Display 2 not detected | Check wiring: SDA→GPIO 18, SCL→GPIO 19 |
| Want different pins | Change `I2C2_SDA` and `I2C2_SCL` in code |
| Need more help | Check `DUAL_I2C_WIRING.md` for full guide |

---

## Key Code Changes (for reference)

```cpp
// Before: Both displays on same bus
Adafruit_SSD1306 display1(..., &Wire, ...);
Adafruit_SSD1306 display2(..., &Wire, ...);  // ❌ Same bus!

// After: Displays on separate buses
Adafruit_SSD1306 display1(..., &Wire, ...);   // ✅ Bus 1
Adafruit_SSD1306 display2(..., &Wire1, ...);  // ✅ Bus 2
```

```cpp
// Setup: Initialize both buses
Wire.begin(21, 22);   // Bus 1 for Display 1
Wire1.begin(18, 19);  // Bus 2 for Display 2
```

---

## Success Indicators

You'll know it's working when:
- ✅ Serial Monitor shows both displays initialized
- ✅ Diagnostic shows different animations on each display
- ✅ Drawing on left canvas updates Display 1 only
- ✅ Drawing on right canvas updates Display 2 only
- ✅ Brightness sliders work independently

---

## Alternative GPIO Options

If GPIO 18/19 don't work, try these pairs:
- GPIO 4, 5
- GPIO 26, 27
- GPIO 32, 33

Update the pin definitions in both `.ino` files.
