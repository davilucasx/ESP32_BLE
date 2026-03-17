📡 ESP32 BLE Communication Example

This project demonstrates a simple Bluetooth Low Energy (BLE) communication using an ESP32. The ESP32 acts as a BLE server that can receive messages from a mobile device and send responses back.

🚀 Features

ESP32 works as a BLE server

Mobile device can send messages to ESP32

ESP32 receives and prints messages in the Serial Monitor

ESP32 automatically sends a response back to the mobile device

🧰 Requirements

ESP32 board

Arduino IDE

BLE library for ESP32 (BLEDevice, BLEServer, etc.)

A mobile app for BLE testing (like nRF Connect or serial bluetooth terminal)

📱 How It Works

The ESP32 starts a BLE server named "ESP32_BLE_TEST"

A BLE service and characteristic are created

The mobile device connects to the ESP32

When the mobile sends a message:

ESP32 prints the message in the Serial Monitor

ESP32 sends back: "Recebi sua mensagem!"

🔧 Code Explanation

A custom callback (MyCallbacks) is used to detect when data is written

The function onWrite() runs when the ESP32 receives data

Notifications are enabled so the ESP32 can respond automatically

▶️ How to Use

Upload the code to your ESP32

Open the Serial Monitor (115200 baud rate)

Use a BLE app on your phone

Connect to ESP32_BLE_TEST

Send a message

Check the response from the ESP32

💡 Example Output
onWrite foi chamado!
Recebido: Hello ESP32
📌 Notes

Make sure Bluetooth is enabled on your phone