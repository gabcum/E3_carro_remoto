/*
  MANDO CONTROLADOR - Transmisor
*/

#include <SPI.h>
#include <RF24.h>

//  Pines NRF24L01
#define CE_PIN 7
#define CSN_PIN 8
RF24 radio(CE_PIN, CSN_PIN);

const byte DIRECCION[6] = "CARRO"; // Canal Identificador

//  Pines del Joystick
#define PIN_X A0 // Eje horizontal -> giro (izq/der)
#define PIN_Y A1 // Eje vertical   -> avance/retroceso

//  Calibración
const int CENTRO = 512;
const int ZONA_MUERTA = 20;

struct DatosControl
{
  int x;
  int y;
};

DatosControl datos;

void setup()
{
  Serial.begin(9600);
  // Setup Varios de NRF
  radio.begin();
  radio.openWritingPipe(DIRECCION);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.stopListening();
}

int procesarEje(int lectura)
{
  int valor = lectura - CENTRO;
  if (abs(valor) < ZONA_MUERTA)
    valor = 0;
  valor = map(valor, -512, 511, -255, 255);
  return constrain(valor, -255, 255);
}

void loop()
{
  datos.x = procesarEje(analogRead(PIN_X));
  datos.y = procesarEje(analogRead(PIN_Y));

  radio.write(&datos, sizeof(datos));

  Serial.print("X: ");
  Serial.print(datos.x);
  Serial.print("  Y: ");
  Serial.println(datos.y);

  delay(50);
}
