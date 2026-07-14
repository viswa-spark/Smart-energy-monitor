#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <PubSubClient.h>

void setupMQTT(PubSubClient &client);
void reconnectMQTT(PubSubClient &client);
void publishData(PubSubClient &client,
                 float voltage,
                 float current,
                 float power,
                 float energy,
                 float frequency,
                 float pf);

#endif