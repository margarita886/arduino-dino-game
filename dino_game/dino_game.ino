#include <U8g2lib.h>
#include <Wire.h>
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

const int JUMP_BTN = 2;
const int GROUND_Y = 60;     // feet level
const int DINO_X   = 10;

float dinoY, vel, speed, obsX;
bool gameOver;
int obsW, obsH, frame;
unsigned long score, best = 0;

void newCactus() {
  obsX = 128 + random(0, 50);     // appears off the right edge
  obsW = random(5, 9);            // random width
  obsH = random(10, 17);          // random height
}

void resetGame() {
  dinoY = GROUND_Y; vel = 0;
  speed = 3; score = 0; frame = 0; gameOver = false;
  newCactus();
}

void drawDino() {
  int x = DINO_X, b = (int)dinoY;
  bool legA = (frame / 4) % 2;                 // running animation
  u8g2.drawBox(x, b - 10, 9, 8);               // body
  u8g2.drawBox(x + 4, b - 15, 8, 6);           // head
  u8g2.setDrawColor(0); u8g2.drawPixel(x + 9, b - 13); u8g2.setDrawColor(1);  // eye
  u8g2.drawBox(x + 1, b - 2, 2, legA ? 2 : 1); // legs
  u8g2.drawBox(x + 5, b - 2, 2, legA ? 1 : 2);
}

void drawCactus() {
  int x = (int)obsX, top = GROUND_Y - obsH;
  u8g2.drawBox(x, top, obsW, obsH);
  if (obsH > 12) {                             // arms on tall cacti
    u8g2.drawBox(x - 2, top + 4, 2, 4);
    u8g2.drawBox(x + obsW, top + 6, 2, 4);
  }
}

void render() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x12_tr);
    if (gameOver) {
      u8g2.drawStr(0, 11, "GAME OVER! jump=retry");
    } else {
      u8g2.setCursor(0, 11);  u8g2.print("Score "); u8g2.print(score / 4);
      u8g2.setCursor(80, 11); u8g2.print("HI ");    u8g2.print(best / 4);
    }
    u8g2.drawHLine(0, GROUND_Y + 1, 128);      // ground
    drawDino();
    drawCactus();
  } while (u8g2.nextPage());
}

void setup() {
  pinMode(JUMP_BTN, INPUT_PULLUP);   // pressed = LOW
  u8g2.setBusClock(400000);
  u8g2.begin();
  randomSeed(analogRead(A0));
  resetGame();
}

void loop() {
  bool jumpPressed = digitalRead(JUMP_BTN) == LOW;

  if (gameOver) {
    render();
    if (jumpPressed) {
      while (digitalRead(JUMP_BTN) == LOW) {}   // wait until you let go
      delay(50);
      resetGame();
    }
    return;
  }

  // jumping + gravity
  if (jumpPressed && dinoY >= GROUND_Y) vel = -5.0;
  vel += 0.45;
  dinoY += vel;
  if (dinoY >= GROUND_Y) { dinoY = GROUND_Y; vel = 0; }

  // move the cactus
  obsX -= speed;
  if (obsX + obsW < 0) newCactus();

  // collision: does the dino's box overlap the cactus box?
  int dx = DINO_X, dy = (int)dinoY - 15, dw = 12, dh = 15;
  int cy = GROUND_Y - obsH;
  if (dx + 1 < obsX + obsW && dx + dw - 1 > obsX &&
      dy + 1 < cy + obsH   && dy + dh - 1 > cy) {
    gameOver = true;
    if (score > best) best = score;
  }

  score++;
    // speed levels based on the score shown on screen
  unsigned long s = score / 4;
  if (s < 100)      speed = 3;     // normal
  else if (s < 250) speed = 4.5;   // faster after 100
  else if (s < 500) speed = 6;     // much faster after 250
  else              speed = 7.5;   // crazy after 500
  frame++;
  render();
}