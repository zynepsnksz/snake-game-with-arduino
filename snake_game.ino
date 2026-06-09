#include "SnakeGame.h"

// Pin tanımlamaları
#define PIN_MATRIX 6
#define NUMPIXELS 64

#define LEFT_BUTTON 2
#define RIGHT_BUTTON 3

// Buzzer için kullanacağınız PWM destekli bir pini belirleyin (Örnek: 4)
#define BUZZER_PIN 4

// SnakeGame sınıfından bir oyun nesnesi (game) oluşturuyoruz
SnakeGame game(PIN_MATRIX, NUMPIXELS, LEFT_BUTTON, RIGHT_BUTTON, BUZZER_PIN);

void setup() {
  // Oyun kütüphanesini başlat, pinleri ayarla ve matrix'i temizle
  game.begin();
}

void loop() {
  // Oyunun tüm mantığını yöneten güncelleme döngüsü
  game.update();
}
