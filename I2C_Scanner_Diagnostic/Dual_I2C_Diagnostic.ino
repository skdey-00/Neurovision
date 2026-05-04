/*
 * NeuroSight Dual I2C Bus Diagnostic Tool
 *
 * Tests two separate I2C buses for independent display control.
 * This is for displays without configurable ADDR pads.
 *
 * Configuration:
 * - Bus 1: GPIO 21 (SDA), GPIO 22 (SCL) - Display 1
 * - Bus 2: GPIO 18 (SDA), GPIO 19 (SCL) - Display 2
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// I2C Bus 1 Pins
#define I2C1_SDA 21
#define I2C1_SCL 22

// I2C Bus 2 Pins
#define I2C2_SDA 18
#define I2C2_SCL 19

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Display objects on separate buses
Adafruit_SSD1306 display1(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, OLED_RESET);

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("\n\n============================================");
    Serial.println("  NeuroSight Dual I2C Bus Diagnostic Tool  ");
    Serial.println("============================================\n");

    // Initialize both I2C buses
    Serial.println("Initializing I2C buses...");
    Serial.println("  Bus 1: SDA=" + String(I2C1_SDA) + ", SCL=" + String(I2C1_SCL));
    Serial.println("  Bus 2: SDA=" + String(I2C2_SDA) + ", SCL=" + String(I2C2_SCL));
    Serial.println();

    Wire.begin(I2C1_SDA, I2C1_SCL);
    Wire1.begin(I2C2_SDA, I2C2_SCL);

    delay(500);

    // Test Bus 1
    Serial.println("Testing Bus 1 (Display 1)...");
    testDisplay(&display1, "Bus 1", 1, I2C1_SDA, I2C1_SCL);
    Serial.println();

    delay(3000);

    // Test Bus 2
    Serial.println("Testing Bus 2 (Display 2)...");
    testDisplay(&display2, "Bus 2", 2, I2C2_SDA, I2C2_SCL);
    Serial.println();

    delay(3000);

    // Independent animation test
    Serial.println("Testing independent control...");
    Serial.println("  Each display should show DIFFERENT animations");
    Serial.println();

    bool display1Works = display1.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    bool display2Works = display2.begin(SSD1306_SWITCHCAPVCC, 0x3C);

    if(display1Works && display2Works) {
        unsigned long startTime = millis();
        while(millis() - startTime < 8000) {
            // Display 1: Moving horizontal line
            display1.clearDisplay();
            display1.setTextSize(1);
            display1.setTextColor(SSD1306_WHITE);
            display1.setCursor(0, 0);
            display1.println("BUS 1");
            display1.println("Left Eye");
            int x1 = (millis() / 5) % 128;
            display1.drawLine(x1, 20, x1, 60, SSD1306_WHITE);
            display1.display();

            // Display 2: Moving vertical line
            display2.clearDisplay();
            display2.setTextSize(1);
            display2.setTextColor(SSD1306_WHITE);
            display2.setCursor(0, 0);
            display2.println("BUS 2");
            display2.println("Right Eye");
            int y2 = 20 + (millis() / 20) % 44;
            display2.drawLine(0, y2, 127, y2, SSD1306_WHITE);
            display2.display();

            delay(50);
        }

        // Clear displays
        display1.clearDisplay();
        display1.setCursor(0, 0);
        display1.println("Bus 1");
        display1.println("Test Done!");
        display1.display();

        display2.clearDisplay();
        display2.setCursor(0, 0);
        display2.println("Bus 2");
        display2.println("Test Done!");
        display2.display();

        Serial.println("✓ Independent control working!");
    }

    Serial.println();
    Serial.println("============================================");
    Serial.println("           Diagnostic Complete             ");
    Serial.println("============================================");
    Serial.println();
    printSummary();
}

void loop() {
    // Empty - diagnostic runs once
}

void testDisplay(Adafruit_SSD1306* display, const char* busName, int displayNum, int sda, int scl) {
    Serial.println("  Checking for display on " + String(busName) + "...");
    Serial.println("    SDA: GPIO " + String(sda));
    Serial.println("    SCL: GPIO " + String(scl));

    if(display->begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("  ✓ Display found on " + String(busName) + "!");

        display->clearDisplay();
        display->setTextSize(1);
        display->setTextColor(SSD1306_WHITE);
        display->setCursor(0, 0);
        display->println(busName);
        display->println("Display " + String(displayNum));
        display->println();
        display->println("Working!");
        display->println();
        if(displayNum == 1) {
            display->println("Left Eye");
        } else {
            display->println("Right Eye");
        }
        display->display();

        Serial.println("    Test pattern sent to display " + String(displayNum));
        Serial.println("    Check if physical display " + String(displayNum) + " shows this text");
    } else {
        Serial.println("  ✗ No display found on " + String(busName));
        Serial.println();
        Serial.println("    Troubleshooting:");
        Serial.println("    - Check SDA wiring to GPIO " + String(sda));
        Serial.println("    - Check SCL wiring to GPIO " + String(scl));
        Serial.println("    - Verify display has power (3.3V and GND)");
        Serial.println("    - Try swapping the displays to test both");
    }
}

void printSummary() {
    Serial.println("Wiring Check:");
    Serial.println("─────────────");
    Serial.println("Display 1 (Left Eye):");
    Serial.println("  SDA → GPIO 21");
    Serial.println("  SCL → GPIO 22");
    Serial.println("  VCC → 3.3V");
    Serial.println("  GND → GND");
    Serial.println();
    Serial.println("Display 2 (Right Eye):");
    Serial.println("  SDA → GPIO 18  ← Make sure this is different!");
    Serial.println("  SCL → GPIO 19  ← Make sure this is different!");
    Serial.println("  VCC → 3.3V  (shared with Display 1)");
    Serial.println("  GND → GND   (shared with Display 1)");
    Serial.println();

    Serial.println("Expected Results:");
    Serial.println("─────────────────");
    Serial.println("✓ Both displays detected → Wiring is correct");
    Serial.println("✓ Different animations on each display → Independent control works");
    Serial.println("✗ Both displays show same thing → Both using same GPIO pins");
    Serial.println("✗ One display not detected → Check that display's wiring");
    Serial.println();

    Serial.println("Next Steps:");
    Serial.println("───────────");
    Serial.println("1. If both displays worked:");
    Serial.println("   - Upload the main NeuroSight sketch");
    Serial.println("   - Each display should show different content");
    Serial.println();
    Serial.println("2. If only one display worked:");
    Serial.println("   - Check wiring to the non-working display");
    Serial.println("   - Verify GPIO 18/19 connections (not 21/22!)");
    Serial.println("   - Try swapping displays to isolate hardware issue");
    Serial.println();

    Serial.println("Using Different GPIO Pins?");
    Serial.println("───────────────────────────");
    Serial.println("If GPIO 18/19 don't work for you, try:");
    Serial.println("  - GPIO 4 (SDA), GPIO 5 (SCL)");
    Serial.println("  - GPIO 26 (SDA), GPIO 27 (SCL)");
    Serial.println("  - GPIO 32 (SDA), GPIO 33 (SCL)");
    Serial.println();
    Serial.println("Update both the diagnostic and main sketch pin definitions.");
}
