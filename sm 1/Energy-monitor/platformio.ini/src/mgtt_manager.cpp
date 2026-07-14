#include <WiFi.h>
#include <PubSubClient.h>

#include "mqtt_manager.h"
#include "config.h"

void setupMQTT(PubSubClient &client)
{
    client.setServer(MQTT_SERVER, MQTT_PORT);
}

void reconnectMQTT(PubSubClient &client)
{
    while (!client.connected())
    {
        Serial.print("Connecting to MQTT...");

        String clientID = "ESP32-" + String(random(1000, 9999));

        if (client.connect(clientID.c_str()))
        {
            Serial.println("Connected");
        }
        else
        {
            Serial.print("Failed, rc=");
            Serial.println(client.state());
            delay(2000);
        }
    }
}

void publishData(PubSubClient &client,
                 float voltage,
                 float current,
                 float power,
                 float energy,
                 float frequency,
                 float pf)
{
    client.publish(TOPIC_VOLTAGE, String(voltage, 1).c_str(), true);
    client.publish(TOPIC_CURRENT, String(current, 3).c_str(), true);
    client.publish(TOPIC_POWER, String(power, 1).c_str(), true);
    client.publish(TOPIC_ENERGY, String(energy, 3).c_str(), true);
    client.publish(TOPIC_FREQUENCY, String(frequency, 1).c_str(), true);
    client.publish(TOPIC_PF, String(pf, 2).c_str(), true);

    String json = "{";
    json += "\"V\":" + String(voltage, 1) + ",";
    json += "\"I\":" + String(current, 3) + ",";
    json += "\"P\":" + String(power, 1) + ",";
    json += "\"E\":" + String(energy, 3) + ",";
    json += "\"F\":" + String(frequency, 1) + ",";
    json += "\"PF\":" + String(pf, 2);
    json += "}";

    client.publish(TOPIC_JSON, json.c_str(), true);
}