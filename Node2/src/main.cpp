#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <BH1750.h>

uint8_t broadcastAddress[] = {0xD4, 0xE9, 0xF4, 0xEA, 0x4E, 0x7C}; 

BH1750 lightMeter;
#define LED_PIN 2

typedef struct struct_message {
    float temp;
    float hum;
    float lux;
} struct_message;

struct_message myData;
struct_message incomingData;
esp_now_peer_info_t peerInfo;

void OnDataRecv(const uint8_t * mac, const uint8_t *data, int len) {
    memcpy(&incomingData, data, sizeof(incomingData));
    // Chỉ in dòng nhận kèm thông tin cá nhân theo yêu cầu
    Serial.printf("Recv tu Node 1 -> Nguyen Tuan Anh - B22DCDT020 - T:%.1f H:%.1f\n", 
                  incomingData.temp, incomingData.hum);
    
    if (incomingData.hum > 85.0) digitalWrite(LED_PIN, HIGH);
    else digitalWrite(LED_PIN, LOW);
}

void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22); 
    lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE);
    pinMode(LED_PIN, OUTPUT);
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) return;

    esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
    
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);
}

void loop() {
    myData.lux = lightMeter.readLightLevel();
    myData.temp = 0;
    myData.hum = 0;

    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    delay(2000);
}