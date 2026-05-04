/*
 * Simple Display Test - Verify Basic Functionality
 *
 * This will help us understand the exact data format needed
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define I2C1_SDA 21
#define I2C1_SCL 22
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("\n=== Simple Display Test ===\n");

    Wire.begin(I2C1_SDA, I2C1_SCL);

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("ERROR: Display not found!");
        while(1);
    }

    Serial.println("Display connected!\n");

    // Test 1: Using library functions (should always work)
    Serial.println("Test 1: Library draw functions...");
    display.clearDisplay();
    display.drawRect(0, 0, 128, 64, SSD1306_WHITE);
    display.drawLine(0, 0, 127, 63, SSD1306_WHITE);
    display.drawLine(127, 0, 0, 63, SSD1306_WHITE);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(30, 28);
    display.println("TEST 1");
    display.display();
    Serial.println("  You should see: Box with diagonal lines and 'TEST 1'");
    Serial.println("  Press ENTER to continue...\n");
    while(!Serial.available());
    while(Serial.available()) Serial.read();

    // Test 2: Direct buffer manipulation - horizontal lines
    Serial.println("Test 2: Direct buffer - horizontal lines...");
    display.clearDisplay();
    uint8_t* buffer = display.getBuffer();

    // Draw horizontal lines using direct buffer access
    // Clear first
    memset(buffer, 0, 1024);

    // Draw a line at row 0 (top) - this should set bits in page 0
    for(int x = 0; x < 128; x++) {
        buffer[x] = 0xFF;  // Page 0, all columns
    }

    // Draw a line at row 32 (middle) - this should set bits in page 4
    for(int x = 0; x < 128; x++) {
        buffer[4*128 + x] = 0xFF;  // Page 4, all columns
    }

    // Draw a line at row 63 (bottom) - this should set bits in page 7
    for(int x = 0; x < 128; x++) {
        buffer[7*128 + x] = 0xFF;  // Page 7, all columns
    }

    display.display();
    Serial.println("  You should see: Three horizontal lines (top, middle, bottom)");
    Serial.println("  Press ENTER to continue...\n");
    while(!Serial.available());
    while(Serial.available()) Serial.read();

    // Test 3: Test individual bit positions
    Serial.println("Test 3: Testing bit positions within a byte...");
    display.clearDisplay();
    buffer = display.getBuffer();
    memset(buffer, 0, 1024);

    // In page 0, column 10, test each bit position
    for(int bit = 0; bit < 8; bit++) {
        // Set only this bit
        buffer[10] = (1 << bit);
        delay(500);

        Serial.printf("  Bit %d set (should show pixel at row %d, col 10)\n", bit, bit);
        display.display();

        delay(1000);
        buffer[10] = 0;  // Clear for next test
    }

    Serial.println("\n  You should have seen a dot move down one column");
    Serial.println("  Press ENTER to continue...\n");
    while(!Serial.available());
    while(Serial.available()) Serial.read();

    // Test 4: Checkerboard pattern
    Serial.println("Test 4: Checkerboard pattern...");
    display.clearDisplay();
    buffer = display.getBuffer();
    memset(buffer, 0, 1024);

    for(int i = 0; i < 1024; i++) {
        buffer[i] = 0b10101010;
    }

    display.display();
    Serial.println("  You should see: Vertical stripes (checkerboard)");
    Serial.println("  Press ENTER to continue...\n");
    while(!Serial.available());
    while(Serial.available()) Serial.read();

    // Test 5: Fill entire display
    Serial.println("Test 5: Fill entire display white...");
    display.clearDisplay();
    buffer = display.getBuffer();
    memset(buffer, 0xFF, 1024);
    display.display();
    Serial.println("  Entire display should be WHITE");
    Serial.println("  Press ENTER to continue...\n");
    while(!Serial.available());
    while(Serial.available()) Serial.read();

    Serial.println("\n=== All tests complete ===");
    Serial.println("\nPlease describe what you saw for each test:");
    Serial.println("- Which tests worked correctly?");
    Serial.println("- Which tests showed wrong patterns?");
    Serial.println("- Was anything displayed in the wrong position?");
}

void loop() {
    // Empty
}
