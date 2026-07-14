#ifndef PZEM_MANAGER_H
#define PZEM_MANAGER_H

struct EnergyData
{
    float voltage;
    float current;
    float power;
    float energy;
    float frequency;
    float pf;
};

void initPZEM();
EnergyData readEnergyData();

#endif