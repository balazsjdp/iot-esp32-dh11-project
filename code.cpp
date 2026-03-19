#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1

#define DHTPIN 4
#define DHTTYPE DHT11

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "";
const char* password = "";

String serverUrl = "http://192.168.0.160:3000/api/data";


float getTemp() {
  return dht.readTemperature();
}

float getHumidity() {
  return dht.readHumidity();
}

void displayOnScreen(int textSize=2) {
  display.clearDisplay();
  display.setTextSize(textSize);
  display.setCursor(0, 0);

  float temp = getTemp();
  float hum  = getHumidity();

   if (isnan(temp) || isnan(hum)) {
    display.println("DHT11 hiba!");
  } else {
    display.print(temp, textSize);
    display.println(" C");
    display.print(hum, textSize);
    display.println(" %");
  }

  display.display();
}

void connectToWifi() {
  WiFi.begin(ssid, password);
  Serial.println("Connecting");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(WiFi.status());
    Serial.println("");
  }
  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());
}

void postDataToServer(String sensorId, String sensorType, float value) {
  Serial.println("Posting JSON data to server...");
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;   
     
    http.begin(serverUrl);  
    http.addHeader("Content-Type", "application/json");         
     
    StaticJsonDocument<200> doc;

    doc["sensorId"] = sensorId;
    doc["sensorType"] = sensorType;
    doc["value"] = value;

    String requestBody;
    serializeJson(doc, requestBody);
     
    int httpResponseCode = http.POST(requestBody);
 
    if(httpResponseCode>0){
       
      String response = http.getString();                       
       
      Serial.println(httpResponseCode);   
      Serial.println(response);
     
    }
    else {
     
      Serial.printf("Error occurred while sending HTTP POST");
       
    }
     
  }
}

void sendTempValue() {
  float temp = getTemp();
  String sensorId = "room-sensor-dht11-temp";
  String sensorType = "temperature";

  postDataToServer(sensorId,sensorType,temp);
}

void sendHumValue() {
  float temp = getHumidity();
  String sensorId = "room-sensor-dht11-hum";
  String sensorType = "humidity";

  postDataToServer(sensorId,sensorType,temp);
}


void setup() {
  Serial.begin(115200);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init sikertelen!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  connectToWifi();
}

void loop() {
  delay(2000);

  displayOnScreen();
  sendTempValue();
  sendHumValue();
}




