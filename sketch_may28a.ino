#define trigPin 9
#define echoPin 10
#define buzzer 8
#define irPin 7
#define motor 6
#define tiltPin 3
#define ledPin 5   

#define CLOSE 20
#define MID 50
#define FAR 80

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(irPin, INPUT);
  pinMode(motor, OUTPUT);

  pinMode(tiltPin, INPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(buzzer, LOW);
  digitalWrite(motor, LOW);
  digitalWrite(ledPin, LOW);
}


void tiltSound() {
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);
  delay(100);
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) return 999;

  float distance = duration * 0.034 / 2;

  if (distance <= 0 || distance > 200) return 999;

  return distance;
}

void loop() {

  int tilt = digitalRead(tiltPin);
  float distance = getDistance();
  int ir = digitalRead(irPin);

  Serial.print("D:");
  Serial.print(distance);
  Serial.print(" IR:");
  Serial.print(ir);
  Serial.print(" T:");
  Serial.println(tilt);


  digitalWrite(ledPin, LOW);


  if (tilt == 1) {
    digitalWrite(motor, HIGH);
    digitalWrite(ledPin, HIGH);   
    tiltSound();
  }


  else if (ir == 0) {
    digitalWrite(buzzer, HIGH);
    digitalWrite(motor, HIGH);
    digitalWrite(ledPin, HIGH);
  }


  else if (distance <= CLOSE) {
    digitalWrite(buzzer, HIGH);
    digitalWrite(motor, HIGH);
    digitalWrite(ledPin, HIGH);
  }


  else if (distance < MID) {
    digitalWrite(buzzer, HIGH);
    digitalWrite(motor, LOW);
    digitalWrite(ledPin, HIGH);

    delay(150);
    digitalWrite(buzzer, LOW);
    delay(150);
  }

  else if (distance < FAR) {
    digitalWrite(buzzer, HIGH);   
    digitalWrite(ledPin, HIGH);

    delay(300);
    digitalWrite(buzzer, LOW);
  }


  else {
    digitalWrite(buzzer, LOW);
    digitalWrite(motor, LOW);
    digitalWrite(ledPin, LOW);
  }

  delay(50);
}