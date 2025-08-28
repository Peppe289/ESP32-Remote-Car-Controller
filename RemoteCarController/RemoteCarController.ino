
// Include libraries for WiFi and WebSocket server functionality
#include <WiFi.h>
#include <WebSocketsServer.h>

// --- Motor Pin Definitions ---
// Motor A control pins (Steering)
int motor1Pin1 = 27;      // Direction pin 1 for Motor A
int motor1Pin2 = 26;      // Direction pin 2 for Motor A
int enable1Pin = 14;      // PWM enable pin for Motor A

// Motor B control pins (Traction)
int motor2Pin1 = 25;      // Direction pin 1 for Motor B
int motor2Pin2 = 33;      // Direction pin 2 for Motor B
int enable2Pin = 32;      // PWM enable pin for Motor B

// --- PWM Settings ---
const int freq = 5000;        // PWM frequency in Hz
const int resolution = 8;     // PWM resolution in bits

// --- WiFi Settings ---
const char* ssid = "ESP32_Hotspot";      // WiFi network name (SSID)
const char* password = "12345678";       // WiFi password

// --- WebSocket Server ---
WebSocketsServer webSocket = WebSocketsServer(81); // WebSocket server on port 81

// --- Command Timeout ---
unsigned long lastCommandTime = 0;                // Timestamp of last received command
const unsigned long timeoutMs = 800;              // Timeout in milliseconds (0.8 seconds)


/**
 * Set direction and speed for a motor
 * @param motor  'A' (steering) or 'B' (traction) to select the motor
 * @param dir    Direction (0 = stopped, 1 = forward/backward, -1 = forward/backward). Note: The meaning of 1 and -1 depends on how the motor driver is wired.
 * @param speed  PWM speed value (0-255)
 */
void setMotor(char motor, int dir, int speed){
    bool left = dir < 0; // true if direction is backward
    int pwmValue = constrain(speed, 0, 255); // Ensure speed is within valid range

    if (motor == 'A') {
        // Set direction and speed for Motor A (Steering)
        digitalWrite(motor1Pin1, left ? LOW : HIGH);
        digitalWrite(motor1Pin2, left ? HIGH : LOW);
        ledcWrite(enable1Pin, pwmValue);
    } else if (motor == 'B') {
        // Set direction and speed for Motor B (Traction)
        digitalWrite(motor2Pin1, left ? LOW : HIGH);
        digitalWrite(motor2Pin2, left ? HIGH : LOW);
        ledcWrite(enable2Pin, pwmValue);
    }
}


/**
 * Stop both motors by setting all direction pins LOW and PWM to 0
 */
void stopMotors(){
    digitalWrite(motor1Pin1, LOW);
    digitalWrite(motor1Pin2, LOW);
    ledcWrite(enable1Pin, 0);

    digitalWrite(motor2Pin1, LOW);
    digitalWrite(motor2Pin2, LOW);
    ledcWrite(enable2Pin, 0);
}


/**
 * WebSocket event handler
 * Called when a message is received from a client
 * @param num      Client number
 * @param type     Event type
 * @param payload  Received message
 * @param length   Message length
 */
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length){
    if(type == WStype_TEXT){
        // Update timestamp of last received command
        lastCommandTime = millis();

    // Expected message format: "A,128,1" (motor, speed, direction)
        String msg = String((char*)payload);
        int comma1 = msg.indexOf(',');

        // Handle PING request (used for connection check)
        // TODO: improve and use native method.
        if (msg.charAt(0) == 'P') {
            uint8_t pingCode = msg.substring(comma1 + 1).toInt();
            String strCode = String(pingCode) + "|" + String(temperatureRead());
            webSocket.sendTXT(num, strCode);
            return;
        }

        int comma2 = msg.indexOf(',', comma1+1);

        // Parse and execute motor command if message format is valid
        if (comma1 > 0 && comma2 > comma1){
            char motor = msg.charAt(0);      // // Motor identifier ('A' = steering, 'B' = traction)
            int speed = msg.substring(comma1+1, comma2).toInt(); // Speed value
            int dir = msg.substring(comma2+1).toInt();           // Direction value (see setMotor for meaning)
            setMotor(motor, dir, speed);
        }
    }
}


/**
 * Arduino setup function
 * Initializes serial communication, WiFi access point, motor pins, PWM channels, and WebSocket server
 */
void setup(){
    Serial.begin(115200); // Start serial communication for debugging

    WiFi.softAP(ssid, password); // Start WiFi access point with given SSID and password
    Serial.println(WiFi.softAPIP()); // Print the IP address of the access point

    // Set motor control pins as outputs
    pinMode(motor1Pin1, OUTPUT);
    pinMode(motor1Pin2, OUTPUT);
    pinMode(enable1Pin, OUTPUT);

    pinMode(motor2Pin1, OUTPUT);
    pinMode(motor2Pin2, OUTPUT);
    pinMode(enable2Pin, OUTPUT);

    // Attach PWM channels to motor enable pins
    ledcAttachChannel(enable1Pin, freq, resolution, 0);
    ledcAttachChannel(enable2Pin, freq, resolution, 1);

    // Start WebSocket server and set event handler
    webSocket.begin();
    webSocket.onEvent(webSocketEvent);

    // Initialize motors (stop them at startup)
    stopMotors();
    lastCommandTime = millis();
}


/**
 * Arduino main loop
 * Handles WebSocket communication and motor safety timeout
 */
void loop(){
    webSocket.loop(); // Process WebSocket events

    // If no command received within timeout, stop all motors for safety
    if(millis() - lastCommandTime > timeoutMs){
        stopMotors();
    }
}
