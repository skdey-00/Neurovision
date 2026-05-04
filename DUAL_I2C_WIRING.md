# NeuroSight - Dual I2C Bus Wiring Guide

## Overview
This configuration uses **two separate I2C buses** to control two displays independently. This works even when both displays have the same I2C address (0x3C).

## Wiring Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                         ESP32                                │
│                                                              │
│   I2C Bus 1 (Display 1 - Left Eye)                          │
│     GPIO 21 ───────────── SDA ┐                             │
│     GPIO 22 ───────────── SCL │                             │
│                              │                              │
│   I2C Bus 2 (Display 2 - Right Eye)                         │
│     GPIO 18 ───────────── SDA ┤                             │
│     GPIO 19 ───────────── SCL │                             │
│                              │                              │
│   3.3V ─────── VCC ──────────┼─────┐                       │
│   GND ──────── GND ──────────┴─────┤                       │
│                                    │                        │
│                                    ▼                        │
│                        ┌──────────┴──────────┐              │
│                        │   Shared Power &    │              │
│                        │   Ground Connections │              │
│                        └─────────────────────┘              │
└─────────────────────────────────────────────────────────────┘

                        │                │
                        ▼                ▼
              ┌─────────────────┐  ┌─────────────────┐
              │  Display 1      │  │  Display 2      │
              │  (Left Eye)     │  │  (Right Eye)    │
              │                 │  │                 │
              │  OLED 1.3"      │  │  OLED 1.3"      │
              │  128x64         │  │  128x64         │
              │                 │  │                 │
              │  I2C: 0x3C      │  │  I2C: 0x3C      │
              │  (Wire)         │  │  (Wire1)        │
              └─────────────────┘  └─────────────────┘
```

## Detailed Pin Connections

### Display 1 (Left Eye) - I2C Bus 1
| Display Pin | ESP32 Pin | I2C Bus |
|-------------|-----------|---------|
| SDA         | GPIO 21   | Wire    |
| SCL         | GPIO 22   | Wire    |
| VCC         | 3.3V      | Power   |
| GND         | GND       | Ground  |

### Display 2 (Right Eye) - I2C Bus 2
| Display Pin | ESP32 Pin | I2C Bus |
|-------------|-----------|---------|
| SDA         | GPIO 18   | Wire1   |
| SCL         | GPIO 19   | Wire1   |
| VCC         | 3.3V      | Power   |
| GND         | GND       | Ground  |

## Alternative GPIO Pin Options

If GPIO 18/19 conflict with other hardware, you can use any of these pins:

**Available GPIOs for I2C on ESP32:**
- GPIO 4, 5
- GPIO 18, 19 (default for Display 2)
- GPIO 23, 25 (avoid - strapping pins)
- GPIO 26, 27
- GPIO 32, 33

**To change pins, update in the code:**
```cpp
// I2C Bus 2 Pins (Display 2)
#define I2C2_SDA 18  // Change to your preferred SDA pin
#define I2C2_SCL 19  // Change to your preferred SCL pin
```

## Power Distribution

Both displays share the same 3.3V and GND connections:

```
ESP32 3.3V ──────┬──── Display 1 VCC
                 └──── Display 2 VCC

ESP32 GND ───────┬──── Display 1 GND
                 └──── Display 2 GND
```

**Power Notes:**
- Each OLED draws ~20mA maximum
- Two displays = ~40mA total
- ESP32 can supply ~150mA on 3.3V pin
- Current setup is within safe limits ✅

## Testing the Configuration

1. **Upload the modified code** to ESP32
2. **Open Serial Monitor** at 115200 baud
3. **Check for messages:**
   ```
   ✓ OLED 1 (Bus 1, 0x3C) initialized successfully
   ✓ OLED 2 (Bus 2, 0x3C) initialized successfully
   ```

4. **Each display should show:**
   - Display 1: "Left Eye / Display 1 / Bus 1"
   - Display 2: "Right Eye / Display 2 / Bus 2"

5. **Draw on the web interface** - each canvas should control its respective display

## Troubleshooting

| Problem | Solution |
|---------|----------|
| Both displays show same thing | Check that Display 2 uses GPIO 18/19, not 21/22 |
| Display 2 not detected | Verify wiring to GPIO 18 (SDA) and 19 (SCL) |
| One display stays blank | Check power and ground connections |
| Serial shows error on Display 2 | Confirm Wire1 is initialized in setup() |

## Advantages of Dual I2C Bus

✅ **No ADDR pad modification needed** - works with identical displays
✅ **Independent control** - each display on dedicated bus
✅ **Reliable** - no I2C address conflicts
✅ **Flexible** - easy to change GPIO pins if needed
✅ **Scalable** - can add more displays on additional pins (with more Wire instances)

## Code Changes Summary

The key differences from single-bus configuration:

1. **Two I2C instances:**
   ```cpp
   Wire.begin(I2C1_SDA, I2C1_SCL);   // Display 1
   Wire1.begin(I2C2_SDA, I2C2_SCL);  // Display 2
   ```

2. **Display objects linked to different buses:**
   ```cpp
   Adafruit_SSD1306 display1(..., &Wire, ...);
   Adafruit_SSD1306 display2(..., &Wire1, ...);
   ```

3. **Both displays use address 0x3C** (no conflict since different buses)
