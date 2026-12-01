
#include <Arduino.h>
#include "DHT.h"
#include <Preferences.h>

#define DHTPIN 4
#define DHTTYPE DHT22
#define RELAY_PIN 26

DHT dht(DHTPIN, DHTTYPE);
Preferences preferences;

// Temperature settings
float highTemp = 32.0;
float lowTemp = 25.0;

// Sensor readings
float temperature = 0;
float humidity = 0;

// Relay state
// true = ON
// false = OFF
bool relayState = false;


// Save settings
void saveSettings()
{
    preferences.putFloat("highTemp", highTemp);
    preferences.putFloat("lowTemp", lowTemp);

    Serial.println("Settings Saved!");
}


// Relay control (ACTIVE HIGH)
void updateRelay(bool newState)
{
    if (relayState != newState)
    {
        relayState = newState;

        if (relayState)
        {
            Serial.println("RELAY TURNED ON");
            Serial.println("GPIO 26 OUTPUT = HIGH");
        }
        else
        {
            Serial.println("RELAY TURNED OFF");
            Serial.println("GPIO 26 OUTPUT = LOW");
        }
    }

    digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
}


// Load settings
void loadSettings()
{
    highTemp = preferences.getFloat("highTemp", 32.0);
    lowTemp = preferences.getFloat("lowTemp", 25.0);

    if (highTemp <= lowTemp ||
        highTemp >= 80 ||
        lowTemp <= -40)
    {
        highTemp = 32.0;
        lowTemp = 25.0;

        saveSettings();
    }
}


// Show pin status
void showPinStatus()
{
    Serial.println("========== GPIO PIN STATUS ==========");

    Serial.println("INPUT PINS:");
    Serial.println("GPIO 4 = INPUT (DHT22 DATA)");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.println();

    Serial.println("OUTPUT PINS:");
    Serial.println("GPIO 26 = OUTPUT (RELAY 1)");

    Serial.print("Relay State: ");
    Serial.println(relayState ? "ON" : "OFF");

    Serial.print("GPIO Output Level: ");
    Serial.println(digitalRead(RELAY_PIN) == HIGH ? "HIGH" : "LOW");

    Serial.println("=====================================");
}


// Show settings
void showSettings()
{
    Serial.println("========== SETTINGS ==========");

    Serial.print("HIGH Temperature: ");
    Serial.println(highTemp);

    Serial.print("LOW Temperature: ");
    Serial.println(lowTemp);

    Serial.print("Relay Status: ");
    Serial.println(relayState ? "ON" : "OFF");

    Serial.println("==============================");
}


// Receive commands
void receiveCommand()
{
    if (Serial.available() > 0)
    {
        String input = Serial.readStringUntil('\n');
        input.trim();

        Serial.print("Received Command: ");
        Serial.println(input);

        if (input.startsWith("HT "))
        {
            float value = input.substring(3).toFloat();

            if (value > lowTemp && value < 80)
            {
                highTemp = value;
                saveSettings();

                Serial.print("HIGH Temperature Updated: ");
                Serial.println(highTemp);
            }
            else
            {
                Serial.println("Invalid HIGH Temperature!");
            }
        }

        else if (input.startsWith("LT "))
        {
            float value = input.substring(3).toFloat();

            if (value > -40 && value < highTemp)
            {
                lowTemp = value;
                saveSettings();

                Serial.print("LOW Temperature Updated: ");
                Serial.println(lowTemp);
            }
            else
            {
                Serial.println("Invalid LOW Temperature!");
            }
        }

        else if (input == "SHOW")
        {
            showSettings();
        }

        else if (input == "PINS")
        {
            showPinStatus();
        }

        else if (input == "RESET")
        {
            highTemp = 32.0;
            lowTemp = 25.0;

            saveSettings();

            Serial.println("Default Settings Restored!");
        }

        else
        {
            Serial.println("Invalid Command!");
            Serial.println("Use HT 32, LT 25, SHOW, PINS or RESET");
        }
    }
}


// Setup
void setup()
{
    Serial.begin(115200);

    pinMode(DHTPIN, INPUT);
    pinMode(RELAY_PIN, OUTPUT);

    // Active HIGH: Relay OFF initially
    digitalWrite(RELAY_PIN, LOW);

    dht.begin();

    preferences.begin("tempControl", false);

    loadSettings();

    Serial.setTimeout(100);

    Serial.println();
    Serial.println("=====================================");
    Serial.println(" ESP32 TEMPERATURE CONTROL SYSTEM");
    Serial.println("=====================================");

    Serial.println("INPUT:");
    Serial.println("GPIO 4 = DHT22 SENSOR");

    Serial.println("OUTPUT:");
    Serial.println("GPIO 26 = RELAY 1");

    Serial.println();
    Serial.println("RELAY MODE: ACTIVE HIGH");

    Serial.print("HIGH TEMPERATURE: ");
    Serial.println(highTemp);

    Serial.print("LOW TEMPERATURE: ");
    Serial.println(lowTemp);

    Serial.println();
    Serial.println("SERIAL COMMANDS:");
    Serial.println("HT 32  - Set HIGH temperature");
    Serial.println("LT 25  - Set LOW temperature");
    Serial.println("SHOW   - Display settings");
    Serial.println("PINS   - Display pin status");
    Serial.println("RESET  - Restore defaults");

    Serial.println("=====================================");
}


// Main loop
void loop()
{
    receiveCommand();

    // Read DHT22 sensor
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity))
    {
        updateRelay(false);

        Serial.println("DHT22 SENSOR ERROR!");

        delay(2000);
        return;
    }


    // ACTIVE HIGH temperature control

    if (temperature >= highTemp)
    {
        updateRelay(true);
    }
    else if (temperature <= lowTemp)
    {
        updateRelay(false);
    }

    // Between 25 and 32:
    // Maintain previous relay state


    
    // Display actual temperature and setpoints
    Serial.println("=====================================");

    Serial.println("       TEMPERATURE MONITOR");

    Serial.println("=====================================");

    Serial.println("INPUT SENSOR (DHT22)");

    Serial.print("Actual Temperature : ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Actual Humidity    : ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.println("-------------------------------------");

    Serial.println("TEMPERATURE SETPOINTS");

    Serial.print("HIGH Setpoint      : ");
    Serial.print(highTemp);
    Serial.println(" C");

    Serial.print("LOW Setpoint       : ");
    Serial.print(lowTemp);
    Serial.println(" C");

    Serial.println("-------------------------------------");

    Serial.println("OUTPUT (RELAY)");

    Serial.print("Relay Status       : ");
    Serial.println(relayState ? "ON" : "OFF");

    Serial.print("GPIO 26 Output     : ");
    Serial.println(digitalRead(RELAY_PIN) == HIGH ? "HIGH" : "LOW");

    Serial.println("-------------------------------------");

    if (temperature >= highTemp)
    {
        Serial.println("STATUS: HIGH TEMPERATURE");
    }
    else if (temperature <= lowTemp)
    {
        Serial.println("STATUS: LOW TEMPERATURE");
    }
    else
    {
        Serial.println("STATUS: BETWEEN SETPOINTS");
    }

    Serial.println("=====================================");

    delay(4000);
}  

