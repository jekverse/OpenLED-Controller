#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <USB.h>
#include <USBHIDKeyboard.h>

// Konfigurasi WiFi
const char* ssid = "Laptop ela";
const char* password = "29Desember";

// Objek web server dan keyboard
WebServer server(80);
USBHIDKeyboard Keyboard;

// Fungsi untuk halaman utama
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
    <title>ESP32 Keyboard Controller</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial; text-align: center; margin: 50px; }
        .button { 
            background-color: #4CAF50; 
            border: none; 
            color: white; 
            padding: 20px 40px; 
            text-align: center; 
            font-size: 20px; 
            margin: 10px; 
            cursor: pointer; 
            border-radius: 10px;
        }
        .button:hover { background-color: #45a049; }
        .button:active { background-color: #3e8e41; }
        h1 { color: #333; }
    </style>
</head>
<body>
    <h1>ESP32 Virtual Keyboard</h1>
    <p>Klik tombol untuk mengetik huruf:</p>
    
    <button class="button" onclick="sendKey('a')">Ketik A</button>
    <button class="button" onclick="sendKey('b')">Ketik B</button>
    <button class="button" onclick="sendKey('c')">Ketik C</button>
    
    <br><br>
    <button class="button" onclick="sendKey('space')" style="background-color: #008CBA;">Spasi</button>
    <button class="button" onclick="sendKey('enter')" style="background-color: #f44336;">Enter</button>
    
    <script>
        function sendKey(key) {
            fetch('/key?k=' + key)
                .then(response => response.text())
                .then(data => {
                    console.log('Response:', data);
                    // Visual feedback
                    event.target.style.backgroundColor = '#45a049';
                    setTimeout(() => {
                        event.target.style.backgroundColor = '';
                    }, 100);
                })
                .catch(error => console.error('Error:', error));
        }
    </script>
</body>
</html>
)rawliteral";
  
  server.send(200, "text/html", html);
}

// Fungsi untuk menangani input keyboard
void handleKeyPress() {
  String key = server.arg("k");
  
  if (key.length() > 0) {
    Serial.println("Menerima perintah ketik: " + key);
    
    if (key == "a") {
      Keyboard.print("a");
    } else if (key == "b") {
      Keyboard.print("b");
    } else if (key == "c") {
      Keyboard.print("c");
    } else if (key == "space") {
      Keyboard.print(" ");
    } else if (key == "enter") {
      Keyboard.println("");
    }
    
    server.send(200, "text/plain", "OK - Key pressed: " + key);
  } else {
    server.send(400, "text/plain", "Error: No key specified");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("Memulai ESP32 Keyboard Controller...");
  
  // Inisialisasi USB HID Keyboard
  Keyboard.begin();
  USB.begin();
  
  // Koneksi WiFi
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.println("WiFi terhubung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  
  // Setup web server routes
  server.on("/", handleRoot);
  server.on("/key", handleKeyPress);
  
  // Mulai web server
  server.begin();
  Serial.println("Web server dimulai!");
  Serial.println("Buka browser dan akses: http://" + WiFi.localIP().toString());
}

void loop() {
  server.handleClient();
}