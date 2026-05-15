# Informe — Control de NeoPixel con ESP32

## Introducción

En este programa se utiliza una placa ESP32 junto con un LED NeoPixel RGB conectado al pin GPIO 48.  
El objetivo del código es encender el LED en diferentes colores (rojo, verde, azul y blanco) de forma secuencial, apagándolo entre cada cambio.

La librería utilizada es:

- Adafruit NeoPixel Library

---

# Código fuente

```cpp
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
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  delay(500);

  // Verde
  pixels.setPixelColor(0, pixels.Color(0, 255, 0));
  pixels.show();
  Serial.println("VERDE");
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  delay(500);

  // Azul
  pixels.setPixelColor(0, pixels.Color(0, 0, 255));
  pixels.show();
  Serial.println("AZUL");
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  delay(500);

  // Blanco
  pixels.setPixelColor(0, pixels.Color(255, 255, 255));
  pixels.show();
  Serial.println("BLANCO");
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  delay(500);
}
```

---

# Explicación del código

## Inclusión de librerías

```cpp
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
```

- `Arduino.h` permite utilizar las funciones básicas de Arduino.
- `Adafruit_NeoPixel.h` proporciona las funciones necesarias para controlar LEDs NeoPixel RGB.

---

## Definición de constantes

```cpp
#define LED_PIN 48
#define NUM_LEDS 1
```

- `LED_PIN` indica el pin GPIO utilizado.
- `NUM_LEDS` especifica cuántos LEDs hay conectados.

---

## Creación del objeto NeoPixel

```cpp
Adafruit_NeoPixel pixels(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
```

Se crea el objeto `pixels` indicando:

- Número de LEDs.
- Pin de conexión.
- Formato de color GRB.
- Frecuencia de comunicación de 800 KHz.

---

## Función setup()

```cpp
void setup()
```

Esta función se ejecuta una sola vez al iniciar el programa.

### Inicialización del puerto serie

```cpp
Serial.begin(115200);
```

Permite enviar mensajes al monitor serie.

---

### Inicialización del NeoPixel

```cpp
pixels.begin();
```

Inicializa la comunicación con el LED RGB.

---

### Ajuste del brillo

```cpp
pixels.setBrightness(50);
```

Controla la intensidad luminosa del LED.

El valor puede ir de:

- `0` → apagado
- `255` → brillo máximo

---

## Función loop()

```cpp
void loop()
```

Se ejecuta continuamente en un bucle infinito.

---

## Encendido de colores

### Rojo

```cpp
pixels.setPixelColor(0, pixels.Color(255, 0, 0));
```

- Rojo = 255
- Verde = 0
- Azul = 0

---

### Verde

```cpp
pixels.setPixelColor(0, pixels.Color(0, 255, 0));
```

---

### Azul

```cpp
pixels.setPixelColor(0, pixels.Color(0, 0, 255));
```

---

### Blanco

```cpp
pixels.setPixelColor(0, pixels.Color(255, 255, 255));
```

Se activan los tres colores simultáneamente.

---

## Actualización del LED

```cpp
pixels.show();
```

Envía los datos al NeoPixel para aplicar el cambio.

---

## Apagado del LED

```cpp
pixels.clear();
pixels.show();
```

- `clear()` borra el color almacenado.
- `show()` actualiza físicamente el LED.

---

## Retardo temporal

```cpp
delay(500);
```

Detiene el programa durante 500 ms.

---

# Diagrama de flujo

```text
┌───────────────┐
│   INICIO      │
└──────┬────────┘
       │
       ▼
┌─────────────────────┐
│ Inicializar Serial  │
│ y NeoPixel          │
└────────┬────────────┘
         │
         ▼
┌─────────────────────┐
│ Encender ROJO       │
└────────┬────────────┘
         │
         ▼
┌─────────────────────┐
│ Esperar 500 ms      │
└────────┬────────────┘
         │
         ▼
┌─────────────────────┐
│ Apagar LED          │
└────────┬────────────┘
         │
         ▼
┌─────────────────────┐
│ Esperar 500 ms      │
└────────┬────────────┘
         │
         ▼
      (Repetir)
```

El mismo proceso se repite para verde, azul y blanco.

---

# Diagrama de tiempos

```text
Tiempo →

ROJO      ────────
           500 ms

APAGADO            ────────
                    500 ms

VERDE                        ────────
                              500 ms

APAGADO                                  ────────
                                          500 ms

AZUL                                                ────────
                                                     500 ms

APAGADO                                                             ────────
                                                                     500 ms

BLANCO                                                                            ────────
                                                                                   500 ms

APAGADO                                                                                          ────────
                                                                                                  500 ms
```

---

# Tiempo libre del procesador

## ¿Cuál es el tiempo libre que tiene el procesador?

El programa utiliza continuamente instrucciones:

```cpp
delay(500);
```

Cada llamada a `delay(500)` bloquea la ejecución durante:

```text
500 ms = 0.5 s
```

En un ciclo completo existen:

- 4 colores encendidos.
- 4 apagados.

Total de retardos:

```text
8 × 500 ms = 4000 ms = 4 s
```

Por tanto:

- El microcontrolador permanece prácticamente todo el tiempo esperando dentro de `delay()`.
- El tiempo ocupado ejecutando instrucciones es muy pequeño (microsegundos o pocos milisegundos).
- El tiempo libre aproximado del procesador es cercano al 100%.

Más concretamente:

- Tiempo total del ciclo ≈ 4 segundos.
- Tiempo real de procesamiento ≈ pocos ms.
- Tiempo libre ≈ 99% del tiempo.

---

# Conclusiones

El programa demuestra el funcionamiento básico de un LED NeoPixel RGB utilizando una ESP32.

Características principales:

- Control de colores RGB.
- Uso de retardos temporales.
- Comunicación mediante la librería NeoPixel.
- Visualización del estado por monitor serie.

Además, se observa que el procesador permanece la mayor parte del tiempo inactivo debido al uso de `delay()`, lo que simplifica la programación aunque bloquea otras tareas concurrentes.