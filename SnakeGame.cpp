#include "SnakeGame.h"

// Yazı fontu
byte font4x4[][4] = {
  {0b1001, 0b1111, 0b1001, 0b1001}, // H
  {0b1110, 0b0100, 0b0100, 0b1110}, // I
  {0b1111, 0b0010, 0b0010, 0b0010}, // T
  {0b1001, 0b1001, 0b1001, 0b1111}, // U
  {0b1001, 0b1101, 0b1011, 0b1001}, // N
  {0b1001, 0b1001, 0b0110, 0b0110}, // V
  {0b1111, 0b1110, 0b1000, 0b1111}, // E
  {0b1110, 0b1001, 0b1110, 0b1010}, // R
  {0b0111, 0b1000, 0b0110, 0b1110}, // S
};

// Sayı fontu
byte digitFont[10][5] = {
  {0x3E,0x51,0x49,0x45,0x3E},
  {0x00,0x42,0x7F,0x40,0x00},
  {0x42,0x61,0x51,0x49,0x46},
  {0x21,0x41,0x45,0x4B,0x31},
  {0x18,0x14,0x12,0x7F,0x10},
  {0x27,0x45,0x45,0x45,0x39},
  {0x3C,0x4A,0x49,0x49,0x30},
  {0x01,0x71,0x09,0x05,0x03},
  {0x36,0x49,0x49,0x49,0x36},
  {0x06,0x49,0x49,0x29,0x1E}
};

SnakeGame::SnakeGame(uint8_t pin, uint8_t numPixels, uint8_t leftBtnPin, uint8_t rightBtnPin, uint8_t buzzerPin)
  : _pin(pin), _numPixels(numPixels), _leftBtnPin(leftBtnPin), _rightBtnPin(rightBtnPin), _buzzerPin(buzzerPin),
    matrix(numPixels, pin, NEO_GRB + NEO_KHZ800)
{
  snakeLength = 3;
  direction = 1;
  lastMoveTime = 0;
  moveDelay = 400;
  score = 0;
  gameStarted = false;
}

void SnakeGame::begin() {
  pinMode(_leftBtnPin, INPUT_PULLUP);
  pinMode(_rightBtnPin, INPUT_PULLUP);
  pinMode(_buzzerPin, OUTPUT);

  matrix.begin();
  matrix.setBrightness(25);
  matrix.clear();
  matrix.show();

  randomSeed(analogRead(A0));
}

int SnakeGame::getPixel(int x, int y) {
  y = 7 - y;

  if (y % 2 == 0) {
    return y * 8 + x;
  } else {
    return y * 8 + (7 - x);
  }
}

int SnakeGame::getMiniCharIndex(char c) {
  if (c == 'H') return 0;
  if (c == 'I') return 1;
  if (c == 'T') return 2;
  if (c == 'U') return 3;
  if (c == 'N') return 4;
  if (c == 'V') return 5;
  if (c == 'E') return 6;
  if (c == 'R') return 7;
  if (c == 'S') return 8;
  return -1;
}

bool SnakeGame::getMiniTextPixel(const char* text, int x, int y) {
  int cursorX = 0;

  for (int i = 0; text[i] != '\0'; i++) {
    if (text[i] == ' ') {
      cursorX += 3;
      continue;
    }

    int index = getMiniCharIndex(text[i]);

    if (index >= 0) {
      if (x >= cursorX && x < cursorX + 4) {
        int col = x - cursorX;
        return bitRead(font4x4[index][y], 3 - col);
      }
      cursorX += 5;
    }
  }

  return false;
}

int SnakeGame::getMiniTextWidth(const char* text) {
  int width = 0;

  for (int i = 0; text[i] != '\0'; i++) {
    if (text[i] == ' ') {
      width += 3;
    } else {
      width += 5;
    }
  }

  return width;
}

void SnakeGame::scrollMiniText(const char* text, uint32_t color, int speedDelay) {
  int textWidth = getMiniTextWidth(text);

  for (int offset = 8; offset > -textWidth; offset--) {
    matrix.clear();

    for (int y = 0; y < 4; y++) {
      for (int x = 0; x < 8; x++) {
        int textX = x - offset;

        if (textX >= 0 && getMiniTextPixel(text, textX, y)) {
          matrix.setPixelColor(getPixel(x, y + 2), color);
        }
      }
    }

    matrix.show();
    delay(speedDelay);

    if (digitalRead(_leftBtnPin) == LOW || digitalRead(_rightBtnPin) == LOW) {
      return;
    }
  }
}

void SnakeGame::fireworks() {
  uint32_t colors[] = {
    matrix.Color(255, 0, 0),
    matrix.Color(0, 255, 0),
    matrix.Color(0, 0, 255),
    matrix.Color(255, 80, 0),
    matrix.Color(255, 0, 255),
    matrix.Color(0, 255, 255),
    matrix.Color(255, 255, 0)
  };

  for (int f = 0; f < 4; f++) {
    if (digitalRead(_leftBtnPin) == LOW || digitalRead(_rightBtnPin) == LOW) {
      return;
    }

    int cx = random(2, 6);
    int cy = random(2, 6);

    uint32_t c1 = colors[random(0, 7)];
    uint32_t c2 = colors[random(0, 7)];
    uint32_t c3 = colors[random(0, 7)];

    matrix.clear();
    matrix.setPixelColor(getPixel(cx, cy), c1);
    matrix.show();
    delay(120);

    matrix.clear();

    if (cx - 1 >= 0) matrix.setPixelColor(getPixel(cx - 1, cy), c1);
    if (cx + 1 <= 7) matrix.setPixelColor(getPixel(cx + 1, cy), c2);
    if (cy - 1 >= 0) matrix.setPixelColor(getPixel(cx, cy - 1), c3);
    if (cy + 1 <= 7) matrix.setPixelColor(getPixel(cx, cy + 1), c1);

    matrix.show();
    delay(150);

    matrix.clear();

    if (cx - 2 >= 0) matrix.setPixelColor(getPixel(cx - 2, cy), c1);
    if (cx + 2 <= 7) matrix.setPixelColor(getPixel(cx + 2, cy), c2);
    if (cy - 2 >= 0) matrix.setPixelColor(getPixel(cx, cy - 2), c3);
    if (cy + 2 <= 7) matrix.setPixelColor(getPixel(cx, cy + 2), c1);

    if (cx - 1 >= 0 && cy - 1 >= 0) matrix.setPixelColor(getPixel(cx - 1, cy - 1), c2);
    if (cx + 1 <= 7 && cy - 1 >= 0) matrix.setPixelColor(getPixel(cx + 1, cy - 1), c3);
    if (cx - 1 >= 0 && cy + 1 <= 7) matrix.setPixelColor(getPixel(cx - 1, cy + 1), c1);
    if (cx + 1 <= 7 && cy + 1 <= 7) matrix.setPixelColor(getPixel(cx + 1, cy + 1), c2);

    matrix.show();
    delay(180);

    matrix.clear();
    matrix.show();
    delay(100);
  }
}

void SnakeGame::drawDigit(int digit, uint32_t color) {
  matrix.clear();

  if (digit < 0 || digit > 9) return;

  for (int x = 0; x < 5; x++) {
    for (int y = 0; y < 7; y++) {
      if (bitRead(digitFont[digit][x], y)) {
        matrix.setPixelColor(getPixel(x + 1, y), color);
      }
    }
  }

  matrix.show();
}

void SnakeGame::showNumber(int number) {
  if (number == 0) {
    drawDigit(0, matrix.Color(0, 0, 255));
    delay(1200);
    return;
  }

  int digits[5];
  int count = 0;

  while (number > 0 && count < 5) {
    digits[count] = number % 10;
    number /= 10;
    count++;
  }

  for (int i = count - 1; i >= 0; i--) {
    drawDigit(digits[i], matrix.Color(0, 0, 255));
    delay(900);
    matrix.clear();
    matrix.show();
    delay(200);
  }
}

void SnakeGame::showStartScreen() {
  matrix.clear();

  matrix.setPixelColor(getPixel(3, 3), matrix.Color(0, 255, 0));
  matrix.setPixelColor(getPixel(4, 3), matrix.Color(0, 255, 0));
  matrix.setPixelColor(getPixel(3, 4), matrix.Color(0, 255, 0));
  matrix.setPixelColor(getPixel(4, 4), matrix.Color(0, 255, 0));

  matrix.show();
}

void SnakeGame::createFood() {
  bool valid = false;

  while (!valid) {
    foodX = random(0, 8);
    foodY = random(0, 8);
    valid = true;

    for (int i = 0; i < snakeLength; i++) {
      if (snakeX[i] == foodX && snakeY[i] == foodY) {
        valid = false;
      }
    }
  }
}

void SnakeGame::drawGame() {
  matrix.clear();

  matrix.setPixelColor(getPixel(foodX, foodY), matrix.Color(255, 0, 0));

  for (int i = 0; i < snakeLength; i++) {
    matrix.setPixelColor(getPixel(snakeX[i], snakeY[i]), matrix.Color(0, 255, 0));
  }

  matrix.show();
}

void SnakeGame::playSoundStart() {
  // Başlangıç melodisi (Super Mario benzeri)
  tone(_buzzerPin, 660, 100); delay(150);
  tone(_buzzerPin, 660, 100); delay(300);
  tone(_buzzerPin, 660, 100); delay(300);
  tone(_buzzerPin, 510, 100); delay(100);
  tone(_buzzerPin, 660, 100); delay(300);
  tone(_buzzerPin, 770, 100); delay(550);
  tone(_buzzerPin, 380, 100); delay(575);
}

void SnakeGame::playSoundEat() {
  // Kısa, tiz bir "bip" sesi
  tone(_buzzerPin, 1500, 50); 
  delay(50);
  noTone(_buzzerPin);
}

void SnakeGame::playSoundGameOver() {
  // Kalınlaşan oyun bitti sesi
  tone(_buzzerPin, 300, 250); delay(250);
  tone(_buzzerPin, 250, 250); delay(250);
  tone(_buzzerPin, 200, 400); delay(400);
  noTone(_buzzerPin);
}

void SnakeGame::resetGame() {
  snakeLength = 3;
  moveDelay = 400;
  score = 0;

  snakeX[0] = 4;
  snakeY[0] = 4;
  snakeX[1] = 3;
  snakeY[1] = 4;
  snakeX[2] = 2;
  snakeY[2] = 4;

  direction = 1;

  createFood();
  drawGame();
}

void SnakeGame::showGameOver() {
  playSoundGameOver();
  matrix.clear();

  for (int i = 0; i < 64; i++) {
    matrix.setPixelColor(i, matrix.Color(255, 0, 0));
  }

  matrix.show();
  delay(700);

  showNumber(score);

  gameStarted = false;
}

void SnakeGame::readButtons() {
  static bool leftPressed = false;
  static bool rightPressed = false;

  if (digitalRead(_leftBtnPin) == LOW && !leftPressed) {
    if (direction == 1 || direction == 3) {
      direction = 0; // Yukarı
    } else {
      direction = 3; // Sol
    }
    leftPressed = true;
  }

  if (digitalRead(_leftBtnPin) == HIGH) {
    leftPressed = false;
  }

  if (digitalRead(_rightBtnPin) == LOW && !rightPressed) {
    if (direction == 1 || direction == 3) {
      direction = 2; // Aşağı
    } else {
      direction = 1; // Sağ
    }
    rightPressed = true;
  }

  if (digitalRead(_rightBtnPin) == HIGH) {
    rightPressed = false;
  }
}

void SnakeGame::moveSnake() {
  int newHeadX = snakeX[0];
  int newHeadY = snakeY[0];

  if (direction == 0) newHeadY--;
  else if (direction == 1) newHeadX++;
  else if (direction == 2) newHeadY++;
  else if (direction == 3) newHeadX--;

  // Duvara çarpma kontrolü
  if (newHeadX < 0 || newHeadX > 7 || newHeadY < 0 || newHeadY > 7) {
    showGameOver();
    return;
  }

  // Kendine çarpma kontrolü
  for (int i = 0; i < snakeLength; i++) {
    if (snakeX[i] == newHeadX && snakeY[i] == newHeadY) {
      showGameOver();
      return;
    }
  }

  // Vücudu takip ettir
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  // Yeni kafayı ekle
  snakeX[0] = newHeadX;
  snakeY[0] = newHeadY;

  // Yem yeme durumu
  if (newHeadX == foodX && newHeadY == foodY) {
    score++;
    playSoundEat();

    if (snakeLength < 63) {
      snakeLength++;
    }

    createFood();

    moveDelay -= 10;
    if (moveDelay < 120) moveDelay = 120;
  }

  drawGame();
}

void SnakeGame::update() {
  if (!gameStarted) {
    scrollMiniText("HITIT UNIVERSITESI", matrix.Color(255, 80, 0), 120);
    fireworks();

    if (digitalRead(_leftBtnPin) == LOW || digitalRead(_rightBtnPin) == LOW) {
      delay(250); // Buton sıçramasını (debounce) önlemek için kısa bekleme
      playSoundStart();
      resetGame();
      gameStarted = true;
      lastMoveTime = millis();
    }

    return;
  }

  readButtons();

  if (millis() - lastMoveTime > moveDelay) {
    lastMoveTime = millis();
    moveSnake();
  }
}
