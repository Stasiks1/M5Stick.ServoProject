#include <M5StickCPlus.h>

float accX, accY, accZ;

int LastAngle = 90;

int liveDistance = 100;

unsigned long lastBeepTime = 0;

void setup() {
  M5.begin();
  M5.IMU.Init();
  M5.Lcd.setRotation(3);
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextColor(GREEN, BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(10,10);
  M5.Lcd.print("Hello, User!");
  Serial2.begin(9600, SERIAL_8N1, 0, 26);
}

void loop() {
  M5.Beep.update();
  int beepInterval = 0;

if (Serial2.available() > 0) {
    liveDistance = Serial2.read();
    M5.Lcd.fillCircle(225, 12, 4, GREEN);
} else {
    M5.Lcd.fillCircle(225, 12, 4, BLACK);
}
if (liveDistance > 0 && liveDistance < 15) {
  beepInterval = 80;
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(10, 40);
  M5.Lcd.setTextColor(RED, BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.printf("EMERGENCY BRAKE!, Distance: %d cm", liveDistance);
  delay(30);
}
else if (liveDistance >= 15 && liveDistance < 40) {
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(10,40);
  M5.Lcd.setTextColor(YELLOW, BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.printf("CAUTION!, Distance: %d cm", liveDistance);
  delay(30);
  beepInterval = 400;
}
else if(liveDistance >= 40) {
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(10,40);
  M5.Lcd.setTextColor(GREEN, BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.printf("CLEAR, Distance: %d cm", liveDistance);
  delay(30);
  beepInterval = 0;
}
if (beepInterval > 0 && (millis() - lastBeepTime >= beepInterval)) {
    lastBeepTime = millis();
    M5.Beep.tone(3500, 40);
}
  M5.IMU.getAccelData(&accX, &accY, &accZ);
  accX = accX * 100;
  int angle = map(accX, -50, 50, 45, 135);
  angle = constrain(angle, 45, 135);
  delay(30);
  M5.update();
  if (abs(angle - LastAngle) > 3) {
    Serial2.write(angle);
    LastAngle = angle;

  }
}
