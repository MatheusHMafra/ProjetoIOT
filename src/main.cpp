#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const int DHT_PIN = D2;
#define DHT_TYPE DHT11

const int LED_PIN = LED_BUILTIN;
const char *ssid = "Matheus-2.4g";
const char *password = "wlgb9747";
const char *mqtt_server = "broker.hivemq.com";

DHT dhtSensor(DHT_PIN, DHT_TYPE);

WiFiClient WOKWI_Client;
PubSubClient client(WOKWI_Client);
String mqttTopicTemp = "graduacao/iot/grupo_4/temperatura";
String mqttTopicHum = "graduacao/iot/grupo_4/umidade";

void setup_wifi()
{
  delay(10);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
  }

  for (int i = 0; i < 3; i++)
  {
    digitalWrite(LED_PIN, LOW);
    delay(120);
    digitalWrite(LED_PIN, HIGH);
    delay(120);
  }
}

void reconnect()
{
  while (!client.connected())
  {
    Serial.print("Attempting MQTT connection...");
    String clientId = String("ESP8266Client-") + String(ESP.getChipId(), HEX);
    if (!client.connect(clientId.c_str()))
    {
      delay(5000);
    }
  }
}

void SEND_DHT()
{
  float temperature = dhtSensor.readTemperature();
  float humidity = dhtSensor.readHumidity();

  digitalWrite(LED_PIN, LOW);
  client.publish(mqttTopicTemp.c_str(), String(temperature, 1).c_str());
  client.publish(mqttTopicHum.c_str(), String(humidity, 1).c_str());
  delay(80);
  digitalWrite(LED_PIN, HIGH);

  delay(10000);
  return;
}

void setup()
{
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  setup_wifi();
  pinMode(DHT_PIN, INPUT_PULLUP);
  dhtSensor.begin();
  delay(3000);
  client.setServer(mqtt_server, 1883);
}

void loop()
{
  if (!client.connected())
  {
    reconnect();
  }
  client.loop();
  SEND_DHT();
}