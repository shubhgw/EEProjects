#include <Servo.h>

// Pin Definitions
const int IR_PIN = 2;        // IR sensor digital output
const int MOISTURE_PIN = A0; // Moisture sensor analog output
const int SERVO_PIN = 9;     // Servo motor signal pin

// Calibration Settings
const int MOISTURE_THRESHOLD = 600; // Lower value = Wetter (Adjust after testing)
const int CENTER_ANGLE = 90;        // Resting position
const int WET_ANGLE = -60;          // 90 + 60 degrees (Clockwise/Anticlockwise)
const int DRY_ANGLE = 150;          // 90 - 60 degrees (Opposite direction)

Servo sorterServo;
bool objectProcessed = false; // Tracks if current object was already sorted

void setup()
{
    Serial.begin(9600);
    pinMode(IR_PIN, INPUT);

    sorterServo.attach(SERVO_PIN);
    sorterServo.write(CENTER_ANGLE); // Start at neutral 90-degree position
    delay(500);

    Serial.println("Wet/Dry Separator Ready...");
}

void loop()
{
    // Most IR obstacle sensors output LOW when an object is detected.
    // Change to (digitalRead(IR_PIN) == HIGH) if your sensor is active-HIGH.
    bool objectDetected = (digitalRead(IR_PIN) == LOW);

    if (objectDetected && !objectProcessed)
    {
        // 1. Wait briefly for the object to settle on the moisture sensor
        delay(500);

        // 2. Read the moisture sensor (average of 5 readings for stability)
        int moistureTotal = 0;
        for (int i = 0; i < 5; i++)
        {
            moistureTotal += analogRead(MOISTURE_PIN);
            delay(20);
        }
        int moistureValue = moistureTotal / 5;

        Serial.print("Object Detected! Moisture Value: ");
        Serial.println(moistureValue);

        // 3. Sort the object by rotating 60 degrees
        if (moistureValue < MOISTURE_THRESHOLD)
        {
            Serial.println("Result: WET -> Rotating +60 deg");
            sorterServo.write(CENTER_ANGLE + WET_ANGLE);
        }
        else
        {
            Serial.println("Result: DRY -> Rotating -60 deg");
            sorterServo.write(DRY_ANGLE);
        }

        // 4. Hold the position so the object slides/drops off
        delay(1500);

        // 5. Return motor to center position
        sorterServo.write(CENTER_ANGLE);
        delay(500);

        // 6. Lock so it does not trigger again for the same object
        objectProcessed = true;
    }
    else if (!objectDetected && objectProcessed)
    {
        // Object is gone; reset the flag to be ready for the next object
        objectProcessed = false;
        Serial.println("Ready for next object...");
        delay(300); // Small debounce delay
    }
}