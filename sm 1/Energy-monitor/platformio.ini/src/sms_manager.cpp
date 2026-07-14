#include <WiFiClientSecure.h>
#include <HTTPClient.h>

#include "sms_manager.h"
#include "config.h"

void sendSMS()
{
    Serial.println("Sending SMS...");

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;

    String url = "https://www.circuitdigest.cloud/api/v1/send_sms?ID=" + String(TEMPLATE_ID);

    http.begin(client, url);

    http.addHeader("Authorization", API_KEY);
    http.addHeader("Content-Type", "application/json");

    String payload =
        "{\"mobiles\":\"" + String(MOBILE_NUMBER) +
        "\",\"var1\":\"Energy Meter\"" +
        ",\"var2\":\"High Voltage\"}";

    int code = http.POST(payload);

    Serial.print("HTTP Code: ");
    Serial.println(code);

    Serial.println(http.getString());

    http.end();
}