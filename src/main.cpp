#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 48
#define NUM_LEDS 1  // Cambia si tienes más LEDs

// Inicializar la tira NeoPixel
Adafruit_NeoPixel pixels(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  pixels.begin();  // Inicializar NeoPixel
  pixels.setBrightness(50); // Opcional: ajustar brillo (0-255)
  Serial.println("NeoPixel listo!");
}

void loop() {
  // Encender LED en color ROJO
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));
  pixels.show();
  Serial.println("ROJO");
  delay(500);

  // Apagar LED
  pixels.clear();  // Pone todos los LEDs a 0 (apagado)
  pixels.show();
  Serial.println("APAGADO");
  delay(500);
  
  // Verde
  pixels.setPixelColor(0, pixels.Color(0, 255, 0));
  pixels.show();
  Serial.println("VERDE");
  delay(500);

  // Apagar LED
  pixels.clear();  // Pone todos los LEDs a 0 (apagado)
  pixels.show();
  Serial.println("APAGADO");
  delay(500);
  
  // Azul
  pixels.setPixelColor(0, pixels.Color(0, 0, 255));
  pixels.show();
  Serial.println("AZUL");
  delay(500);

  // Apagar LED
  pixels.clear();  // Pone todos los LEDs a 0 (apagado)
  pixels.show();
  Serial.println("APAGADO");
  delay(500);
  
  // Blanco
  pixels.setPixelColor(0, pixels.Color(255, 255, 255));
  pixels.show();
  Serial.println("BLANCO");
  delay(500);

  // Apagar LED
  pixels.clear();  // Pone todos los LEDs a 0 (apagado)
  pixels.show();
  Serial.println("APAGADO");
  delay(500);
}