#include <Servo.h>

Servo myServo; 

// Pin Tanımlamaları
const int joyPinX = A0;   // Joystick X ekseni
const int servoPin = 9;   // Servo'nun bağlı olduğu pin

// Yavaşlatma için değişkenler
int currentAngle = 90;      // Servo'nun şu anki pozisyonu (90'da başlasın)
const int stepValue = 1;    // Her döngüde kaç derece hareket edilecek (1° ideal)
const int controlDelay = 20; // Her adım arasındaki bekleme süresi (milisaniye cinsinden)

void setup() {
  myServo.attach(servoPin);
  myServo.write(currentAngle); // Servo'yu başlangıç konumuna getir
}

void loop() {
  // 1. Joystick X Eksenini Oku
  int joyValX = analogRead(joyPinX);
  
  // 2. Analog Değeri Hedef Açısına Çevir (0-180 Aralığında)
  int targetAngle = map(joyValX, 0, 1023, 0, 180); 
  
  // 3. Yavaş Geçiş (Ramping) Mantığı:
  
  if (currentAngle < targetAngle) {
    // Eğer mevcut açı hedeften küçükse, açıyı artır (İlerle)
    currentAngle += stepValue; 
  } 
  else if (currentAngle > targetAngle) {
    // Eğer mevcut açı hedeften büyükse, açıyı azalt (Gerile)
    currentAngle -= stepValue; 
  }
  
  // Not: currentAngle == targetAngle ise hiçbir şey yapmaz, motor durur.
  
  // 4. Servo Motoru Yeni Konumuna Taşı
  myServo.write(currentAngle);
  
  // 5. Hız Kontrolü İçin Bekleme
  delay(controlDelay); // Bu delay, hareketin ne kadar yavaş olacağını belirler
}