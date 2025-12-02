    const int xPin = A1; // Identifies the X-axis pin
    const int yPin = A0; // Identifies the Y-axis pin
    const int bluPin = 8; // Identifies the blue LED pin
    const int buzzer = 7; // Identifies the buzzer pin
    const int trig = 2; // Identifies the sensor "trig" pin
    const int echo = 3; // Identifies the sensor "echo" pin
    bool mute = true; // Creates a variable for "muting" the system

    void setup() {
        Serial.begin(9600); // Sets baud rate for serial usage
        pinMode(bluPin, OUTPUT); // Sets the blue LED pin for output
        pinMode(buzzer, OUTPUT); // Sets the buzzer pin for output
        pinMode(trig, OUTPUT); // Sets the trig pin for output (sending signals)
        pinMode(echo, INPUT); // Sets the echo pin for input (receiving signals)
        delay(200);
    }

    void loop() {
        if (Serial.available() > 0) { // If there is serial output
            int inByte = Serial.read(); // Reads from the port
            if (inByte) { // If there is a signal sent from the port
                if (!mute) { // Turns mute on if mute is false
                    mute = true; // Sets mute to true
                }
            }
        }
        // "Mute button" keypress to mute buzzer/turn off lights
        // Take readings with ultrasonic sensor
        if (mute) { // If mute is true
            digitalWrite(buzzer, LOW);
            digitalWrite(bluPin, LOW);
            digitalWrite(trig, LOW); // Deactivate the sensor
            delay(5); // Wait 5 ms
            digitalWrite(trig, HIGH); // Send a ping
            delay(5); // Wait 5 ms
            digitalWrite(trig, LOW); // Deactivate the sensor
            long duration, inches;
            duration = pulseIn(echo, HIGH); // Measure the sensor ping
            inches = duration / 74 / 2; // Convert the duration to a distance in inches
            if (inches < 36) { // If the distance is within 36 inches (tbd)
                mute = false; // Sets mute to false
            }
            Serial.println(inches);
            delay(50);
        } else { // If mute is false
            digitalWrite(buzzer, HIGH); // Sets buzzer to low
            digitalWrite(bluPin, LOW); // Sets blue LED to low
            delay(100); // Waits 100 ms
            digitalWrite(bluPin, HIGH); // Sets blue LED to high
            delay(100); // Waits 100 ms
            // digitalWrite(buzzer, HIGH);
            digitalWrite(bluPin, LOW);
            delay(100); // Waits 100 ms
            digitalWrite(bluPin, HIGH);
            delay(100); // Waits 100 ms
        }
    }