/*  
  Rui Santos & Sara Santos - Random Nerd Tutorials
  https://RandomNerdTutorials.com/esp32-web-server-beginners-guide/
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*/

#include <WiFi.h>
#include <WebServer.h>

// Replace with your network credentials
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Assign output variables to GPIO pins
const int output18 = 18;
const int output19 = 19;
const int output21 = 21;
String output18State = "off";
String output19State = "off";
String output21State = "off";

// Create a web server object
WebServer server(80);

// Function to handle turning GPIO 26 on
void handleGPIO18On() {
output18State = "on";
output19State = "off";
output21State = "off";
  digitalWrite(output19, LOW);
  digitalWrite(output21, LOW);
  digitalWrite(output18, HIGH);
  handleRoot();
}

// Function to handle turning GPIO 26 off
void handleGPIO18Off() {
output18State = "off";
  digitalWrite(output18, LOW);
  handleRoot();
}

// Function to handle turning GPIO 27 on
void handleGPIO19On() {
output19State = "on";
output18State = "off";
output21State = "off";
  digitalWrite(output18, LOW);
  digitalWrite(output21, LOW);
  digitalWrite(output19, HIGH);
  handleRoot();
}

// Function to handle turning GPIO 27 off
void handleGPIO19Off() {
output19State = "off";
  digitalWrite(output19, LOW);
  handleRoot();
}

void handleGPIO21On() {
output21State = "on";
output18State = "off";
output19State = "off";
  digitalWrite(output18, LOW);
  digitalWrite(output19, LOW);
  digitalWrite(output21, HIGH);
  handleRoot();
}

void handleGPIO21Off() {
output21State = "off";
  digitalWrite(output21, LOW);
  handleRoot();
}

// Function to handle the root URL and show the current states
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<link rel=\"icon\" href=\"data:,\">";
  html += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px; text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}";
  html += ".button2 { background-color: #555555; }</style></head>";
  html += "<body><h1>ESP32 Web Server</h1>";

  // Display GPIO 18 controls
  html += "<p>GPIO 18 - State " +output18State + "</p>";
  if (output18State == "off") {
    html += "<p><a href=\"/18/on\"><button class=\"button\">ON</button></a></p>";
  } else {
    html += "<p><a href=\"/18/off\"><button class=\"button button2\">OFF</button></a></p>";
  }

  // Display GPIO 19 controls
  html += "<p>GPIO 19 - State " +output19State + "</p>";
  if (output19State == "off") {
    html += "<p><a href=\"/19/on\"><button class=\"button\">ON</button></a></p>";
  } else {
    html += "<p><a href=\"/19/off\"><button class=\"button button2\">OFF</button></a></p>";
  }

  //Led 21
    html += "<p>GPIO 21 - State " +output21State + "</p>";
  if (output21State == "off") {
    html += "<p><a href=\"/21/on\"><button class=\"button\">ON</button></a></p>";
  } else {
    html += "<p><a href=\"/21/off\"><button class=\"button button2\">OFF</button></a></p>";
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  // Initialize the output variables as outputs
  pinMode(output18, OUTPUT);
  pinMode(output19, OUTPUT);
  pinMode(output21, OUTPUT);
  // Set outputs to LOW
  digitalWrite(output18, LOW);
  digitalWrite(output19, LOW);
  digitalWrite(output21, LOW);

  // Connect to Wi-Fi network
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // Set up the web server to handle different routes
  server.on("/", handleRoot);
  server.on("/18/on", handleGPIO18On);
  server.on("/18/off", handleGPIO18Off);
  server.on("/19/on", handleGPIO19On);
  server.on("/19/off", handleGPIO19Off);
  server.on("/21/on", handleGPIO21On);
  server.on("/21/off", handleGPIO21Off);

  // Start the web server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Handle incoming client requests
  server.handleClient();
}
