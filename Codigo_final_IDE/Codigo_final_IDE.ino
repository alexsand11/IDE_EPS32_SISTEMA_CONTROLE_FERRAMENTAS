// ==============================================
// SISTEMA RFID SIMPLIFICADO - SEM TRAVAMENTO
// ==============================================

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define RST_PIN 4
#define SS_PIN 5
#define RELE_PIN 13

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x3F, 16, 2);

// Lista de usuários
struct Usuario {
char uid[20];
char nome[11];
char cargo[11];
};

Usuario usuarios[] = {
{"CDEDB6EB", "Alex", "Eletrica"},
{"89E12239", "Maria", "Mecanica"}
};

const int NUM_USUARIOS = 2;

void setup() {
Serial.begin(115200);
delay(1000);

Serial.println("=== SISTEMA RFID ===");

SPI.begin();
Wire.begin();
mfrc522.PCD_Init();

pinMode(RELE_PIN, OUTPUT);
digitalWrite(RELE_PIN, HIGH); // Solenoide DESLIGADA

lcd.init();
lcd.backlight();
lcd.clear();
lcd.setCursor(0, 0);
lcd.print("Sistema OK");
delay(1500);

lcd.clear();
lcd.print("Aproxime o");
lcd.setCursor(0, 1);
lcd.print("cracha");

Serial.println("Sistema pronto!");
}

void loop() {
// SEMPRE verifica RFID, independente do estado
if (mfrc522.PICC_IsNewCardPresent()) {
if (mfrc522.PICC_ReadCardSerial()) {
processarCartao();
mfrc522.PICC_HaltA();
mfrc522.PCD_StopCrypto1();
}
}

delay(100);
}

void processarCartao() {
// Extrai UID
String uid = "";
for (byte i = 0; i < mfrc522.uid.size; i++) {
if (mfrc522.uid.uidByte[i] < 0x10) uid += "0";
uid += String(mfrc522.uid.uidByte[i], HEX);
}
uid.toUpperCase();

Serial.print("UID: ");
Serial.println(uid);

// Verifica na lista
bool encontrado = false;
char nome[11] = "";
char cargo[11] = "";

for (int i = 0; i < NUM_USUARIOS; i++) {
if (uid == usuarios[i].uid) {
strcpy(nome, usuarios[i].nome);
strcpy(cargo, usuarios[i].cargo);
encontrado = true;
break;
}
}

if (encontrado) {
// USUÁRIO RECONHECIDO
lcd.clear();
lcd.print(nome);
lcd.setCursor(0, 1);
lcd.print(cargo);

Serial.print("Acesso: ");
Serial.print(nome);
Serial.print(" - ");
Serial.println(cargo);

delay(1500);

// Abre solenoide
lcd.clear();
lcd.print("Armario");
lcd.setCursor(0, 1);
lcd.print("ABERTO!");

digitalWrite(RELE_PIN, LOW); // ATIVA solenoide
delay(5000); // Mantém aberto 5s
digitalWrite(RELE_PIN, HIGH); // DESATIVA

lcd.clear();
lcd.print("Armario");
lcd.setCursor(0, 1);
lcd.print("fechado");

delay(1000);

} else {
// USUÁRIO DESCONHECIDO
lcd.clear();
lcd.print("Usuario");
lcd.setCursor(0, 1);
lcd.print("desconhecido");

Serial.print("Negado: ");
Serial.println(uid);

delay(1500);
}

// SEMPRE volta para estado inicial após processar
lcd.clear();
lcd.print("Aproxime o");
lcd.setCursor(0, 1);
lcd.print("cracha");

Serial.println("Pronto para proxima leitura");
}
