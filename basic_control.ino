#include <DHT11.h>

#define m1 25  // OUT 1
#define m2 26  // OUT 3
#define m3 27  // OUT 4
#define m4 33  // OUT 2
#define pm1 12
#define pm2 13
#define ENA 32
#define HALL_PIN 35

unsigned long previousTime = 0;
const long interval = 500;
long prev_time = 0;
unsigned long motorPrev = 0;
unsigned long previousTimeMotor = 0;
const long interval2 = 400;

const int motorStepDelay = 100;
int motorState = 0;
DHT11 dht11(4);

int pump_state = 0;
const int max_temp = 353;
int current_temp = 0;

void setup() {
  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(m3, OUTPUT);
  pinMode(HALL_PIN, INPUT);

  pinMode(m4, OUTPUT);
  pinMode(ENA, OUTPUT);
  ledcAttach(ENA, 20000, 8);
  ledcWrite(ENA, 255);
  Serial.begin(9600);
  digitalWrite(m1, 0);
  digitalWrite(m2, 0);
  digitalWrite(m4, 0);
  digitalWrite(m3, 0);

  pinMode(pm1, OUTPUT);
  pinMode(pm2, OUTPUT);
  digitalWrite(pm1, 0);
  digitalWrite(pm2, 0);
}

void loop() {
  unsigned long now = millis();

  if (now - previousTime >= interval) {
    previousTime = now;
    temperature_hall_control();
  }

  //   digitalWrite(m1, 1);
  //   digitalWrite(m2, 0);
  //   digitalWrite(m4, 1);
  //   digitalWrite(m3, 0);
  // delay(789);
  // digitalWrite(m1, 0);
  //   digitalWrite(m2, 1);
  //   digitalWrite(m4, 0);
  //   digitalWrite(m3, 1);
  // delay(789);
  if (now - previousTimeMotor >= interval2) {
    previousTimeMotor = now;
    motor_control();
  }
  pump_control();
}

void motor_control() {
  unsigned long now = millis();
  if (now - motorPrev >= motorStepDelay) {
    motorPrev = now;

    if (motorState == 0) {
      digitalWrite(m1, 1);
      digitalWrite(m2, 0);
      digitalWrite(m4, 1);
      digitalWrite(m3, 0);

    } else if (motorState == 1) {
      digitalWrite(m1, 0);
      digitalWrite(m2, 1);
      digitalWrite(m4, 0);
      digitalWrite(m3, 1);
    }
    motorState++;

    if (motorState > 1) motorState = 0;
  }

}
void temperature_hall_control() {
  int temperature = dht11.readTemperature();
  int state = digitalRead(HALL_PIN);
  unsigned long now = millis();

  if (state == LOW) {
    float rpm = 20 * (now - prev_time);
    Serial.println("Pole detected!!");

    prev_time = now;
  } else {
    Serial.println("No pole");
  }
  if (temperature != DHT11::ERROR_CHECKSUM && temperature != DHT11::ERROR_TIMEOUT) {
    Serial.print("Temperature: ");
    Serial.print(temperature + 273);
    current_temp = temperature + 273;
    Serial.println(" kelvin");
  } else {
    Serial.println(DHT11::getErrorString(temperature));
  }
}

void pump_control(){
  if(current_temp >=max_temp){
digitalWrite(pm1, 1);`
  digitalWrite(pm2, 0);
  }
  else{
    digitalWrite(pm1, 0);
  digitalWrite(pm2, 0);
  }
  
}
