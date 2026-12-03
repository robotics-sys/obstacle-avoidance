
/*
  OBSTACLE AVOIDING ROBOT
  Controller: Arduino UNO
  Motor Driver: L298N
  Sensor: HC-SR04
*/

// Motor driver pins
#define ENA 5
#define IN1 8
#define IN2 9

#define ENB 6
#define IN3 10
#define IN4 11

// Ultrasonic sensor pins
#define TRIG 12
#define ECHO 13

// Variables
int distance;
int threshold = 20;

void setup()
{
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.println("Obstacle Avoidance Robot Started");

  stopRobot();
  delay(1000);
}

// Measure distance
int getDistance()
{
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0)
  {
    return 0;
  }

  int dist = duration * 0.0343 / 2;

  return dist;
}

// Move forward
void moveForward()
{
  Serial.println("Moving Forward");

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 170);
  analogWrite(ENB, 170);
}

// Move backward
void moveBackward()
{
  Serial.println("Moving Backward");

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

// Turn right
void turnRight()
{
  Serial.println("Turning Right");

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 160);
  analogWrite(ENB, 160);

  delay(500);

  stopRobot();
}

// Stop robot
void stopRobot()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  Serial.println("Robot Stopped");
}

void loop()
{
  distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < threshold)
  {
    Serial.println("Obstacle Detected!");

    stopRobot();
    delay(300);

    moveBackward();
    delay(400);

    stopRobot();
    delay(300);

    turnRight();
    delay(300);
  }
  else
  {
    moveForward();
  }

  delay(100);
}
