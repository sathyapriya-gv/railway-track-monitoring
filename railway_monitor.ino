#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//define I2C address......
LiquidCrystal_I2C lcd(0x27,16,2);
// Define the pins for the trig and echo
const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 3;


// Variable to store the duration of the pulse
long duration;

// Variable to store the distance
int distance;

void setup() {
  // Initialize the serial communication
  Serial.begin(9600);
  
  // Set the trigPin as an OUTPUT
  pinMode(trigPin, OUTPUT);
  
  // Set the echoPin as an INPUT
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(2,0);
  lcd.print("Railway Track");

  lcd.setCursor(0,1);
  lcd.print("Monitoring...");
delay(2000);
}

void loop() 
{
  // Clear the trigPin by setting it LOW
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Set the trigPin HIGH for 10 microseconds to send out the pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echoPin, which returns the time (duration) in microseconds. Reads a pulse (either HIGH or LOW) on a pin.
  duration = pulseIn(echoPin, HIGH);

  // Calculate the distance: 
  // Speed of sound is 34300 cm/s(344meters) , so distance is time / 2 (round trip) * speed of sound / 10000 (to convert to cm)
  distance = duration * 0.034 / 2;

  // Print the distance to the Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
if (distance<=40) 
{
    // Display warning message and sound the buzzer
    digitalWrite(buzzerPin,HIGH);  // Turn on buzzer
    lcd.clear();
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Distance: ");
    lcd.print(distance);
    lcd.println(" cm");
    lcd.setCursor(0, 1);
    lcd.print("Object Detected!");
    Serial.print("Object Detected!");
    
  } 
  else {
    // Display normal message and turn off the buzzer
    digitalWrite(buzzerPin,LOW);  // Turn off buzzer
    lcd.clear();
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Distance: ");
    lcd.print(distance);
    lcd.println(" cm");
    lcd.setCursor(0, 1);
    lcd.print("Track is Clear   ");
    Serial.print("Track is Clear   ");
    
  }
  // Wait for 1 second before measuring again
  delay(1000);
  
}