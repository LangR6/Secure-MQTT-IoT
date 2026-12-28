const statusElement = document.getElementById("status");
const temperatureElement = document.getElementById("temperature");
const humidityElement = document.getElementById("humidity");
const updateElement = document.getElementById("last-update");

// Koneksi ke MQTT melalui WebSocket
const client = mqtt.connect("ws://127.0.0.1:9001", {
    username: MQTT_USER,
    password: MQTT_PASS,
    reconnectPeriod: 3000,
    connectTimeout: 5000
});

// Ketika berhasil terhubung
client.on("connect", function () {
    statusElement.textContent = "Terhubung ke MQTT Broker";
    statusElement.style.background = "#166534";

    client.subscribe([
        "iot/sensor/suhu",
        "iot/sensor/kelembapan"
    ]);
});

// Ketika menerima pesan
client.on("message", function (topic, message) {
    const data = message.toString();

    if (topic === "iot/sensor/suhu") {
        temperatureElement.textContent = data;
    }

    if (topic === "iot/sensor/kelembapan") {
        humidityElement.textContent = data;
    }

    updateElement.textContent =
        "Terakhir diperbarui: " +
        new Date().toLocaleTimeString();
});

// Ketika terjadi error
client.on("error", function (error) {
    statusElement.textContent = "Koneksi MQTT mengalami error";
    console.error(error);
});

// Ketika broker offline
client.on("offline", function () {
    statusElement.textContent = "MQTT Broker offline";
    statusElement.style.background = "#991b1b";
});
