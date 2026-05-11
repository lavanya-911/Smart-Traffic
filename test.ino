// Define Ultrasonic Sensor Pins
#define TRIG1 22
#define ECHO1 23
#define TRIG2 24
#define ECHO2 25
#define TRIG3 26
#define ECHO3 27
#define TRIG4 28
#define ECHO4 29

// Define Traffic Light Pins
#define RED1 10
#define YELLOW1 11
#define GREEN1 12

#define RED2 13
#define YELLOW2 A0
#define GREEN2 A1

#define RED3 A2
#define YELLOW3 A3
#define GREEN3 A4

#define RED4 A5
#define YELLOW4 A6
#define GREEN4 A7

// Push Button for Manual Mode
#define BUTTON_PIN 30

bool manualMode = false;

void setup() {
    Serial.begin(9600);

    // Set up ultrasonic sensors
    pinMode(TRIG1, OUTPUT); pinMode(ECHO1, INPUT);
    pinMode(TRIG2, OUTPUT); pinMode(ECHO2, INPUT);
    pinMode(TRIG3, OUTPUT); pinMode(ECHO3, INPUT);
    pinMode(TRIG4, OUTPUT); pinMode(ECHO4, INPUT);

    // Set up traffic lights
    pinMode(10, OUTPUT); pinMode(11, OUTPUT); pinMode(12, OUTPUT);
    pinMode(13, OUTPUT); pinMode(A0, OUTPUT); pinMode(A1, OUTPUT);
    pinMode(A2, OUTPUT); pinMode(A3, OUTPUT); pinMode(A4, OUTPUT);
    pinMode(A5, OUTPUT); pinMode(A6, OUTPUT); pinMode(A7, OUTPUT);

    pinMode(RED1, OUTPUT); pinMode(YELLOW1, OUTPUT); pinMode(GREEN1, OUTPUT);
    pinMode(RED2, OUTPUT); pinMode(YELLOW2, OUTPUT); pinMode(GREEN2, OUTPUT);
    pinMode(RED3, OUTPUT); pinMode(YELLOW3, OUTPUT); pinMode(GREEN3, OUTPUT);
    pinMode(RED4, OUTPUT); pinMode(YELLOW4, OUTPUT); pinMode(GREEN4, OUTPUT);

    pinMode(RED1, OUTPUT); pinMode(YELLOW1, OUTPUT); pinMode(GREEN1, OUTPUT);
    pinMode(RED2, OUTPUT); pinMode(YELLOW2, OUTPUT); pinMode(GREEN2, OUTPUT);
    pinMode(RED3, OUTPUT); pinMode(YELLOW3, OUTPUT); pinMode(GREEN3, OUTPUT);
    pinMode(RED4, OUTPUT); pinMode(YELLOW4, OUTPUT); pinMode(GREEN4, OUTPUT);

    // Push button setup
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

// Function to get distance from an ultrasonic sensor
long getDistance(int trigPin, int echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echoPin, HIGH);
    long distance = duration * 0.034 / 2;  // Convert time to distance
    return distance;
}

// Function to control traffic lights based on sensor input
void controlTraffic(int trig, int echo, int red, int yellow, int green) {
    long distance = getDistance(trig, echo);
    int delayTime;

    // Adjust light duration based on traffic density
    if (distance < 20) { 
        delayTime = 1200;  // High traffic (long green)
    } 
    else if (distance < 50) { 
        delayTime = 800;  // Medium traffic
    } 
    else { 
        delayTime = 500;  // Low traffic
    }

    // Activate green light for this road
    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);
    delay(delayTime);

    // Transition: Green to Yellow
    digitalWrite(green, LOW);
    digitalWrite(yellow, HIGH);
    delay(2000);

    // Turn on red light
    digitalWrite(yellow, LOW);
    digitalWrite(red, HIGH);
}

// Function for manual mode traffic cycle
void manualTrafficCycle() {
    if (!manualMode) return;

    digitalWrite(GREEN1, HIGH); delay(5000);
    digitalWrite(GREEN1, LOW); digitalWrite(YELLOW1, HIGH); delay(200);
    digitalWrite(YELLOW1, LOW); digitalWrite(RED1, HIGH);

    digitalWrite(GREEN2, HIGH); delay(5000);
    digitalWrite(GREEN2, LOW); digitalWrite(YELLOW2, HIGH); delay(200);
    digitalWrite(YELLOW2, LOW); digitalWrite(RED2, HIGH);

    digitalWrite(GREEN3, HIGH); delay(5000);
    digitalWrite(GREEN3, LOW); digitalWrite(YELLOW3, HIGH); delay(200);
    digitalWrite(YELLOW3, LOW); digitalWrite(RED3, HIGH);

    digitalWrite(GREEN4, HIGH); delay(5000);
    digitalWrite(GREEN4, LOW); digitalWrite(YELLOW4, HIGH); delay(200);
    digitalWrite(YELLOW4, LOW); digitalWrite(RED4, HIGH);
}

void loop() {
    // Toggle mode with push button
    if (digitalRead(BUTTON_PIN) == LOW) {  
        manualMode = !manualMode;  
        delay(500);
    }

    if (manualMode) {
        Serial.println("Manual Mode Active");
        manualTrafficCycle();
    } 
    else {
        Serial.println("Automatic Mode Active");
        controlTraffic(TRIG1, ECHO1, RED1, YELLOW1, GREEN1);
        controlTraffic(TRIG2, ECHO2, RED2, YELLOW2, GREEN2);
        controlTraffic(TRIG3, ECHO3, RED3, YELLOW3, GREEN3);
        controlTraffic(TRIG4, ECHO4, RED4, YELLOW4, GREEN4);
    }
}
