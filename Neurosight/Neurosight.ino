#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ===== WIFI HOTSPOT =====
const char* ssid = "TetrisESP32";
const char* password = "12345678";
WebServer server(80);

// ===== OLED SETTINGS =====
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
// Display 1: SDA to GPIO 21, SCL to GPIO 22
// Display 2: SDA to GPIO 2, SCL to GPIO 4
Adafruit_SSD1306 display1(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, -1);

// ===== GAME SETTINGS =====
#define COLS 10
#define ROWS 16
#define BLOCK 3 // Smaller blocks fit better with text
int grid[ROWS][COLS];
int current[4][4];
int pieceX, pieceY;
int score = 0;
unsigned long lastFall = 0;

// ===== BRIGHTNESS SETTINGS (0-100) =====
int d1PlacedBrightness = 30;
int d1FallingBrightness = 100;
int d2PlacedBrightness = 100;
int d2FallingBrightness = 30;

// ===== SHAPES =====
byte shapes[7][4][4] = {
  {{1,1,1,1},{0,0,0,0},{0,0,0,0},{0,0,0,0}}, // I
  {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, // O
  {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, // T
  {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, // L
  {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, // J
  {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, // S
  {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}  // Z
};

// ===== HTML CONTROLLER =====
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <style>
    body { text-align:center; background:#111; color:white; font-family:sans-serif; touch-action: manipulation; }
    .btn { width:70px; height:70px; font-size:30px; margin:5px; border-radius:15px; background:#444; color:white; border:none; }
    .btn:active { background:#666; }
    .slider-group { background:#222; padding:10px; margin:5px; border-radius:10px; }
    .slider-group h3 { margin:5px 0; font-size:14px; }
    .slider-row { display:flex; align-items:center; justify-content:center; margin:5px 0; }
    .slider-row label { font-size:12px; width:80px; }
    input[type=range] { width:120px; }
    .value { font-size:12px; width:30px; }
  </style>
</head>
<body>
  <h2>ESP32 Tetris</h2>

  <div class="slider-group">
    <h3>Display 1</h3>
    <div class="slider-row">
      <label>Placed:</label>
      <input type="range" id="d1placed" min="0" max="100" value="30" onchange="updateBrightness()">
      <span class="value" id="d1placed-val">30</span>
    </div>
    <div class="slider-row">
      <label>Falling:</label>
      <input type="range" id="d1falling" min="0" max="100" value="100" onchange="updateBrightness()">
      <span class="value" id="d1falling-val">100</span>
    </div>
  </div>

  <div class="slider-group">
    <h3>Display 2</h3>
    <div class="slider-row">
      <label>Placed:</label>
      <input type="range" id="d2placed" min="0" max="100" value="100" onchange="updateBrightness()">
      <span class="value" id="d2placed-val">100</span>
    </div>
    <div class="slider-row">
      <label>Falling:</label>
      <input type="range" id="d2falling" min="0" max="100" value="30" onchange="updateBrightness()">
      <span class="value" id="d2falling-val">30</span>
    </div>
  </div>

  <button class="btn" onclick="send('rotate')">🔄</button>
  <button class="btn" onclick="send('rotate')">🔄</button><br>
  <button class="btn" onclick="send('left')">⬅️</button>
  <button class="btn" onclick="send('right')">➡️</button>

  <script>
  function send(cmd){ fetch("/" + cmd); }
  function updateBrightness(){
    var d1p = document.getElementById('d1placed').value;
    var d1f = document.getElementById('d1falling').value;
    var d2p = document.getElementById('d2placed').value;
    var d2f = document.getElementById('d2falling').value;
    document.getElementById('d1placed-val').textContent = d1p;
    document.getElementById('d1falling-val').textContent = d1f;
    document.getElementById('d2placed-val').textContent = d2p;
    document.getElementById('d2falling-val').textContent = d2f;
    fetch("/brightness?p1=" + d1p + "&f1=" + d1f + "&p2=" + d2p + "&f2=" + d2f);
  }
  </script>
</body>
</html>
)rawliteral";

// ===== CORE LOGIC =====
bool collision(int nx, int ny) {
  for(int i=0; i<4; i++) {
    for(int j=0; j<4; j++) {
      if(current[i][j]) {
        int x = nx + j;
        int y = ny + i;
        if(x < 0 || x >= COLS || y >= ROWS) return true;
        if(y >= 0 && grid[y][x]) return true;
      }
    }
  }
  return false;
}

void spawnPiece() {
  int r = random(0,7);
  for(int i=0; i<4; i++)
    for(int j=0; j<4; j++)
      current[i][j] = shapes[r][i][j];
  pieceX = 3;
  pieceY = 0;
  if(collision(pieceX, pieceY)) { // Game Over
    for(int i=0; i<ROWS; i++) for(int j=0; j<COLS; j++) grid[i][j] = 0;
    score = 0;
  }
}

void mergePiece() {
  for(int i=0; i<4; i++)
    for(int j=0; j<4; j++)
      if(current[i][j]) {
        int x = pieceX + j;
        int y = pieceY + i;
        if(y >= 0) grid[y][x] = 1;
      }
}

void clearLines() {
  for(int i=0; i<ROWS; i++) {
    bool full = true;
    for(int j=0; j<COLS; j++) if(!grid[i][j]) full = false;
    if(full) {
      score += 10;
      for(int k=i; k>0; k--)
        for(int j=0; j<COLS; j++) grid[k][j] = grid[k-1][j];
      for(int j=0; j<COLS; j++) grid[0][j] = 0;
    }
  }
}

void rotatePiece() {
  int temp[4][4];
  for(int i=0; i<4; i++)
    for(int j=0; j<4; j++) temp[i][j] = current[3-j][i];

  int oldX = pieceX; // Basic wall kick logic
  if(collision(pieceX, pieceY)) return;

  for(int i=0; i<4; i++)
    for(int j=0; j<4; j++) current[i][j] = temp[i][j];
}

// Draw block with simulated brightness (0-100)
void drawBlock(Adafruit_SSD1306* disp, int x, int y, int brightness) {
  // Clamp brightness to valid range
  if(brightness < 0) brightness = 0;
  if(brightness > 100) brightness = 100;

  // Don't draw if brightness is 0
  if(brightness == 0) return;

  if(brightness >= 100) {  // Full bright - completely filled
    disp->fillRect(x, y, BLOCK-1, BLOCK-1, WHITE);
  } else if(brightness >= 70) {  // Bright - mostly filled with small margin
    disp->fillRect(x, y, BLOCK-1, BLOCK-1, WHITE);
  } else if(brightness >= 40) {  // Medium - smaller filled center
    disp->fillRect(x+1, y+1, BLOCK-2, BLOCK-2, WHITE);
  } else {  // Dim - outline only
    disp->drawRect(x, y, BLOCK-1, BLOCK-1, WHITE);
  }
}

void drawGame() {
  int offset = 40; // Center the game board

  // ===== DISPLAY 1 =====
  display1.clearDisplay();
  display1.drawRect(offset-1, 0, (COLS*BLOCK)+2, (ROWS*BLOCK)+2, WHITE);

  // Grid blocks with brightness
  for(int i=0; i<ROWS; i++)
    for(int j=0; j<COLS; j++)
      if(grid[i][j]) drawBlock(&display1, offset+(j*BLOCK), i*BLOCK, d1PlacedBrightness);

  // Current piece with brightness
  for(int i=0; i<4; i++)
    for(int j=0; j<4; j++)
      if(current[i][j]) drawBlock(&display1, offset+((pieceX+j)*BLOCK), (pieceY+i)*BLOCK, d1FallingBrightness);

  // Score
  display1.setTextSize(1);
  display1.setTextColor(WHITE);
  display1.setCursor(0,0);
  display1.print("Score:");
  display1.setCursor(0,10);
  display1.print(score);
  display1.display();

  // ===== DISPLAY 2 =====
  display2.clearDisplay();
  display2.drawRect(offset-1, 0, (COLS*BLOCK)+2, (ROWS*BLOCK)+2, WHITE);

  // Grid blocks with brightness
  for(int i=0; i<ROWS; i++)
    for(int j=0; j<COLS; j++)
      if(grid[i][j]) drawBlock(&display2, offset+(j*BLOCK), i*BLOCK, d2PlacedBrightness);

  // Current piece with brightness
  for(int i=0; i<4; i++)
    for(int j=0; j<4; j++)
      if(current[i][j]) drawBlock(&display2, offset+((pieceX+j)*BLOCK), (pieceY+i)*BLOCK, d2FallingBrightness);

  // Score
  display2.setTextSize(1);
  display2.setTextColor(WHITE);
  display2.setCursor(0,0);
  display2.print("Score:");
  display2.setCursor(0,10);
  display2.print(score);
  display2.display();
}

// ===== SETUP & LOOP =====
void setup() {
  Serial.begin(115200);

  // Initialize Display 1 (I2C-0: SDA=21, SCL=22)
  if(!display1.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED 1 Failed");
  }

  // Initialize Display 2 (I2C-1: SDA=2, SCL=4)
  Wire1.begin(2, 4);
  if(!display2.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED 2 Failed");
  }

  randomSeed(analogRead(0));
  spawnPiece();

  WiFi.softAP(ssid, password);
  server.on("/", [](){ server.send(200, "text/html; charset=utf-8", webpage); });
  server.on("/left", [](){ if(!collision(pieceX-1, pieceY)) pieceX--; server.send(200); });
  server.on("/right", [](){ if(!collision(pieceX+1, pieceY)) pieceX++; server.send(200); });
  server.on("/down", [](){ if(!collision(pieceX, pieceY+1)) pieceY++; server.send(200); });
  server.on("/rotate", [](){ rotatePiece(); server.send(200); });
  server.on("/brightness", [](){
    if(server.hasArg("p1")) {
      d1PlacedBrightness = server.arg("p1").toInt();
      Serial.print("D1 Placed: "); Serial.println(d1PlacedBrightness);
    }
    if(server.hasArg("f1")) {
      d1FallingBrightness = server.arg("f1").toInt();
      Serial.print("D1 Falling: "); Serial.println(d1FallingBrightness);
    }
    if(server.hasArg("p2")) {
      d2PlacedBrightness = server.arg("p2").toInt();
      Serial.print("D2 Placed: "); Serial.println(d2PlacedBrightness);
    }
    if(server.hasArg("f2")) {
      d2FallingBrightness = server.arg("f2").toInt();
      Serial.print("D2 Falling: "); Serial.println(d2FallingBrightness);
    }
    server.send(200);
  });
  server.begin();
}

void loop() {
  server.handleClient();
  if(millis() - lastFall > 500) {
    if(!collision(pieceX, pieceY+1)) pieceY++;
    else { mergePiece(); clearLines(); spawnPiece(); }
    lastFall = millis();
  }
  drawGame();
}