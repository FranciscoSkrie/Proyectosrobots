#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9,10);

const byte direccion[6]="AUTO";

struct Datos{
  byte angulo;
  byte motor;
};

Datos datos;

const int pinPot=A0;
const int boton=4;

void setup(){

  Serial.begin(9600);

  delay(1000);

  Serial.println("CONTROL INICIADO");

  pinMode(boton,INPUT_PULLUP);

  radio.begin();

  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(100);

  radio.openWritingPipe(direccion);

  radio.stopListening();
}

void loop(){

  // SOLO SERVO
  int valorPot=analogRead(pinPot);

  datos.angulo=map(
      valorPot,
      0,
      1023,
      0,
      180
  );

  // SOLO MOTOR
  // Pulsador entre pin4 y GND

  if(digitalRead(boton)==LOW)
      datos.motor=0;
  else
      datos.motor=1;

  bool ok=
  radio.write(
      &datos,
      sizeof(datos)
  );

  Serial.print("Servo:");

  Serial.print(datos.angulo);

  Serial.print(" Motor:");

  Serial.print(datos.motor);

  Serial.print(" TX:");

  Serial.println(ok);

  delay(50);

}