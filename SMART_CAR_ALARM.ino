#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

// LED & Buzzer
int ledKiri = 12;
int ledKanan = 34;
// int lampuPutih = 25;
int buzzer = 13;

// Pin motor yang digunakan 
int motorKanan1 = 33;
int motorKanan2 = 32;
int motorKiri1 = 27;
int motorKiri2 = 26;

void setup() {
  Serial.begin(9600);
  SerialBT.begin("UBAH NAMA KALIAN");  // Nama Bluetooth ESP32

  pinMode(motorKanan1, OUTPUT);
  pinMode(motorKanan2, OUTPUT);
  pinMode(motorKiri1, OUTPUT);
  pinMode(motorKiri2, OUTPUT);
  pinMode(ledKanan, OUTPUT);
  pinMode(ledKiri, OUTPUT);
  pinMode(lampuPutih, OUTPUT);
  pinMode(buzzer, OUTPUT);

  stopMotor();  // Awal berhenti
}

void loop() {
  if (SerialBT.available()) {
    String cmd = SerialBT.readStringUntil('\n');
    cmd.trim();

    Serial.print("Perintah diterima: ");
    Serial.println(cmd);

    if (cmd == "maju") {
      maju();
    } else if (cmd == "mundur") {
      mundur();
    } else if (cmd == "kanan") {
      kanan();
    } else if (cmd == "kiri") {
      kiri();
    } else if (cmd == "stop") {
      stopMotor();
    } else if (cmd == "klakson") {
      klakson();
    } else if (cmd == "alarm") {
      alarm();
    } else if (cmd == "lampu nyala") {
      digitalWrite(lampuPutih, HIGH);
    } else if (cmd == "lampu mati") {
      digitalWrite(lampuPutih, LOW);
    }
  }
}

// ================= FUNGSI GERAK =================

void maju() {
  digitalWrite(motorKanan1, HIGH);
  digitalWrite(motorKanan2, LOW);
  digitalWrite(motorKiri1, HIGH);
  digitalWrite(motorKiri2, LOW);
  digitalWrite(ledKanan, LOW);
  digitalWrite(ledKiri, LOW);
  delay(3000);
  stopMotor();
}

void mundur() {
  digitalWrite(motorKanan1, LOW);
  digitalWrite(motorKanan2, HIGH);
  delay(200);
  digitalWrite(motorKiri1, LOW);
  digitalWrite(motorKiri2, HIGH);
  digitalWrite(ledKanan, HIGH);
  digitalWrite(ledKiri, LOW);
  delay(100);
  digitalWrite(ledKanan, LOW);
  digitalWrite(ledKiri, LOW);
  delay(3000);
  stopMotor();
}

void kanan() {
  digitalWrite(ledKanan, HIGH);
  digitalWrite(ledKiri, LOW);
  delay(100);
  digitalWrite(motorKanan1, HIGH);
  digitalWrite(motorKanan2, LOW);
  digitalWrite(motorKiri1, LOW);
  digitalWrite(motorKiri2, HIGH);
  delay(500);
}

void kiri() {
  digitalWrite(ledKanan, LOW);
  digitalWrite(ledKiri, HIGH);
  delay(300);
  digitalWrite(motorKanan1, LOW);
  digitalWrite(motorKanan2, HIGH);
  digitalWrite(motorKiri1, HIGH);
  digitalWrite(motorKiri2, LOW);
  delay(500);
}

void stopMotor() {
  digitalWrite(motorKanan1, LOW);
  digitalWrite(motorKanan2, LOW);
  digitalWrite(motorKiri1, LOW);
  digitalWrite(motorKiri2, LOW);
  digitalWrite(ledKanan, LOW);
  digitalWrite(ledKiri, LOW);
}

// ================= FUNGSI BUNYI =================

// Klakson (bunyi 3 kali)
void klakson() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer, LOW);
    delay(200);
  }
}

// Alarm (bunyi panjang berulang)
void alarm() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(buzzer, HIGH);
    delay(500);
    digitalWrite(buzzer, LOW);
    delay(300);
  }
}