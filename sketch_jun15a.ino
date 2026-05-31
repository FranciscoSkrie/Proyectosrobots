

#include <Servo.h>
// Declaramos los objetos Servo
Servo servoGrua;
Servo servoBrazo;
Servo servoCodo;
Servo servoMano;
// Pines de los servos
const int pinServoGrua = 2;
const int pinServoBrazo = 3;
const int pinServoCodo = 4;
const int pinServoMano = 5;
// Pines de los joysticks
const int pinJoy1X = A0;
const int pinJoy1Y = A1;
const int pinJoy1Boton = 6;
const int pinJoy2X = A2;
const int pinJoy2Y = A3;
const int pinJoy2Boton = 7;
void setup() {
// Adjuntamos los servos a los pines
servoGrua.attach(pinServoGrua);
servoBrazo.attach(pinServoBrazo);
servoCodo.attach(pinServoCodo);
servoMano.attach(pinServoMano);
// Configuramos los pines de los botones de los joysticks como entrada
pinMode(pinJoy1Boton, INPUT_PULLUP);
pinMode(pinJoy2Boton, INPUT_PULLUP);
}
void loop() {
// Leer valores de los joysticks
int joy1XVal = analogRead(pinJoy1X);
int joy1YVal = analogRead(pinJoy1Y);
int joy2XVal = analogRead(pinJoy2X);
int joy2YVal = analogRead(pinJoy2Y);
// Mapear valores de los joysticks a ángulos de los servos
int gruaAngle = map(joy1XVal, 0, 1023, 0, 180);
int brazoAngle = map(joy1YVal, 0, 1023, 0, 180);
int codoAngle = map(joy2XVal, 0, 1023, 0, 180);
int manoAngle = map(joy2YVal, 0, 1023, 0, 180);
// Mover los servos
servoGrua.write(gruaAngle);
servoBrazo.write(brazoAngle);
servoCodo.write(codoAngle);
servoMano.write(manoAngle);
// Leer el estado de los botones (si se necesita alguna acción específica)
bool joy1BotonPressed = digitalRead(pinJoy1Boton) == LOW;
bool joy2BotonPressed = digitalRead(pinJoy2Boton) == LOW;
// Añadir lógica adicional aquí si los botones están presionados
delay(15); // Pequeña pausa para estabilidad
}
