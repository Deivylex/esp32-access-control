#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include "secrets.h"

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const int LED_pin_access = 23;
const int LED_pin_denied = 18;
const int BUTTON_PIN = 25;
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;
const char* mqtt_server = MQTT_SERVER;
WiFiClient espClient;
PubSubClient client(espClient);

void callback(
    char* topic,
    byte* payload,
    unsigned int length)
{
    String message;

    for (int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    Serial.print("Topic: ");
    Serial.println(topic);

    Serial.print("Message: ");
    Serial.println(message);

    if(message == "OPEN_DOOR")
    {
        digitalWrite(LED_pin_access, HIGH);

        delay(3000);

        digitalWrite(LED_pin_access, LOW);
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED_pin_access, OUTPUT);
    pinMode(LED_pin_denied, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    client.setServer(
    mqtt_server,
    1883);

    client.setCallback(
        callback);

    Serial.println("\nConnected!");
}

void reconnect()
{
    while (!client.connected())
    {
        Serial.print("Connecting MQTT...");

        if (client.connect("ESP32_Door"))
        {
            Serial.println("CONNECTED");

            client.subscribe("door/command");
        }
        else
        {
            Serial.print(" FAILED rc=");
            Serial.println(client.state());

            delay(5000);
        }
    }
}

/*void checkCommands()
{
    HTTPClient http;

    http.begin(
        "http://192.168.1.103:3000/commands");

    int responseCode =
        http.GET();

    if(responseCode > 0)
    {
        String response =
            http.getString();

        JsonDocument doc;

        deserializeJson(doc, response);

        const char* command =
            doc["command"];

        Serial.println(command);

        if(strcmp(command, "OPEN_DOOR") == 0)
        {
            Serial.println("OPENING DOOR");

            digitalWrite(
                LED_pin_access,
                HIGH);

            delay(3000);

            digitalWrite(
                LED_pin_access,
                LOW);
        }
    }

    http.end();
}*/

void checkAccess()
{
    bool currentButtonState =
        digitalRead(BUTTON_PIN);

    if (
        currentButtonState != lastButtonState &&
        millis() - lastDebounceTime > debounceDelay)
    {
        lastDebounceTime = millis();

        if (
            lastButtonState == HIGH &&
            currentButtonState == LOW)
        {
            Serial.println("Button pressed");
            
            digitalWrite(LED_pin_access, HIGH);

            delay(3000);

            digitalWrite(LED_pin_access, LOW);
            
            client.publish(
                "door/request",
                "OPEN_REQUEST");
        }
    }

    lastButtonState = currentButtonState;
}

void loop()
{
    if (!client.connected())
    {
        reconnect();
    }
    client.loop();
    checkAccess();
}

/*void checkAccess()
{
    HTTPClient http;

    http.begin(
        "http://192.168.1.103:3000/access/check");

    http.addHeader(
        "Content-Type",
        "application/json");

    String payload =
        "{\"credential\":\"1234\"}";

    int responseCode =
     http.POST(payload);

    Serial.print("Response code: ");
    Serial.println(responseCode);

    if (responseCode > 0)
    {
        String response =
            http.getString();

        Serial.println("Response body:");
        Serial.println(response);
        JsonDocument doc;
        DeserializationError error =
        deserializeJson(doc, response);

        if (error)
        {
        Serial.println("JSON Parse Error");
        return;
        }

        bool allowed = doc["allowed"];
        if (allowed)
        {
            digitalWrite(LED_pin_access, HIGH);
            Serial.println("ACCESS GRANTED");
            delay(3000);//only for test
            digitalWrite(LED_pin_access, LOW);
        }
        else
        {
            digitalWrite(LED_pin_denied, HIGH);
            Serial.println("ACCESS DENIED");
            delay(3000);//only for test
            digitalWrite(LED_pin_denied, LOW);
        }
    }
    http.end();
}

void loop()
{
    bool currentButtonState =
        digitalRead(BUTTON_PIN);

    if (
        currentButtonState != lastButtonState &&
        millis() - lastDebounceTime > debounceDelay)
    {
        lastDebounceTime = millis();

        if (
            lastButtonState == HIGH &&
            currentButtonState == LOW)
        {
            Serial.println("Button pressed");

            checkAccess();
        }
    }

    lastButtonState = currentButtonState;
}*/