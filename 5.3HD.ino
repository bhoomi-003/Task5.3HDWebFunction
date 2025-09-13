#include <WiFiNINA.h>
#include <WiFiSSLClient.h>

// -------- WiFi Setup --------
char ssid[] = "bhoomi";
char pass[] = "bhoominarula";

// -------- Firebase Setup --------
const char* host = "sit210-5-3hd-task-default-rtdb.asia-southeast1.firebasedatabase.app";
String auth = "426JESmdSC8LRxwQL3NsB3uqkjMmnjZubjufZHnn";   // Database secret

// -------- LED Setup --------
const int RED = 5;
const int YELLOW = 7;
const int GREEN = 9;

WiFiSSLClient client;

// ---------------------------------------------------
// Function: Connect to WiFi
// ---------------------------------------------------
void connectWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\n WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ---------------------------------------------------
// Function: Check WiFi connection, reconnect if lost
// ---------------------------------------------------
void checkWiFi() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(" WiFi disconnected! Reconnecting...");
    connectWiFi();
  }
}

// ---------------------------------------------------
// Function: Read traffic light states from Firebase
// ---------------------------------------------------
String readFirebase() {
  if (client.connect(host, 443)) {
    String url = "/trafficLights.json?auth=" + auth;

    client.println("GET " + url + " HTTP/1.1");
    client.println("Host: " + String(host));
    client.println("Connection: close");
    client.println();

    // Skip HTTP headers
    while (client.connected()) {
      String line = client.readStringUntil('\n');
      if (line == "\r") break;
    }

    // Read response body
    String response = client.readString();
    client.stop();

    Serial.println("Firebase says: " + response);
    return response;
  }

  return "{}"; // default if request fails
}

// ---------------------------------------------------
// Function: Control LEDs based on Firebase JSON
// ---------------------------------------------------
void controlLEDs(String json) {
  // RED
  if (json.indexOf("\"red\":true") > 0) {
    digitalWrite(RED, HIGH);
  } else {
    digitalWrite(RED, LOW);
  }

  // YELLOW
  if (json.indexOf("\"yellow\":true") > 0) {
    digitalWrite(YELLOW, HIGH);
  } else {
    digitalWrite(YELLOW, LOW);
  }

  // GREEN
  if (json.indexOf("\"green\":true") > 0) {
    digitalWrite(GREEN, HIGH);
  } else {
    digitalWrite(GREEN, LOW);
  }
}

// ---------------------------------------------------
// Setup
// ---------------------------------------------------
void setup() {
  Serial.begin(9600);

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  connectWiFi();
}

// ---------------------------------------------------
// Loop
// ---------------------------------------------------
void loop() {
  checkWiFi();  // ensure Wi-Fi stays connected
   
  String trafficLights = readFirebase();
  controlLEDs(trafficLights);

  delay(3000); // check every 3s
}
