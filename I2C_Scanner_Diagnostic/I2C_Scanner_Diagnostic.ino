/*
 * NeuroSight I2C Display Diagnostic Tool
 *
 * This sketch helps diagnose:
 * 1. Which I2C addresses are detected
 * 2. Whether displays can be initialized independently
 * 3. Test patterns to verify displays are working
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define I2C_SDA 21
#define I2C_SCL 22
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display1(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
    Serial.begin(115200);
    delay(2000);  // Give time for Serial Monitor to open

    Serial.println("\n\n=================================");
    Serial.println("  NeuroSight I2C Diagnostic Tool  ");
    Serial.println("=================================\n");

    // Initialize I2C
    Wire.begin(I2C_SDA, I2C_SCL);
    Serial.println("I2C initialized on GPIO 21 (SDA) and GPIO 22 (SCL)");
    Serial.println();

    // Step 1: Scan I2C bus
    Serial.println("Step 1: Scanning I2C bus for devices...");
    scanI2C();
    Serial.println();

    delay(2000);

    // Step 2: Try to initialize display at 0x3C
    Serial.println("Step 2: Attempting to initialize Display 1 at 0x3C...");
    if(display1.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("✓ Display at 0x3C found!");

        display1.clearDisplay();
        display1.setTextSize(1);
        display1.setTextColor(SSD1306_WHITE);
        display1.setCursor(0, 0);
        display1.println("Display 0x3C");
        display1.println("Working!");
        display1.println();
        display1.println("If you see this");
        display1.println("on ONE display,");
        display1.println("both displays");
        display1.println("are at 0x3C!");
        display1.display();
        Serial.println("  Test pattern sent to 0x3C");
    } else {
        Serial.println("✗ No display found at 0x3C");
    }
    Serial.println();

    delay(3000);

    // Step 3: Try to initialize display at 0x3D
    Serial.println("Step 3: Attempting to initialize Display 2 at 0x3D...");
    if(display2.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
        Serial.println("✓ Display at 0x3D found!");

        display2.clearDisplay();
        display2.setTextSize(1);
        display2.setTextColor(SSD1306_WHITE);
        display2.setCursor(0, 0);
        display2.println("Display 0x3D");
        display2.println("Working!");
        display2.println();
        display2.println("This display has");
        display2.println("the ADDR pad");
        display2.println("bridged and is");
        display2.println("configured as 0x3D");
        display2.display();
        Serial.println("  Test pattern sent to 0x3D");
    } else {
        Serial.println("✗ No display found at 0x3D");
        Serial.println();
        Serial.println("  This means:");
        Serial.println("  - The second display's ADDR pad is NOT bridged");
        Serial.println("  - OR the second display is not connected properly");
    }
    Serial.println();

    delay(3000);

    // Step 4: Test both displays independently
    Serial.println("Step 4: Testing independent display control...");
    Serial.println();

    if(display1.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("Display 1 (0x3C) - Showing animated pattern...");
        animateDisplay(&display1, "0x3C", 5000);
    }

    if(display2.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
        Serial.println("Display 2 (0x3D) - Showing animated pattern...");
        animateDisplay(&display2, "0x3D", 5000);
    }

    Serial.println();
    Serial.println("=================================");
    Serial.println("           Diagnostic            ");
    Serial.println("           Complete              ");
    Serial.println("=================================");
    Serial.println();
    Serial.println("Summary:");
    Serial.println("-------");
    Serial.println("If BOTH displays showed the same message (0x3C):");
    Serial.println("  → You need to bridge the ADDR pad on the second display");
    Serial.println();
    Serial.println("If ONLY one display lit up:");
    Serial.println("  → Check wiring and power to the second display");
    Serial.println();
    Serial.println("If NEITHER display lit up:");
    Serial.println("  → Check I2C wiring (SDA/SCL) and power connections");
    Serial.println();
}

void loop() {
    // Empty - diagnostic runs once in setup
}

void scanI2C() {
    byte error, address;
    int nDevices = 0;

    Serial.println("  Scanning...");

    for(address = 1; address < 127; address++ ) {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();

        if (error == 0) {
            Serial.print("  ✓ I2C device found at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
            nDevices++;
        }
        else if (error == 4) {
            Serial.print("  ✗ Unknown error at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
        }
    }

    if (nDevices == 0) {
        Serial.println("  ✗ No I2C devices found");
        Serial.println("    Check wiring!");
    } else {
        Serial.println();
        Serial.print("  Found ");
        Serial.print(nDevices);
        Serial.println(" device(s)");

        // Expected result
        Serial.println();
        Serial.println("  Expected addresses:");
        Serial.println("    - Display 1: 0x3C");
        Serial.println("    - Display 2: 0x3D (if ADDR pad is bridged)");
        Serial.println("    - Both at 0x3C means ADDR pad not bridged on display 2");
    }
}

void animateDisplay(Adafruit_SSD1306* display, const char* label, int duration) {
    unsigned long startTime = millis();

    while(millis() - startTime < duration) {
        display->clearDisplay();

        // Draw moving box
        int x = (millis() / 10) % 128;
        display->setCursor(0, 0);
        display->setTextSize(1);
        display->println(label);
        display->println("Animation");
        display->drawRect(x, 20, 20, 20, SSD1306_WHITE);

        display->display();
        delay(50);
    }

    display->clearDisplay();
    display->setCursor(0, 0);
    display->println(label);
    display->println("Test Complete");
    display->display();
}
