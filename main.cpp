#include <Arduino.h>
#include <BluetoothSerial.h>
#include <cstdlib>
#include <BLEDevice.h>

BluetoothSerial SerialBT;


#define ena 19
#define in1 5
#define in2 18

#define enb 4
#define in3 16
#define in4 17


#define s1 34
#define s2 35
#define s3 32
#define s4 33
#define s5 27


#define PWM_FREQ 5000
#define PWM_RES 8   
#define PWM_CH_A 0
#define PWM_CH_B 1

double weight[5] = {-3, -2, 0, 2, 3};




double error = 0;
double prev_error = 0;
double left_speed = 0;
double right_speed = 0;
double baseline_speed = 150;

//settings to tune
double kp = 250;
double kd = 6;

void forward(double correction);
void stop();
double calc_error(double readings[5], double prev_error);

void setup() {

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  
  ledcSetup(PWM_CH_A, PWM_FREQ, PWM_RES);
  ledcSetup(PWM_CH_B, PWM_FREQ, PWM_RES);
  ledcAttachPin(ena, PWM_CH_A);
  ledcAttachPin(enb, PWM_CH_B);

  pinMode(s1, INPUT);
  pinMode(s2, INPUT);
  pinMode(s3, INPUT);
  pinMode(s4, INPUT);
  pinMode(s5, INPUT);

  Serial.begin(115200);
  SerialBT.begin("MyESP32Terminal");
  Serial.println("Bluetooth Started!");

}

void loop() {

  double readings[5];
  readings[0] = analogRead(s1) / 4095.0;
  readings[1] = analogRead(s2) / 4095.0;
  readings[2] = analogRead(s3) / 4095.0;
  readings[3] = analogRead(s4) / 4095.0;
  readings[4] = analogRead(s5) / 4095.0;

 
  error = calc_error(readings, prev_error);

    double p = kp * error;
    double d = kd * (error - prev_error);

    double correction = p + d;
    correction = constrain(correction, -100, 100);
    prev_error = error;

    //SerialBT.printf(correction);

    forward(correction);
}


double calc_error(double readings[5], double prev_error) {
  double weighted_sum = 0;
  double sum = 0;

  for (int i = 0; i < 5; i++) {
    weighted_sum += readings[i] * weight[i];
    sum += readings[i];
  }

  if (sum == 0) {
    return prev_error;
  }

  return weighted_sum / sum;
}

void forward(double correction) {
  left_speed  = baseline_speed - correction;
  right_speed = baseline_speed + correction;

  left_speed  = constrain(left_speed, -255, 255);
  right_speed = constrain(right_speed, -255, 255);
  // Left motor
  if(left_speed >=0){
     
    ledcWrite(PWM_CH_A, left_speed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  }else{
    left_speed=abs(left_speed);
    ledcWrite(PWM_CH_A, left_speed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  }
  // right motor
  if(right_speed >=0){
     
    ledcWrite(PWM_CH_B, right_speed);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }else{
    right_speed=abs(right_speed);
    ledcWrite(PWM_CH_B, right_speed);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
}
void stop(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);

  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}
