# Secure MQTT IoT

Sistem monitoring suhu dan kelembapan berbasis ESP32 dan DHT22 menggunakan protokol MQTT dengan autentikasi username dan password.

## Fitur
- MQTT Broker menggunakan Mosquitto.
- Autentikasi username dan password.
- Menolak koneksi tanpa autentikasi.
- Monitoring suhu dan kelembapan secara real-time.
- Dashboard berbasis HTML, CSS, dan JavaScript.
- Publisher ESP32 menggunakan sensor DHT22.

## Teknologi
- ESP32
- DHT22
- Mosquitto MQTT Broker
- MQTT.js
- PubSubClient
- PlatformIO
- HTML, CSS, JavaScript

## Struktur Project

```text
Secure-MQTT-IoT/
├── dashboard/
│   ├── index.html
│   ├── style.css
│   ├── script.js
│   └── secrets.example.js
├── esp32/
│   └── SecureMQTT/
│       ├── include/
│       ├── src/
│       └── platformio.ini
├── mosquitto.conf
├── README.md
└── .gitignore
```

## Topik MQTT

| Topik | Data |
|---|---|
| iot/sensor/suhu | Suhu dalam Celsius |
| iot/sensor/kelembapan | Kelembapan dalam persen |

## Keamanan
- Anonymous access dinonaktifkan.
- Broker menggunakan autentikasi username dan password.
- File kredensial tidak disimpan di repository publik.
- File rahasia menggunakan konfigurasi lokal masing-masing pengguna.

## Pengujian
1. Menjalankan Mosquitto Broker.
2. Menguji penolakan koneksi tanpa autentikasi.
3. Menguji publisher dengan username dan password.
4. Menguji penerimaan data pada dashboard.
5. Menguji ESP32 dan DHT22 pada perangkat fisik.

## Status Pengembangan

- [x] MQTT Broker dan autentikasi.
- [x] Pengujian koneksi tanpa autentikasi.
- [x] Dashboard MQTT.
- [x] Pengujian data simulasi.
- [x] Build program ESP32.
- [ ] Pengujian perangkat ESP32 dan DHT22.
- [ ] Dokumentasi video demonstrasi.
