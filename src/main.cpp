#include <Arduino.h>
#include <iostream>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>

// Motor A
#define MOTOR_A_PWM 7
#define IN1A 4
#define IN2A 6

// Motor B
#define MOTOR_B_PWM 8
#define IN1B 9
#define IN2B 10


// Standby pin
#define STBY 15

// Serial input
 String incomingByte = "";

 typedef struct {
 float pprMotor;
 float reductie;
 float wieldiameter;
 unsigned long meetInterval;

 float pulsenPerWiel () {
  return pprMotor * reductie;}
  float omtrek () {
  return wieldiameter * 3.14159;}
float meterPerPuls () {
  return omtrek() / pulsenPerWiel();}
 } info;

 info WIEL_A = {11.0, 10.0, 0.065, 100};
 info WIEL_B = {11.0, 10.0, 0.065, 100};


// Wheel encoder struct
typedef struct {
int SignaalA;
int SignaalB;
  volatile long AantalPulsen;
   volatile int DraaiRichting;

long VorigePulsenA;
long VorigePulsenB;
float snelheid;
float afstand;

 } WheelEncoder;

// Wheel encoder
 WheelEncoder ENCODER_A = {11, 12, 0, 0};
 WheelEncoder ENCODER_B = {16, 17, 0, 0};

 float totaleAfstand = 0;
 unsigned long vorigeTijd = 0;

 void resetEncoders(){
  noInterrupts();
  ENCODER_A.AantalPulsen = 0;
  ENCODER_B.AantalPulsen = 0;
  interrupts();
  ENCODER_A.VorigePulsenA = 0;
  ENCODER_B.VorigePulsenB = 0;
 }

 void IRAM_ATTR PulsenA () {
  if (digitalRead(ENCODER_A.SignaalB) == HIGH) {
   ENCODER_A.AantalPulsen++;
   ENCODER_A.DraaiRichting = 1;
  } else {
    ENCODER_A.AantalPulsen--;
    ENCODER_A.DraaiRichting = -1;
  }
 }


//    ENCODER_A.DraaiRichting = -1;
// }
// }
 void IRAM_ATTR PulsenB () {
 if (digitalRead(ENCODER_B.SignaalB) == HIGH) {
   ENCODER_B.AantalPulsen--;
   ENCODER_B.DraaiRichting = 1;
 } else {
   ENCODER_B.AantalPulsen++;
   ENCODER_B.DraaiRichting = -1;
 }
}

 void setup() {
  Serial.begin(115200);
  //Encoder A
  pinMode(ENCODER_A.SignaalA, INPUT);
  pinMode(ENCODER_A.SignaalB, INPUT);
//Encoder B
  pinMode(ENCODER_B.SignaalA, INPUT);
  pinMode(ENCODER_B.SignaalB, INPUT);
//interrupts Encoder A en B
 attachInterrupt(digitalPinToInterrupt(ENCODER_A.SignaalA), PulsenA, RISING);
 attachInterrupt(digitalPinToInterrupt(ENCODER_B.SignaalA), PulsenB, RISING);

 resetEncoders();
  vorigeTijd = millis();
  Serial.println("Encoder test gestart");
 }

 
 

void loop() {
  unsigned long huidigeTijd = millis();
  if (huidigeTijd - vorigeTijd >= WIEL_A.meetInterval)
  {
    long PulsenA;
    long PulsenB;

  noInterrupts();
  PulsenA = ENCODER_A.AantalPulsen;
  PulsenB = ENCODER_B.AantalPulsen;
 interrupts();
  float deltaT = (huidigeTijd - vorigeTijd) / 1000.0; // tijd in seconden

  long deltaPulsenA = PulsenA - ENCODER_A.VorigePulsenA;
    ENCODER_A.afstand = deltaPulsenA * WIEL_A.meterPerPuls();
    ENCODER_A.snelheid = ENCODER_A.afstand / deltaT;

  long deltaPulsenB = PulsenB - ENCODER_B.VorigePulsenB;
    ENCODER_B.afstand = deltaPulsenB * WIEL_B.meterPerPuls();
    ENCODER_B.snelheid = ENCODER_B.afstand / deltaT;
  
float gemiddeldeAfstand = (ENCODER_A.afstand + ENCODER_B.afstand) / 2.0;
float gezamelijkeSnelheid = (ENCODER_A.snelheid + ENCODER_B.snelheid) / 2.0;
totaleAfstand += (abs(ENCODER_A.afstand) + abs(ENCODER_B.afstand)) / 2.0;


  Serial.print("Encoder A pulses: ");
  Serial.println(PulsenA);

  Serial.print("Encoder B pulses: ");
  Serial.println(PulsenB);

  Serial.print(" | Gemiddelde afstand: ");
  Serial.print(gemiddeldeAfstand, 3);
  Serial.println (" meter");

  Serial.print(" | Gezamelijke snelheid: ");
  Serial.print(gezamelijkeSnelheid, 3);
  Serial.print(" m/s | ");

  Serial.print(" | Totale afstand: ");
  Serial.print(totaleAfstand, 3);
  Serial.println(" meter");
  delay(4000);

  ENCODER_A.VorigePulsenA = PulsenA;
  ENCODER_B.VorigePulsenB = PulsenB;
  vorigeTijd = huidigeTijd;

 }
}


// Adafruit_VL53L0X sensor1;
// Adafruit_VL53L0X sensor2; 
// Adafruit_VL53L0X sensor3; 
// Adafruit_VL53L0X sensor4; 
// Adafruit_VL53L0X sensor5; 
// Adafruit_VL53L0X sensor6;

// VL53L0X_RangingMeasurementData_t meting1achteruit;
// VL53L0X_RangingMeasurementData_t meting2;
// VL53L0X_RangingMeasurementData_t meting3;
// VL53L0X_RangingMeasurementData_t meting4;
// VL53L0X_RangingMeasurementData_t meting5;
// VL53L0X_RangingMeasurementData_t meting6;

// void TCA9548_select(uint8_t channel) {
 // if (channel > 7) return; // Invalid channel
 // Wire.beginTransmission(0x70);
 // Wire.write(1 << channel);
 // byte error = Wire.endTransmission();
 //   if (error != 0) {
 //   Serial.print("MUX fout op kanaal: ");
 //   Serial.print(channel);
 //   Serial.print(" | Foutcode: ");
 //   Serial.println(error);
// }
// }

// void setup() {
//  Serial.begin(115200);

//  Wire.begin(38, 39);
//  TCA9548_select(0);
//  if (!sensor1.begin()) {
//    Serial.println("Sensor 1 (achter) niet gevonden");
//  }
//  TCA9548_select(1);
//  delay(10);
//  if (!sensor2.begin()) {
//    Serial.println("Sensor 2 niet gevonden");
//  }
//  TCA9548_select(2);
//  delay(10);
//  if (!sensor3.begin()) {
//    Serial.println("Sensor 3 niet gevonden");
//  }
//  TCA9548_select(3);
//  delay(10);
//  if (!sensor4.begin()) {
//    Serial.println("Sensor 4 niet gevonden");
//  }
//  TCA9548_select(4);
//  delay(10);
//  if (!sensor5.begin()) {
//    Serial.println("Sensor 5 niet gevonden");
//  }
//  TCA9548_select(5);
//  delay(10);
//  if (!sensor6.begin()) {
//    Serial.println("Sensor 6 niet gevonden");
//  }
// }

// void loop() {
//  TCA9548_select(0);
//   delay(10);
//  sensor1.rangingTest(&meting1achteruit, false);
  
//  if (meting1achteruit.RangeStatus != 4) {
//    Serial.print("Sensor 1 (achter) afstand: ");
//    Serial.print(meting1achteruit.RangeMilliMeter);
//    Serial.println(" mm");
 // } else {
 //   Serial.println("Sensor 1 buiten bereik");
 // }

 // TCA9548_select(1);
  // delay(10);
 // sensor2.rangingTest(&meting2, false);
 // if (meting2.RangeStatus != 4) {
   // Serial.print("Sensor 2 afstand: ");
   // Serial.print(meting2.RangeMilliMeter);
   // Serial.println(" mm");
 // } else {
 //   Serial.println("Sensor 2 buiten bereik");
 // }
 // TCA9548_select(2);
 //  delay(10);
 // sensor3.rangingTest(&meting3, false);
 // if (meting3.RangeStatus != 4) {
 //   Serial.print("Sensor 3 afstand: ");
 //   Serial.print(meting3.RangeMilliMeter);
 //   Serial.println(" mm");
 // } else {
 //   Serial.println("Sensor 3 buiten bereik");
 // }
 // TCA9548_select(3);
 //   delay(10);
 // sensor4.rangingTest(&meting4, false);
 // if (meting4.RangeStatus != 4) {
 //   Serial.print("Sensor 4 afstand: ");
 //   Serial.print(meting4.RangeMilliMeter);
 //   Serial.println(" mm");
 // } else {
 //   Serial.println("Sensor 4 buiten bereik");
 // }
 // TCA9548_select(4);
 //   delay(10);
 // sensor5.rangingTest(&meting5, false);
 // if (meting5.RangeStatus != 4) {
 //   Serial.print("Sensor 5 afstand: ");
 //   Serial.print(meting5.RangeMilliMeter);
 //   Serial.println(" mm");
 // } else {
//    Serial.println("Sensor 5 buiten bereik");
//  }
//  TCA9548_select(5);
//    delay(10);
//  sensor6.rangingTest(&meting6, false);
 // if (meting6.RangeStatus != 4) {
//    Serial.print("Sensor 6 afstand: ");
//    Serial.print(meting6.RangeMilliMeter);
 //   Serial.println(" mm");
//  } else {
//    Serial.println("Sensor 6 buiten bereik");
//  }
//  delay(100);
// }


// Motor struct
// typedef struct {
// int in1;
// int in2;
// int pwm;

//   void init(int pin1, int pin2, int pwmPin) {
 //   in1 = pin1;
 //   in2 = pin2;
 //   pwm = pwmPin;

 //  pinMode(in1, OUTPUT);
 //  pinMode(in2, OUTPUT);
 //  pinMode(pwm, OUTPUT);
 // }

  // Motorspeed
 // void set(float speed) {
 // speed = constrain(speed, -255, 255);

 // if (speed > 0) {
 //    digitalWrite(in1, HIGH);
 //    digitalWrite(in2, LOW);
//  }
//   else if (speed < 0) {
//      digitalWrite(in1, LOW);
//      digitalWrite(in2, HIGH);
//    }
//    else {
//       // Stop
//      digitalWrite(in1, LOW);
//      digitalWrite(in2, LOW);
//    }

//    analogWrite(pwm, abs(speed));
// }

// } motor;
// Motoren
// motor motorA;
// motor motorB;


//void setup() {

 //Serial.begin(115200);

  // Standby activeren
 // pinMode(STBY, OUTPUT);
 // digitalWrite(STBY, HIGH);


//  motorA.init(IN1A, IN2A, MOTOR_A_PWM);
 // motorB.init(IN1B, IN2B, MOTOR_B_PWM);

 // Serial.println("JeftAI is ready to rumble!");
 // Serial.println("Gebruik A:150 of B:-100");
// }


// void loop() {
 //  if (Serial.available() > 0) {

  // incomingByte = Serial.readStringUntil('\n');
 //  incomingByte.trim();
    
  // if (incomingByte.startsWith("A:")) {

  //    float speed = incomingByte.substring(2).toFloat();

  //    motorA.set(speed);

   //   Serial.print("Motor A snelheid: ");
    //  Serial.println(speed);
  // }
   // else if (incomingByte.startsWith("B:")) {

   //  float speed = incomingByte.substring(2).toFloat();

   //  motorB.set(speed);

   //  Serial.print("Motor B snelheid: ");
   //  Serial.println(speed);
   // }
   // }
 // }





 // https://youtu.be/XWQsqPQOW-U?si=6qVAkwbIotevEuhy
 //https://youtu.be/HLd_ZyfEFGc?si=eFjGVwYkuIzvcGov
 // https://youtu.be/buFKeqbafDI?si=HlExuF7Dr_FoL5w1
 //https://learn.adafruit.com/working-with-multiple-i2c-devices/three-devices-using-multiplexer
// void printSensorDistance() {
  // Serial.print("Sensor 1 (achter)afstand: ");
  // Serial.print(meting1achteruit.RangeMilliMeter);
  // Serial.println(" mm");

 //  Serial.print("Sensor 2 afstand: ");
 //  Serial.print(meting2.RangeMilliMeter);
 //  Serial.println(" mm");

   //   Serial.print("Sensor 3 afstand: ");
    //  Serial.print(meting3.RangeMilliMeter);
     // Serial.println(" mm");

   // Serial.print("Sensor 4 afstand: ");
   // Serial.print(meting4.RangeMilliMeter);
    // Serial.println(" mm");

  // Serial.print("Sensor 5 afstand: ");
 // Serial.print(meting5.RangeMilliMeter);
//   Serial.println(" mm");

 // Serial.print("Sensor 6 afstand: ");
 // Serial.print(meting6.RangeMilliMeter);
 // Serial.println(" mm");
// }