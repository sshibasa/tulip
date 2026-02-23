#include <Arduino.h>
#include <Servo.h>

const int sensorPin = A0;
const int servoPin = 9;

Servo myServo;
float smoothedValue = 0;
const float alpha = 0.05;

// Fixed calibration variables
// Increased minLight to be less sensitive to darkness (ignores < 200)
// Increased maxLight to give more range in the light
int minLight = 200;
int maxLight = 950;

void setup() {
    Serial.begin(9600);
    pinMode(sensorPin, INPUT);
    myServo.attach(servoPin);

    smoothedValue = analogRead(sensorPin);
}

void loop() {
    int sensorValue = analogRead(sensorPin);
    
    // Auto-calibration: update min and max observed light levels
    if (sensorValue < minLight) minLight = sensorValue;
    if (sensorValue > maxLight) maxLight = sensorValue;
    
    // Apply smoothing
    smoothedValue = (alpha * sensorValue) + ((1 - alpha) * smoothedValue);
    
    // Map the smoothed value using the observed range
    // We use a small buffer (maxLight - minLight > 10) to avoid jitter when range is tiny
    int angle;
    if (maxLight - minLight > 10) {
        int constrainedValue = constrain((int)smoothedValue, minLight, maxLight);
        angle = map(constrainedValue, minLight, maxLight, 0, 180);
    } else {
        angle = 90; // Default to middle if no range yet
    }
    
    myServo.write(angle);
    
    Serial.print("Raw: ");
    Serial.print(sensorValue);
    Serial.print(" [Range: ");
    Serial.print(minLight);
    Serial.print("-");
    Serial.print(maxLight);
    Serial.print("] -> Angle: ");
    Serial.println(angle);
    
    delay(15);
}
