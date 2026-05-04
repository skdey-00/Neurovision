#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi Access Point credentials
const char* apSSID = "NeuroSight";
const char* apPassword = "neurosight123";

// Web server on port 80
WebServer server(80);

// Display 1: Wire on GPIO 21/22
#define SCREEN_WIDTH_1 128
#define SCREEN_HEIGHT_1 64
#define OLED_RESET_1 -1
Adafruit_SSD1306 display1(SCREEN_WIDTH_1, SCREEN_HEIGHT_1, &Wire, OLED_RESET_1);

// Display 2: Wire1 on GPIO 18/19
#define SCREEN_WIDTH_2 128
#define SCREEN_HEIGHT_2 64
#define OLED_RESET_2 -1
Adafruit_SSD1306 display2(SCREEN_WIDTH_2, SCREEN_HEIGHT_2, &Wire1, OLED_RESET_2);

// HTML page with dark gradient UI styling
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>NeuroSight - Dual Display Controller</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #1a1a2e 0%, #16213e 50%, #0f3460 100%);
            min-height: 100vh;
            color: #eaeaea;
            padding: 20px;
        }

        .container {
            max-width: 1200px;
            margin: 0 auto;
        }

        h1 {
            text-align: center;
            font-size: 2.5em;
            margin-bottom: 10px;
            background: linear-gradient(90deg, #00d9ff, #00ff88);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
        }

        .subtitle {
            text-align: center;
            color: #8892b0;
            margin-bottom: 30px;
            font-size: 1.1em;
        }

        .displays-container {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(400px, 1fr));
            gap: 30px;
            margin-bottom: 30px;
        }

        .display-panel {
            background: rgba(255, 255, 255, 0.05);
            backdrop-filter: blur(10px);
            border-radius: 15px;
            padding: 25px;
            border: 1px solid rgba(255, 255, 255, 0.1);
            box-shadow: 0 8px 32px rgba(0, 0, 0, 0.3);
        }

        .display-title {
            font-size: 1.8em;
            margin-bottom: 20px;
            color: #00d9ff;
            display: flex;
            align-items: center;
            gap: 10px;
        }

        .display-title::before {
            content: '[Display]';
        }

        .canvas-container {
            background: #0a0a0a;
            border: 2px solid #333;
            border-radius: 10px;
            padding: 10px;
            margin-bottom: 20px;
            display: flex;
            justify-content: center;
            box-shadow: inset 0 2px 10px rgba(0, 0, 0, 0.5);
        }

        canvas {
            border: 1px solid #444;
            cursor: crosshair;
            display: block;
        }

        .controls {
            display: flex;
            flex-direction: column;
            gap: 15px;
        }

        .control-group {
            background: rgba(0, 0, 0, 0.2);
            padding: 15px;
            border-radius: 10px;
            border: 1px solid rgba(255, 255, 255, 0.05);
        }

        .control-label {
            font-size: 0.9em;
            color: #8892b0;
            margin-bottom: 8px;
            text-transform: uppercase;
            letter-spacing: 1px;
        }

        .slider-container {
            display: flex;
            align-items: center;
            gap: 15px;
        }

        input[type="range"] {
            flex: 1;
            height: 8px;
            border-radius: 5px;
            background: linear-gradient(90deg, #1a1a2e, #00d9ff);
            outline: none;
            -webkit-appearance: none;
        }

        input[type="range"]::-webkit-slider-thumb {
            -webkit-appearance: none;
            appearance: none;
            width: 20px;
            height: 20px;
            border-radius: 50%;
            background: #00ff88;
            cursor: pointer;
            box-shadow: 0 0 10px rgba(0, 255, 136, 0.5);
        }

        input[type="range"]::-moz-range-thumb {
            width: 20px;
            height: 20px;
            border-radius: 50%;
            background: #00ff88;
            cursor: pointer;
            border: none;
            box-shadow: 0 0 10px rgba(0, 255, 136, 0.5);
        }

        .brightness-value {
            min-width: 45px;
            text-align: center;
            font-weight: bold;
            color: #00ff88;
            font-size: 1.1em;
        }

        .button-group {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 10px;
        }

        button {
            padding: 12px 20px;
            font-size: 1em;
            font-weight: 600;
            border: none;
            border-radius: 8px;
            cursor: pointer;
            transition: all 0.3s ease;
            text-transform: uppercase;
            letter-spacing: 1px;
        }

        .btn-send {
            background: linear-gradient(135deg, #00d9ff, #0099cc);
            color: #000;
        }

        .btn-send:hover {
            transform: translateY(-2px);
            box-shadow: 0 5px 20px rgba(0, 217, 255, 0.4);
        }

        .btn-test {
            background: linear-gradient(135deg, #00ff88, #00cc6a);
            color: #000;
        }

        .btn-test:hover {
            transform: translateY(-2px);
            box-shadow: 0 5px 20px rgba(0, 255, 136, 0.4);
        }

        .btn-clear {
            background: linear-gradient(135deg, #ff6b6b, #ee5a5a);
            color: #fff;
        }

        .btn-clear:hover {
            transform: translateY(-2px);
            box-shadow: 0 5px 20px rgba(255, 107, 107, 0.4);
        }

        .tool-selector {
            display: flex;
            gap: 10px;
            margin-bottom: 10px;
        }

        .tool-btn {
            flex: 1;
            padding: 10px;
            background: rgba(255, 255, 255, 0.1);
            color: #eaeaea;
            border: 2px solid transparent;
        }

        .tool-btn.active {
            background: rgba(0, 217, 255, 0.2);
            border-color: #00d9ff;
            color: #00d9ff;
        }

        .tool-btn:hover {
            background: rgba(255, 255, 255, 0.15);
        }

        .brush-size {
            display: flex;
            align-items: center;
            gap: 10px;
        }

        .brush-size label {
            color: #8892b0;
            font-size: 0.9em;
        }

        .brush-size input {
            flex: 1;
        }

        .status-message {
            position: fixed;
            bottom: 30px;
            left: 50%;
            transform: translateX(-50%);
            background: rgba(0, 255, 136, 0.9);
            color: #000;
            padding: 15px 30px;
            border-radius: 10px;
            font-weight: bold;
            box-shadow: 0 5px 20px rgba(0, 255, 136, 0.3);
            opacity: 0;
            transition: opacity 0.3s ease;
            z-index: 1000;
        }

        .status-message.show {
            opacity: 1;
        }

        .status-message.error {
            background: rgba(255, 107, 107, 0.9);
            color: #fff;
            box-shadow: 0 5px 20px rgba(255, 107, 107, 0.3);
        }

        @media (max-width: 900px) {
            .displays-container {
                grid-template-columns: 1fr;
            }

            h1 {
                font-size: 2em;
            }

            .display-panel {
                padding: 20px;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>NeuroSight Display Controller</h1>
        <p class="subtitle">Dual OLED Display Control Interface</p>

        <div class="displays-container">
            <!-- Display 1 Panel -->
            <div class="display-panel">
                <div class="display-title">Display 1</div>
                <div class="canvas-container">
                    <canvas id="canvas1" width="128" height="64"></canvas>
                </div>
                <div class="controls">
                    <div class="control-group">
                        <div class="control-label">Drawing Tools</div>
                        <div class="tool-selector">
                            <button class="tool-btn active" data-display="1" data-tool="draw">Draw</button>
                            <button class="tool-btn" data-display="1" data-tool="erase">Erase</button>
                        </div>
                        <div class="brush-size">
                            <label>Brush Size:</label>
                            <input type="range" id="brushSize1" min="1" max="20" value="3">
                            <span class="brightness-value" id="brushValue1">3</span>
                        </div>
                    </div>

                    <div class="control-group">
                        <div class="control-label">Brightness</div>
                        <div class="slider-container">
                            <input type="range" id="brightness1" min="0" max="255" value="128">
                            <span class="brightness-value" id="brightnessValue1">128</span>
                        </div>
                    </div>

                    <div class="button-group">
                        <button class="btn-send" onclick="sendToDisplay(1)">Send to Display</button>
                        <button class="btn-test" onclick="testPattern(1)">Test Pattern</button>
                        <button class="btn-clear" onclick="clearCanvas(1)">Clear Canvas</button>
                    </div>
                </div>
            </div>

            <!-- Display 2 Panel -->
            <div class="display-panel">
                <div class="display-title">Display 2</div>
                <div class="canvas-container">
                    <canvas id="canvas2" width="128" height="64"></canvas>
                </div>
                <div class="controls">
                    <div class="control-group">
                        <div class="control-label">Drawing Tools</div>
                        <div class="tool-selector">
                            <button class="tool-btn active" data-display="2" data-tool="draw">Draw</button>
                            <button class="tool-btn" data-display="2" data-tool="erase">Erase</button>
                        </div>
                        <div class="brush-size">
                            <label>Brush Size:</label>
                            <input type="range" id="brushSize2" min="1" max="20" value="3">
                            <span class="brightness-value" id="brushValue2">3</span>
                        </div>
                    </div>

                    <div class="control-group">
                        <div class="control-label">Brightness</div>
                        <div class="slider-container">
                            <input type="range" id="brightness2" min="0" max="255" value="128">
                            <span class="brightness-value" id="brightnessValue2">128</span>
                        </div>
                    </div>

                    <div class="button-group">
                        <button class="btn-send" onclick="sendToDisplay(2)">Send to Display</button>
                        <button class="btn-test" onclick="testPattern(2)">Test Pattern</button>
                        <button class="btn-clear" onclick="clearCanvas(2)">Clear Canvas</button>
                    </div>
                </div>
            </div>
        </div>
    </div>

    <div class="status-message" id="statusMessage"></div>

    <script>
        // Drawing state for each canvas
        const drawingState = {
            1: { isDrawing: false, tool: 'draw', brushSize: 3 },
            2: { isDrawing: false, tool: 'draw', brushSize: 3 }
        };

        // Initialize canvases
        function initCanvas(canvasNum) {
            const canvas = document.getElementById('canvas' + canvasNum);
            const ctx = canvas.getContext('2d');

            // Fill with black initially
            ctx.fillStyle = '#000000';
            ctx.fillRect(0, 0, canvas.width, canvas.height);

            // Set up event listeners
            canvas.addEventListener('mousedown', (e) => startDrawing(e, canvasNum));
            canvas.addEventListener('mousemove', (e) => draw(e, canvasNum));
            canvas.addEventListener('mouseup', () => stopDrawing(canvasNum));
            canvas.addEventListener('mouseout', () => stopDrawing(canvasNum));

            // Touch support
            canvas.addEventListener('touchstart', (e) => {
                e.preventDefault();
                const touch = e.touches[0];
                const mouseEvent = new MouseEvent('mousedown', {
                    clientX: touch.clientX,
                    clientY: touch.clientY
                });
                canvas.dispatchEvent(mouseEvent);
            });

            canvas.addEventListener('touchmove', (e) => {
                e.preventDefault();
                const touch = e.touches[0];
                const mouseEvent = new MouseEvent('mousemove', {
                    clientX: touch.clientX,
                    clientY: touch.clientY
                });
                canvas.dispatchEvent(mouseEvent);
            });

            canvas.addEventListener('touchend', () => stopDrawing(canvasNum));
        }

        function getMousePos(canvas, evt) {
            const rect = canvas.getBoundingClientRect();
            const scaleX = canvas.width / rect.width;
            const scaleY = canvas.height / rect.height;
            return {
                x: (evt.clientX - rect.left) * scaleX,
                y: (evt.clientY - rect.top) * scaleY
            };
        }

        function startDrawing(e, canvasNum) {
            const canvas = document.getElementById('canvas' + canvasNum);
            const pos = getMousePos(canvas, e);
            drawingState[canvasNum].isDrawing = true;

            const ctx = canvas.getContext('2d');
            ctx.beginPath();
            ctx.moveTo(pos.x, pos.y);
        }

        function draw(e, canvasNum) {
            if (!drawingState[canvasNum].isDrawing) return;

            const canvas = document.getElementById('canvas' + canvasNum);
            const pos = getMousePos(canvas, e);
            const ctx = canvas.getContext('2d');

            const brushSize = drawingState[canvasNum].brushSize;

            ctx.lineWidth = brushSize;
            ctx.lineCap = 'round';
            ctx.lineJoin = 'round';

            if (drawingState[canvasNum].tool === 'draw') {
                ctx.strokeStyle = '#ffffff';
            } else {
                ctx.strokeStyle = '#000000';
            }

            ctx.lineTo(pos.x, pos.y);
            ctx.stroke();
            ctx.beginPath();
            ctx.moveTo(pos.x, pos.y);
        }

        function stopDrawing(canvasNum) {
            drawingState[canvasNum].isDrawing = false;
        }

        // Convert canvas to monochrome bitmap (vertical page format for SSD1306)
        function canvasToMonochrome(canvas) {
            const ctx = canvas.getContext('2d');
            const width = canvas.width;
            const height = canvas.height;
            const imageData = ctx.getImageData(0, 0, width, height);
            const pixels = imageData.data;
            const bytes = [];

            // Vertical page format: for each page (8 rows), for each column
            for (let page = 0; page < height / 8; page++) {
                for (let x = 0; x < width; x++) {
                    let byteValue = 0;
                    for (let bit = 0; bit < 8; bit++) {
                        const y = (page * 8) + bit;
                        const i = (y * width + x) * 4;
                        const brightness = (pixels[i] + pixels[i + 1] + pixels[i + 2]) / 3;
                        if (brightness > 128) {
                            byteValue |= (1 << bit);
                        }
                    }
                    bytes.push(byteValue);
                }
            }

            return bytes;
        }

        // Send canvas to display
        async function sendToDisplay(displayNum) {
            const canvas = document.getElementById('canvas' + displayNum);
            const brightness = document.getElementById('brightness' + displayNum).value;

            const monochromeData = canvasToMonochrome(canvas);

            // Convert to binary string
            let binaryString = "";
            for (let i = 0; i < monochromeData.length; i++) {
                binaryString += String.fromCharCode(monochromeData[i]);
            }

            // Convert to base64
            const base64Data = btoa(binaryString);

            try {
                const response = await fetch('/update', {
                    method: 'POST',
                    headers: {
                        'Content-Type': 'application/x-www-form-urlencoded',
                    },
                    body: "display=" + displayNum + "&brightness=" + brightness + "&bitmap=" + base64Data
                });

                if (response.ok) {
                    showStatus('Display ' + displayNum + ' updated successfully!', false);
                } else {
                    showStatus('Failed to update display ' + displayNum, true);
                }
            } catch (error) {
                showStatus('Error: ' + error.message, true);
            }
        }

        // Test pattern
        async function testPattern(displayNum) {
            try {
                const response = await fetch('/test?display=' + displayNum);
                if (response.ok) {
                    showStatus('Test pattern sent to display ' + displayNum, false);
                } else {
                    showStatus('Failed to send test pattern', true);
                }
            } catch (error) {
                showStatus('Error: ' + error.message, true);
            }
        }

        // Clear canvas
        function clearCanvas(displayNum) {
            const canvas = document.getElementById('canvas' + displayNum);
            const ctx = canvas.getContext('2d');
            ctx.fillStyle = '#000000';
            ctx.fillRect(0, 0, canvas.width, canvas.height);
            showStatus('Canvas ' + displayNum + ' cleared', false);
        }

        // Show status message
        function showStatus(message, isError) {
            const statusDiv = document.getElementById('statusMessage');
            statusDiv.textContent = message;
            statusDiv.className = 'status-message show';
            if (isError) {
                statusDiv.classList.add('error');
            }

            setTimeout(() => {
                statusDiv.className = 'status-message';
            }, 3000);
        }

        // Tool button handlers
        document.querySelectorAll('.tool-btn').forEach(btn => {
            btn.addEventListener('click', function() {
                const displayNum = this.getAttribute('data-display');
                const tool = this.getAttribute('data-tool');

                // Update active state
                document.querySelectorAll('.tool-btn[data-display="' + displayNum + '"]').forEach(b => {
                    b.classList.remove('active');
                });
                this.classList.add('active');

                // Update drawing state
                drawingState[displayNum].tool = tool;
            });
        });

        // Brightness slider handlers
        document.getElementById('brightness1').addEventListener('input', function() {
            document.getElementById('brightnessValue1').textContent = this.value;
        });

        document.getElementById('brightness2').addEventListener('input', function() {
            document.getElementById('brightnessValue2').textContent = this.value;
        });

        // Brush size handlers
        document.getElementById('brushSize1').addEventListener('input', function() {
            document.getElementById('brushValue1').textContent = this.value;
            drawingState[1].brushSize = parseInt(this.value);
        });

        document.getElementById('brushSize2').addEventListener('input', function() {
            document.getElementById('brushValue2').textContent = this.value;
            drawingState[2].brushSize = parseInt(this.value);
        });

        // Initialize canvases on page load
        window.addEventListener('load', () => {
            initCanvas(1);
            initCanvas(2);
        });
    </script>
</body>
</html>
)rawliteral";

// Base64 decoding function
void base64Decode(const char* input, uint8_t* output, size_t* outputLen) {
    const char* base64Chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int buffer = 0;
    int bits = 0;
    size_t outIndex = 0;

    for (size_t i = 0; input[i] != '\0'; i++) {
        if (input[i] == '=') break;
        if (input[i] == ' ' || input[i] == '\n' || input[i] == '\r') continue;

        const char* ptr = strchr(base64Chars, input[i]);
        if (ptr == nullptr) continue;

        int value = ptr - base64Chars;
        buffer = (buffer << 6) | value;
        bits += 6;

        if (bits >= 8) {
            bits -= 8;
            output[outIndex++] = (buffer >> bits) & 0xFF;
        }
    }

    *outputLen = outIndex;
}

// Handle root - serve main page
void handleRoot() {
    Serial.println("Client connected");
    server.send(200, "text/html", htmlPage);
}

// Handle update request
void handleUpdate() {
    Serial.println("Received update request");

    if (server.hasArg("display") && server.hasArg("brightness") && server.hasArg("bitmap")) {
        int displayNum = server.arg("display").toInt();
        int brightness = server.arg("brightness").toInt();
        String base64Data = server.arg("bitmap");

        Serial.printf("Display: %d, Brightness: %d, Data length: %d\n",
                      displayNum, brightness, base64Data.length());

        // Calculate expected buffer size (128 * 64 / 8 = 1024 bytes)
        const size_t maxBufferSize = 1024;
        uint8_t bitmapBuffer[maxBufferSize];
        size_t decodedLen = 0;

        // Decode base64 data
        base64Decode(base64Data.c_str(), bitmapBuffer, &decodedLen);

        Serial.printf("Decoded %d bytes\n", decodedLen);

        // Debug: Show first 16 bytes
        Serial.print("First 16 bytes: ");
        for (int i = 0; i < 16 && i < decodedLen; i++) {
            Serial.printf("%02X ", bitmapBuffer[i]);
        }
        Serial.println();

        if (decodedLen != maxBufferSize) {
            Serial.printf("Error: Expected %d bytes, got %d bytes\n", maxBufferSize, decodedLen);
            server.send(400, "text/plain", "Invalid bitmap size");
            return;
        }

        // Send bitmap to the appropriate display
        Adafruit_SSD1306* display = (displayNum == 1) ? &display1 : &display2;

        // Get buffer and clear it completely
        uint8_t* buffer = display->getBuffer();
        memset(buffer, 0, 1024);

        // Copy bitmap data directly to display buffer
        // The bitmap is already in vertical page format from canvasToMonochrome()
        memcpy(buffer, bitmapBuffer, 1024);

        // Set brightness using SSD1306 command
        display->ssd1306_command(SSD1306_SETCONTRAST);
        display->ssd1306_command(brightness);

        display->display();
        Serial.printf("Updated display %d successfully\n", displayNum);
        server.send(200, "text/plain", "OK");
    } else {
        Serial.println("Error: Missing parameters");
        server.send(400, "text/plain", "Missing parameters");
    }
}

// Handle test pattern request
void handleTest() {
    Serial.println("Received test pattern request");

    if (server.hasArg("display")) {
        int displayNum = server.arg("display").toInt();
        Adafruit_SSD1306* display = (displayNum == 1) ? &display1 : &display2;

        Serial.printf("Generating test pattern for display %d\n", displayNum);

        // Clear and get buffer
        uint8_t* buffer = display->getBuffer();
        memset(buffer, 0, 1024);

        // Test pattern 1: Checkerboard (vertical stripes)
        for (int i = 0; i < 1024; i++) {
            buffer[i] = 0b10101010;
        }

        display->ssd1306_command(SSD1306_SETCONTRAST);
        display->ssd1306_command(128);
        display->display();

        Serial.printf("Test pattern (checkerboard) sent to display %d\n", displayNum);
        Serial.println("  You should see: Vertical stripes across entire display");
        server.send(200, "text/plain", "OK");
    } else {
        Serial.println("Error: Missing display parameter");
        server.send(400, "text/plain", "Missing display parameter");
    }
}

void setup() {
    // Initialize Serial
    Serial.begin(115200);
    Serial.println("\n\n=== NeuroSight Dual Display Controller ===");
    Serial.println("Initializing system...");

    // Initialize I2C buses
    Serial.println("Initializing I2C buses...");
    Wire.begin(21, 22);  // Display 1: GPIO 21/22
    Wire1.begin(18, 19); // Display 2: GPIO 18/19

    // Initialize Display 1
    Serial.println("Initializing Display 1 (Wire, GPIO 21/22, 0x3C)...");
    if (!display1.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("ERROR: Display 1 initialization failed!");
        Serial.println("Check wiring and I2C address");
    } else {
        Serial.println("Display 1 initialized successfully");
    }

    // Initialize Display 2
    Serial.println("Initializing Display 2 (Wire1, GPIO 18/19, 0x3C)...");
    if (!display2.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("ERROR: Display 2 initialization failed!");
        Serial.println("Check wiring and I2C address");
    } else {
        Serial.println("Display 2 initialized successfully");
    }

    // Clear displays
    display1.clearDisplay();
    display1.display();
    display2.clearDisplay();
    display2.display();

    // Set up WiFi Access Point
    Serial.println("\nSetting up WiFi Access Point...");
    Serial.printf("SSID: %s\n", apSSID);
    Serial.printf("Password: %s\n", apPassword);

    WiFi.softAP(apSSID, apPassword);

    IPAddress IP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(IP);
    Serial.println("\nConnect to the AP and open http://" + IP.toString() + " in your browser");

    // Set up web server routes
    server.on("/", handleRoot);
    server.on("/update", HTTP_POST, handleUpdate);
    server.on("/test", HTTP_GET, handleTest);

    // Start server
    server.begin();
    Serial.println("HTTP server started");
    Serial.println("========================================");
    Serial.println("System ready! Waiting for connections...\n");
}

void loop() {
    server.handleClient();
}
