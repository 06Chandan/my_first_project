
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Replace with Receiver Board MAC address
uint8_t receiverAddress[] = {
  0x28, 0x05, 0xA5, 0x33, 0xA5, 0xCC
};

// Data structure
typedef struct {
  int count;
  float temperature;
  float humidity;
} SensorData;

SensorData data;

int counter = 0;

// Send callback for ESP32 Core 3.x
void OnDataSent(const wifi_tx_info_t *tx_info,
                esp_now_send_status_t status) {

  Serial.print("Transmission Status: ");

  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("SUCCESS");
  }
  else {
    Serial.println("FAILED");
  }
}

void setup() {

  Serial.begin(115200);

  dht.begin();

  WiFi.mode(WIFI_STA);

  // Enable Long Range protocol
  esp_wifi_set_protocol(
    WIFI_IF_STA,
    WIFI_PROTOCOL_11B |
    WIFI_PROTOCOL_11G |
    WIFI_PROTOCOL_11N |
    WIFI_PROTOCOL_LR
  );

  // Set Wi-Fi channel
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  // Register send callback
  esp_now_register_send_cb(OnDataSent);

  // Add receiver as peer
  esp_now_peer_info_t peerInfo = {};

  memcpy(peerInfo.peer_addr, receiverAddress, 6);

  peerInfo.channel = 1;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add receiver");
    return;
  }

  Serial.println("TRANSMITTER READY");
}

void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 Sensor Reading Failed");
    delay(2000);
    return;
  }

  counter++;

  // Prepare data
  data.count = counter;
  data.temperature = temperature;
  data.humidity = humidity;

  // Send data to receiver
  esp_err_t result = esp_now_send(
    receiverAddress,
    (uint8_t *)&data,
    sizeof(data)
  );

  Serial.println("----------------------");

  Serial.print("Count: ");
  Serial.println(data.count);

  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  if (result == ESP_OK) {
    Serial.println("Data send request accepted");
  }
  else {
    Serial.println("Data send request failed");
  }

  delay(1000);
}
