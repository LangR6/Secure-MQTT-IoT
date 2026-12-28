#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

// Konfigurasi sensor DHT22
#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// Koneksi WiFi dan MQTT
WiFiClient espClient;
PubSubClient mqtt(espClient);

// Topik MQTT
const char* TOPIC_SUHU = "iot/sensor/suhu";
const char* TOPIC_KELEMBAPAN = "iot/sensor/kelembapan";

// Interval pengiriman data
unsigned long lastSend = 0;
const unsigned long SEND_INTERVAL = 5000;

// Menghubungkan ke WiFi
void connectWiFi() {
    Serial.println("Menghubungkan ke WiFi...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi berhasil terhubung!");
    Serial.print("IP ESP32: ");
    Serial.println(WiFi.localIP());
}

// Menghubungkan ke MQTT Broker
void connectMQTT() {
    while (!mqtt.connected()) {
        Serial.println("Menghubungkan ke MQTT Broker...");

        String clientId = "ESP32-" +
            String((uint32_t)ESP.getEfuseMac(), HEX);

        if (mqtt.connect(
            clientId.c_str(),
            MQTT_USER,
            MQTT_PASS
        )) {
            Serial.println("MQTT berhasil terhubung!");
        } else {
            Serial.print("MQTT gagal. State: ");
            Serial.println(mqtt.state());
            delay(3000);
        }
    }
}

// Setup awal
void setup() {
    Serial.begin(115200);

    dht.begin();

    connectWiFi();

    mqtt.setServer(MQTT_BROKER, MQTT_PORT);

    connectMQTT();
}

// Program utama
void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        connectWiFi();
    }

    if (!mqtt.connected()) {
        connectMQTT();
    }

    mqtt.loop();

    if (millis() - lastSend >= SEND_INTERVAL) {
        lastSend = millis();

        float suhu = dht.readTemperature();
        float kelembapan = dht.readHumidity();

        if (isnan(suhu) || isnan(kelembapan)) {
            Serial.println("Gagal membaca sensor DHT22!");
            return;
        }

        char suhuData[16];
        char kelembapanData[16];

        snprintf(suhuData, sizeof(suhuData), "%.2f", suhu);
        snprintf(kelembapanData, sizeof(kelembapanData), "%.2f", kelembapan);

        bool suhuTerkirim = mqtt.publish(TOPIC_SUHU, suhuData);
        bool kelembapanTerkirim = mqtt.publish(
            TOPIC_KELEMBAPAN,
            kelembapanData
        );

        Serial.println("==========================");
        Serial.print("Suhu: ");
        Serial.println(suhuData);

        Serial.print("Kelembapan: ");
        Serial.println(kelembapanData);

        Serial.print("Status suhu: ");
        Serial.println(suhuTerkirim ? "BERHASIL" : "GAGAL");

        Serial.print("Status kelembapan: ");
        Serial.println(kelembapanTerkirim ? "BERHASIL" : "GAGAL");
    }
}
