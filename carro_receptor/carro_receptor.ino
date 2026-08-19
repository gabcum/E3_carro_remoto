/*
  CARRO - Receptor
*/

#include <SPI.h>
#include <RF24.h>

// --- Pines NRF24L01 ---
#define CE_PIN 7
#define CSN_PIN 8
RF24 radio(CE_PIN, CSN_PIN);

const byte DIRECCION[6] = "CARRO"; // Canal Identificador

// --- Pines L298N ---
// Motor IZQUIERDO
#define ENA 9 // PWM
#define IN1 2
#define IN2 3
// Motor DERECHO
#define ENB 10 // PWM
#define IN3 4
#define IN4 5

struct DatosControl
{
  int x;
  int y;
};

DatosControl datos;

unsigned long ultimoPaquete = 0;
const unsigned long TIEMPO_LIMITE = 500; // ms sin señal antes de frenar (failsafe)

void setup()
{
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  detenerMotores();

  radio.begin();
  radio.openReadingPipe(0, DIRECCION);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.startListening();

  datos.x = 0;
  datos.y = 0;
}

void loop()
{
  if (radio.available())
  {
    radio.read(&datos, sizeof(datos));
    ultimoPaquete = millis();
  }

  // Detener carro si la señal falla
  if (millis() - ultimoPaquete > TIEMPO_LIMITE)
  {
    detenerMotores();
    return;
  }

  // Izquierda: motor derecho avanza, izquierdo retrocede (y viceversa para derecha)
  int velIzquierda = datos.y + datos.x;
  int velDerecha = datos.y - datos.x;

  velIzquierda = constrain(velIzquierda, -255, 255);
  velDerecha = constrain(velDerecha, -255, 255);

  moverMotor(velIzquierda, IN1, IN2, ENA);
  moverMotor(velDerecha, IN3, IN4, ENB);
}

void moverMotor(int velocidad, int pinA, int pinB, int pinEnable)
{
  if (velocidad > 0)
  {
    digitalWrite(pinA, HIGH);
    digitalWrite(pinB, LOW);
  }
  else if (velocidad < 0)
  {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, HIGH);
  }
  else
  {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, LOW);
  }
  analogWrite(pinEnable, abs(velocidad));
}

void detenerMotores()
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
