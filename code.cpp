
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

#define BUTTON 6
#define BUZZER 8

#define START 0
#define PLAYING 1
#define GAMEOVER 2

int gameState = START;

bool lastButtonPressed = false;

unsigned long lastFrame = 0;
const int FRAME_DELAY = 35;

// Dinosaur
const int dinoX = 15;
float dinoY = 39;
float velocity = 0;
const int dinoH = 16;

bool onGround = true;
int legFrame = 0;

// Cactus
float cactusX = 128;
const int cactusW = 10;

float speed = 3;
int score = 0;
int highScore = 0;

// =================================
// MOROCCAN FLAG
// =================================

void drawMoroccoFlag(int x, int y) {
  display.fillRect(x, y, 18, 12, WHITE);

  display.drawLine(x + 6, y + 3, x + 12, y + 9, BLACK);
  display.drawLine(x + 12, y + 9, x + 3, y + 5, BLACK);
  display.drawLine(x + 3, y + 5, x + 15, y + 5, BLACK);
  display.drawLine(x + 15, y + 5, x + 6, y + 9, BLACK);
  display.drawLine(x + 6, y + 9, x + 6, y + 3, BLACK);
}

// =================================
// BRAND NAME
// =================================

void drawBrand(int y) {
  display.setTextColor(WHITE);
  display.setTextSize(2);

  display.setCursor(12, y);
  display.print("HASSAN");

  display.setCursor(12, y + 18);
  display.print("DEEV");

  drawMoroccoFlag(94, y + 5);
}

// =================================
// SCORE + HIGH (RIGHT SIDE)
// =================================

void drawScore() {
  display.setTextColor(WHITE);
  display.setTextSize(1);

  display.setCursor(78, 2);
  display.print("SCORE:");
  display.print(score);

  display.setCursor(78, 12);
  display.print("HIGH:");
  display.print(highScore);
}

// =================================
// DINOSAUR
// =================================

void drawDino(int x, int y) {
  display.fillRect(x + 3, y + 6, 9, 8, WHITE);

  display.fillRect(x + 8, y + 1, 7, 7, WHITE);
  display.fillRect(x + 12, y + 4, 4, 4, WHITE);

  display.fillRect(x, y + 9, 4, 3, WHITE);

  if (legFrame == 0) {
    display.fillRect(x + 5, y + 12, 3, 4, WHITE);
    display.fillRect(x + 10, y + 12, 3, 3, WHITE);
  } else {
    display.fillRect(x + 5, y + 12, 3, 3, WHITE);
    display.fillRect(x + 10, y + 12, 3, 4, WHITE);
  }

  display.drawPixel(x + 12, y + 3, BLACK);
}

// =================================
// CACTUS
// =================================

void drawCactus(int x) {
  display.fillRect(x + 3, 40, 4, 15, WHITE);

  display.fillRect(x, 44, 3, 7, WHITE);
  display.fillRect(x + 1, 44, 3, 3, WHITE);

  display.fillRect(x + 7, 43, 3, 8, WHITE);
  display.fillRect(x + 5, 43, 3, 3, WHITE);
}

// =================================
// GROUND
// =================================

void drawGround() {
  display.drawLine(0, 55, 127, 55, WHITE);
}

// =================================
// START MUSIC
// =================================

void playStartMusic() {
  int notes[] = {523, 659, 784, 1047, 784, 1047};
  int durations[] = {120, 120, 120, 250, 120, 300};

  for (int i = 0; i < 6; i++) {
    tone(BUZZER, notes[i], durations[i]);
    delay(durations[i] + 30);
  }

  noTone(BUZZER);
}

// =================================
// JUMP SOUND
// =================================

void playJumpSound() {
  tone(BUZZER, 1000, 70);
}

// =================================
// GAME OVER MUSIC
// =================================

void playGameOverMusic() {
  int notes[] = {784, 659, 523, 392};
  int durations[] = {150, 180, 220, 400};

  for (int i = 0; i < 4; i++) {
    tone(BUZZER, notes[i], durations[i]);
    delay(durations[i] + 30);
  }

  noTone(BUZZER);
}

// =================================
// START SCREEN
// =================================

void showStartScreen() {
  display.clearDisplay();

  drawBrand(5);

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(12, 42);
  display.print("DINO GAME");

  display.setCursor(12, 54);
  display.print("PRESS TO START");

  display.display();
}

// =================================
// GAME OVER SCREEN
// =================================

void showGameOver() {
  display.clearDisplay();

  drawBrand(0);

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(12, 40);
  display.print("GAME OVER");

  display.setCursor(12, 50);
  display.print("SCORE:");
  display.print(score);

  display.setCursor(75, 50);
  display.print("BEST:");
  display.print(highScore);

  display.display();
}

// =================================
// RESET GAME
// =================================

void resetGame() {
  score = 0;
  speed = 3;

  dinoY = 39;
  velocity = 0;
  onGround = true;

  cactusX = 128;
  legFrame = 0;

  lastFrame = millis();
  gameState = PLAYING;

  playStartMusic();
}

// =================================
// JUMP
// =================================

void jump() {
  if (onGround) {
    velocity = -8.5;
    onGround = false;

    playJumpSound();
  }
}

// =================================
// UPDATE GAME
// =================================

void updateGame() {
  // Dinosaur physics
  if (!onGround) {
    velocity += 0.55;
    dinoY += velocity;

    if (dinoY >= 39) {
      dinoY = 39;
      velocity = 0;
      onGround = true;
    }
  }

  // Move cactus
  cactusX -= speed;

  if (cactusX < -cactusW) {
    cactusX = 128 + random(20, 65);
    score++;

    if (score > highScore) {
      highScore = score;
    }

    if (score % 5 == 0 && speed < 7) {
      speed += 0.4;
    }
  }

  // Collision detection
  bool hit =
    (dinoX + 13 > cactusX + 1) &&
    (dinoX + 3 < cactusX + 8) &&
    (dinoY + dinoH > 40);

  if (hit) {
    gameState = GAMEOVER;
    playGameOverMusic();
    return;
  }

  // Running animation
  legFrame = !legFrame;

  // Draw game
  display.clearDisplay();

  drawScore();
  drawGround();
  drawDino(dinoX, (int)dinoY);
  drawCactus((int)cactusX);

  display.display();
}

// =================================
// SETUP
// =================================

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  randomSeed(analogRead(A0));

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  showStartScreen();
}

// =================================
// MAIN LOOP
// =================================

void loop() {
  bool buttonPressed = digitalRead(BUTTON) == LOW;

  bool pressed = buttonPressed && !lastButtonPressed;
  lastButtonPressed = buttonPressed;

  if (gameState == START) {
    if (pressed) {
      resetGame();
    }
    return;
  }

  if (gameState == GAMEOVER) {
    if (pressed) {
      resetGame();
    }
    return;
  }

  if (gameState == PLAYING && pressed) {
    jump();
  }

  unsigned long now = millis();

  if (now - lastFrame >= FRAME_DELAY) {
    lastFrame = now;

    updateGame();

    if (gameState == GAMEOVER) {
      showGameOver();
    }
  }
}
