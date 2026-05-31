
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

RF24 radio(9,10);

Servo direccionServo;

const byte direccion[6]="AUTO";

struct Datos{
  byte angulo;
  byte motor;
};

Datos datos;

const int pinMotor=7;
const int pinServo=2;

void setup(){

  Serial.begin(9600);

  delay(1000);

  Serial.println("AUTITO INICIADO");

  pinMode(
      pinMotor,
      OUTPUT
  );

  digitalWrite(
      pinMotor,
      LOW
  );

  direccionServo.attach(
      pinServo
  );

  radio.begin();

  radio.setPALevel(
      RF24_PA_MIN
  );

  radio.setDataRate(
      RF24_250KBPS
  );

  radio.setChannel(
      100
  );

  radio.openReadingPipe(
      0,
      direccion
  );

  radio.startListening();

}

void loop(){

 if(
      radio.available()
 ){

    radio.read(
        &datos,
        sizeof(datos)
    );

    direccionServo.write(
        datos.angulo
    );

    if(
       datos.motor==1
    ){

      digitalWrite(
          pinMotor,
          HIGH
      );

    }
    else{

      digitalWrite(
          pinMotor,
          LOW
      );

    }

    Serial.print(
      "Servo:"
    );

    Serial.print(
      datos.angulo
    );

    Serial.print(
      " Motor:"
    );

    Serial.println(
      datos.motor
    );

 }

}