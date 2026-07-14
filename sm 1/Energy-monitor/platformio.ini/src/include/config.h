#ifndef CONFIG_H
#define CONFIG_H

// ===========================
// WiFi Credentials
// ===========================
const char* WIFI_SSID = "YourSSID";
const char* WIFI_PASSWORD = "YourPassword";

// ===========================
// MQTT Settings
// ===========================
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

// MQTT Topics
const char* TOPIC_VOLTAGE   = "unique/energy/voltage";
const char* TOPIC_CURRENT   = "unique/energy/current";
const char* TOPIC_POWER     = "unique/energy/power";
const char* TOPIC_ENERGY    = "unique/energy/energy";
const char* TOPIC_FREQUENCY = "unique/energy/frequency";
const char* TOPIC_PF        = "unique/energy/pf";
const char* TOPIC_JSON      = "unique/energy/data";

// ===========================
// SMS Settings
// ===========================
const char* API_KEY = "yourapikey";
const char* DEVICE_ID = "ESP32_Tracker";
const char* TEMPLATE_ID = "101";
const char* MOBILE_NUMBER = "YourPhoneNumber";

// ===========================
// Alert Settings
// ===========================
const float HIGH_VOLTAGE_LIMIT = 255.0;
const unsigned long SMS_COOLDOWN = 60000;

#endif