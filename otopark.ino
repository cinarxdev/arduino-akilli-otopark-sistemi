#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo bariyer;

#define trig1 2
#define echo1 3

#define trig2 4
#define echo2 5

#define trig3 6
#define echo3 7

#define servoPin 9

int aracSayisi = 0;
int maxArac = 20;

enum State {IDLE, GIRIS_BEKLE, CIKIS_BEKLE};
State state = IDLE;

unsigned long lastTriggerTime = 0;
const int debounceTime = 600;

long mesafe(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long sure = pulseIn(echo, HIGH, 30000);
  return sure * 0.034 / 2;
}

void setup() {
  Serial.begin(9600);

  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);

  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);

  pinMode(trig3, OUTPUT);
  pinMode(echo3, INPUT);

  bariyer.attach(servoPin);
  bariyer.write(0);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Otopark Sistem");
  delay(1500);
  lcd.clear();
}

void loop() {

  long m1 = mesafe(trig1, echo1);
  long m2 = mesafe(trig2, echo2);
  long m3 = mesafe(trig3, echo3);

  unsigned long now = millis();

  Serial.print("S1:");
  Serial.print(m1);
  Serial.print(" S2:");
  Serial.print(m2);
  Serial.print(" S3:");
  Serial.println(m3);


  if (state == IDLE &&
      m1 > 0 && m1 < 15 &&
      aracSayisi < maxArac &&
      now - lastTriggerTime > debounceTime) {

    Serial.println("GIRIS ALGILANDI");
    bariyer.write(90);

    state = GIRIS_BEKLE;
    lastTriggerTime = now;
  }

  if (state == GIRIS_BEKLE &&
      m2 > 0 && m2 < 15 &&
      now - lastTriggerTime > debounceTime) {

    aracSayisi++;
    Serial.println("ARAC GECTI +1");

    bariyer.write(0);
    state = IDLE;
    lastTriggerTime = now;
  }


  if (state == IDLE &&
      m3 > 0 && m3 < 15 &&
      now - lastTriggerTime > debounceTime) {

    Serial.println("CIKIS ALGILANDI");
    bariyer.write(90);

    state = CIKIS_BEKLE;
    lastTriggerTime = now;
  }

  if (state == CIKIS_BEKLE &&
      m3 > 20 &&
      now - lastTriggerTime > debounceTime) {

    if (aracSayisi > 0) aracSayisi--;
    Serial.println("ARAC CIKTI -1");

    bariyer.write(0);
    state = IDLE;
    lastTriggerTime = now;
  }


  lcd.setCursor(0,0);
  lcd.print("Otopark       ");

  lcd.setCursor(0,1);
  lcd.print(aracSayisi);
  lcd.print("/");
  lcd.print(maxArac);
  lcd.print("     ");

  delay(120);
}