#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid ="Wokwi-GUEST";
const char* password ="";
const char* mqtt_server ="mqtt.eu.thingsboard.cloud"; 
const int mqtt_port = 1883; 
const char* access_token = "bae94vbn3pl0ovj2dmd9"; 
const char* telemetry_topic ="v1/devices/me/telemetry";

const char cipher_key = 'K'; 

WiFiClient espClient;
PubSubClient client(espClient);

String encryptXORBase64(String input) {
    String xorString = "";
    for (int i = 0; i < input.length(); i++) {
        xorString += (char)(input[i] ^ cipher_key);
    }
    
    int inputLen = xorString.length();
    int outputLen = ((inputLen + 2) / 3) * 4;
    char encoded[outputLen + 1];
    
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int i = 0, j = 0;
    while (i < inputLen) {
        uint32_t octet_a = i < inputLen ? (unsigned char)xorString[i++] : 0;
        uint32_t octet_b = i < inputLen ? (unsigned char)xorString[i++] : 0;
        uint32_t octet_c = i < inputLen ? (unsigned char)xorString[i++] : 0;
        uint32_t triple = (octet_a << 16) + (octet_b << 8) + octet_c;
        encoded[j++] = alphabet[(triple >> 18) & 0x3F];
        encoded[j++] = alphabet[(triple >> 12) & 0x3F];
        encoded[j++] = alphabet[(triple >> 6) & 0x3F];
        encoded[j++] = alphabet[triple & 0x3F];
    }
    
    int pad = (3 - (inputLen % 3)) % 3;
    for (int p = 0; p < pad; p++) {
        encoded[outputLen - 1 - p] = '=';
    }
    encoded[outputLen] = '\0';
    return String(encoded);
}

void setup_wifi() {
  Serial.println("Connecting WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected ✔️");
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Attempting MQTT connection...");
    if (client.connect("ESP32Client", access_token, NULL)) {
      Serial.println("MQTT Connected ✔️");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(18, OUTPUT);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) { 
    reconnect(); 
  }
  client.loop();

  int sensorValue = analogRead(34);
  float consommation = ((float)sensorValue / 4095.0) * 5000.0;

  if (consommation > 3000) {
    digitalWrite(18, HIGH); 
  } else {
    digitalWrite(18, LOW);
  }

  String rawValue = String(consommation);
  String encryptedValue = encryptXORBase64(rawValue);
  String payload = "{\"consumption\":\"" + encryptedValue + "\"}";

  Serial.print("Sending Encrypted Data: ");
  Serial.println(payload);

  client.publish(telemetry_topic, payload.c_str());
  delay(2000); 
}
