
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_mac.h>

// Data structure must match transmitter
typedef struct {
  int count;
  float temperature;
  float humidity;
} SensorData;

SensorData receivedData;

uint8_t receiverMAC[6];

// RSSI calculation
int totalRSSI = 0;
int packetCount = 0;

// Receive callback for ESP32 Core 3.x
void OnDataRecv(const esp_now_recv_info_t *info,
                const uint8_t *incomingData,
                int len) {

  if (len != sizeof(receivedData)) {
    Serial.println("Received data size mismatch");
    return;
  }

  // Copy received data
  memcpy(&receivedData, incomingData, sizeof(receivedData));

  // Read signal strength
  int rssi = info->rx_ctrl->rssi;

  totalRSSI += rssi;
  packetCount++;

  Serial.println("\n======================");

  Serial.println("DATA RECEIVED");

  Serial.print("Counter: ");
  Serial.println(receivedData.count);

  Serial.print("Temperature: ");
  Serial.print(receivedData.temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(receivedData.humidity);
  Serial.println(" %");

  Serial.print("RSSI: ");
  Serial.print(rssi);
  Serial.println(" dBm");

  // Calculate average RSSI every 10 packets
  if (packetCount == 10) {

    float averageRSSI = (float)totalRSSI / packetCount;

    Serial.println("----------------------");

    Serial.print("Average RSSI: ");
    Serial.print(averageRSSI);
    Serial.println(" dBm");

    totalRSSI = 0;
    packetCount = 0;
  }

  Serial.println("======================");
}

void setup() {

  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  delay(500);

  // Get receiver MAC address
  esp_err_t result = esp_read_mac(
    receiverMAC,
    ESP_MAC_WIFI_STA
  );

  if (result == ESP_OK) {

    Serial.print("Receiver MAC Address: ");

    for (int i = 0; i < 6; i++) {

      if (receiverMAC[i] < 16) {
        Serial.print("0");
      }

      Serial.print(receiverMAC[i], HEX);

      if (i < 5) {
        Serial.print(":");
      }
    }

    Serial.println();
  }
  else {
    Serial.println("Failed to read MAC address");
  }

  // Enable Long Range protocol
  esp_wifi_set_protocol(
    WIFI_IF_STA,
    WIFI_PROTOCOL_11B |
    WIFI_PROTOCOL_11G |
    WIFI_PROTOCOL_11N |
    WIFI_PROTOCOL_LR
  );

  // Set same Wi-Fi channel as transmitter
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  // Register receive callback
  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("RECEIVER READY");
  Serial.println("Waiting for transmitter data...");
}

void loop() {

  // Data is received inside OnDataRecv()
}
