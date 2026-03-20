#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include "DHT.h"

uint8_t broadcastAddress[] = {0x38, 0x18, 0x2B, 0x2F, 0x46, 0xFC}; 

DHT dht(4, DHT22);
#define LED_PIN 2

typedef struct struct_message {
    float temp;
    float hum;
    float lux;
} struct_message;

struct_message myData;
struct_message incomingData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {}

void OnDataRecv(const uint8_t * mac, const uint8_t *data, int len) {
    memcpy(&incomingData, data, sizeof(incomingData));
    // Chỉ in dòng nhận từ Node 2
    Serial.printf("Recv tu Node 2 -> LUX: %.1f\n", incomingData.lux);
    
    if (incomingData.lux > 450.0) digitalWrite(LED_PIN, HIGH);
    else digitalWrite(LED_PIN, LOW);
}

void setup() {
    Serial.begin(115200);
    dht.begin();
    pinMode(LED_PIN, OUTPUT);
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) return;

    esp_now_register_send_cb(OnDataSent);
    esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
    
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;  
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);
}

void loop() {
    myData.temp = dht.readTemperature();
    myData.hum = dht.readHumidity();
    myData.lux = 0; 

    if (!isnan(myData.temp) && !isnan(myData.hum)) {
        esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    }
    delay(2000);
}