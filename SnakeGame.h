#ifndef SNAKEGAME_H
#define SNAKEGAME_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

class SnakeGame {
public:
  SnakeGame(uint8_t pin, uint8_t numPixels, uint8_t leftBtnPin, uint8_t rightBtnPin, uint8_t buzzerPin);
  void begin();
  void update();

private:
  uint8_t _pin;
  uint8_t _numPixels;
  uint8_t _leftBtnPin;
  uint8_t _rightBtnPin;
  uint8_t _buzzerPin;

  Adafruit_NeoPixel matrix;

  int snakeX[64];
  int snakeY[64];
  int snakeLength;

  int foodX;
  int foodY;

  int direction;

  unsigned long lastMoveTime;
  int moveDelay;

  int score;
  bool gameStarted;

  // Yardımcı fonksiyonlar
  int getPixel(int x, int y);
  int getMiniCharIndex(char c);
  bool getMiniTextPixel(const char* text, int x, int y);
  int getMiniTextWidth(const char* text);
  void scrollMiniText(const char* text, uint32_t color, int speedDelay);
  void fireworks();
  void drawDigit(int digit, uint32_t color);
  void showNumber(int number);
  void showStartScreen();
  void createFood();
  void drawGame();
  void resetGame();
  void showGameOver();
  void readButtons();
  void moveSnake();

  // Ses efektleri
  void playSoundStart();
  void playSoundEat();
  void playSoundGameOver();
};

#endif
