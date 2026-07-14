#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

#include "config.h"
#include "wifi_manager.h"
#include "mqtt_manager.h"
#include "pzem_manager.h"
#include "lcd_manager.h"
#include "sms_manager.h"

WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastSMS = 0;

void setup()
{
    Serial.begin(115200);

    initLCD();
    initPZEM();

    setupWiFi();
    setupMQTT(mqttClient);
}

void loop()
{
    if (!mqttClient.connected())
    {
        reconnectMQTT(mqttClient);
    }

    mqttClient.loop();

    EnergyData data = readEnergyData();

    Serial.printf("V: %.1fV  I: %.3fA  P: %.1fW  E: %.3fkWh  F: %.1fHz  PF: %.2f\n",
                  data.voltage,
                  data.current,
                  data.power,
                  data.energy,
                  data.frequency,
                  data.pf);

    publishData(
        mqttClient,
        data.voltage,
        data.current,
        data.power,
        data.energy,
        data.frequency,
        data.pf);

    displayData(data);

    if (data.voltage > HIGH_VOLTAGE_LIMIT)
    {
        if (millis() - lastSMS > SMS_COOLDOWN)
        {
            Serial.println("High Voltage Detected!");
            sendSMS();
            lastSMS = millis();
        }
    }
}