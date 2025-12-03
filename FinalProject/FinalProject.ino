    const int xPin = A1; // Identifies the X-axis pin
    const int yPin = A0; // Identifies the Y-axis pin
    const int bluPin = 8; // Identifies the blue LED pin
    const int buzzer = 7; // Identifies the buzzer pin
    const int trig = 2; // Identifies the sensor "trig" pin
    const int echo = 3; // Identifies the sensor "echo" pin
    bool mute = true; // Creates a variable for "muting" the system
    int triggerDist = 0;

    void setup() {
        Serial.begin(9600); // Sets baud rate for serial usage
        pinMode(bluPin, OUTPUT); // Sets the blue LED pin for output
        pinMode(buzzer, OUTPUT); // Sets the buzzer pin for output
        pinMode(trig, OUTPUT); // Sets the trig pin for output (sending signals)
        pinMode(echo, INPUT); // Sets the echo pin for input (receiving signals)
        delay(200);
        while(millis() < 3000) {
            digitalWrite(trig, LOW); // Deactivate the sensor
            delay(5); // Wait 5 ms
            digitalWrite(trig, HIGH); // Send a ping
            delay(5); // Wait 5 ms
            digitalWrite(trig, LOW); // Deactivate the sensor
            long calibDuration, calibInches;
            calibDuration = pulseIn(echo, HIGH); // Measure the sensor ping
            calibInches = calibDuration / 74 / 2; // Convert the duration to a distance in inches
            if (calibInches > triggerDist) {
                triggerDist = calibInches;
            }
        }
        triggerDist--;
    }

    void loop() {
        if (Serial.available() > 0) { // If there is serial output
            int inByte = Serial.read(); // Reads from the port
            if (inByte == 1) { // If "1" is received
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
            if (inches < triggerDist) { // If the distance is less than the trigger range
                mute = false; // Sets mute to false
            }
            Serial.println(1);
            delay(50);
        } else { // If mute is false
            Serial.println(2);
            digitalWrite(buzzer, LOW); // Sets buzzer to low
            digitalWrite(bluPin, LOW); // Sets blue LED to low
            delay(100); // Waits 100 ms
            digitalWrite(bluPin, HIGH); // Sets blue LED to high
            delay(100); // Waits 100 ms
            digitalWrite(buzzer, HIGH);
            digitalWrite(bluPin, LOW);
            delay(100); // Waits 100 ms
            digitalWrite(bluPin, HIGH);
            delay(100); // Waits 100 ms
        }
    }