
#include <Arduino.h>
#include <LiquidCrystal.h>

#define rs 22
#define en 23
#define d0 12
#define d1 13
#define d2 14
#define d3 27

#define d4 5
#define d5 18
#define d6 19
#define d7 21
LiquidCrystal lcd(rs, en, d0, d1, d2, d3, d4, d5, d6, d7);

#define PTCM1 34 //rojo
#define PTCM2 35 // verde
#define PTCM3 32 //azul

// Definir los pines PWM 
#define ROJO_PIN 9
#define VERDE_PIN 10
#define AZUL_PIN 11

uint8_t intensidadAzul = 0;
uint8_t intensidadRojo = 0;
uint8_t intensidadVerde = 0;

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Rojo: Verde: Azul:");

  pinMode(PTCM1, INPUT);
  pinMode(PTCM2, INPUT);
  pinMode(PTCM3, INPUT);

  pinMode(ROJO_PIN, OUTPUT); 
  pinMode(VERDE_PIN, OUTPUT); 
  pinMode(AZUL_PIN, OUTPUT);  
}

void loop() {
  // potenciometros
  int valorPot1 = analogRead(PTCM1);
  int valorPot2 = analogRead(PTCM2);
  int valorPot3 = analogRead(PTCM3); 

  // Mapear los valores de las leds
  intensidadRojo = map(valorPot1, 0, 4095, 0, 255);
  intensidadVerde = map(valorPot2, 0, 4095, 0, 255);
  intensidadAzul = map(valorPot3, 0, 4095, 0, 255);  

  // SEÑAL PWN
  analogWrite(ROJO_PIN, intensidadRojo);
  analogWrite(VERDE_PIN, intensidadVerde);
  analogWrite(AZUL_PIN, intensidadAzul);

  Serial.print("Rojo: ");
  Serial.print(intensidadRojo);
  Serial.print(" | Verde: ");
  Serial.print(intensidadVerde);
  Serial.print(" | Azul: ");
  Serial.println(intensidadAzul);

  if (Serial.available() > 0) {
    char datoRecibido = Serial.read();

    if (datoRecibido == '+') {
      if (intensidadAzul < 255) { 
        intensidadAzul++;
      }
    } else if (datoRecibido == '-') {
      if (intensidadAzul > 0) { 
        intensidadAzul--;
      }
    }
  }

  // Limpiar pantalla
  lcd.setCursor(0, 1);
  lcd.print("    "); // Limpiar línea
  lcd.setCursor(0, 1);
  lcd.print(intensidadRojo);

  lcd.setCursor(6, 1);
  lcd.print("    "); // Limpiar línea
  lcd.setCursor(6, 1);
  lcd.print(intensidadVerde);

  lcd.setCursor(12, 1);
  lcd.print("    "); // Limpiar línea
  lcd.setCursor(12, 1);
  lcd.print(intensidadAzul);

  delay(100); 
}
