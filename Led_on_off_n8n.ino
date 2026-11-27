#include <WiFi.h>
#include <PubSubClient.h>

// --- WiFi and MQTT Credentials ---
const char* ssid = "HOME";
const char* password = "19621962";
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "n8n_Turning_LED";

// --- Hardware Pin ---
const int LED_PIN = 2;

// --- Global Objects ---
WiFiClient espClient;
PubSubClient client(espClient);

// ===== MQTT Message Callback Function (معالجة النص المباشر) =====
void callback(char* topic, byte* payload, unsigned int length) {
  // تجميع الـ payload لنص (String)
  String command = "";
  for (unsigned int i = 0; i < length; i++) {
    command += (char)payload[i];
  }
  command.trim(); // تنظيف أي مسافات أو رموز مخفية

  Serial.print("Received command: ");
  Serial.println(command);

  if (command == "ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED turned ON");
  } 
  else if (command == "OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED turned OFF");
  }
}

// ===== MQTT Reconnect Function =====
void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");

    String clientId = "ESP32-Hala-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      client.subscribe(topic);
      Serial.print("Subscribed to topic: ");
      Serial.println(topic);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

// ===== Setup Function =====
void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);   // تأكد إن الـ LED مطفي في البداية

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("Starting...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi!");
    return;
  }

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  client.setKeepAlive(60);
  client.setSocketTimeout(2); // ضفتها بعد ما كاننت استجابة اللد للأمر بطيئة وهي شبه الdelay
}

// ===== Main Loop =====
void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
