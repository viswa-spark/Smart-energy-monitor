#include <HardwareSerial.h>
#include <PZEM004Tv30.h>

#include "pzem_manager.h"

HardwareSerial PZEMSerial(2);
PZEM004Tv30 pzem(PZEMSerial, 17, 16);

void initPZEM()
{
    PZEMSerial.begin(9600);
}

EnergyData readEnergyData()
{
    EnergyData data;

    data.voltage = pzem.voltage();
    data.current = pzem.current();
    data.power = pzem.power();
    data.energy = pzem.energy();
    data.frequency = pzem.frequency();
    data.pf = pzem.pf();

    if (isnan(data.voltage) || data.voltage < 10)
    {
        data.current = 0;
        data.power = 0;
        data.energy = 0;
        data.frequency = 0;
        data.pf = 0;
    }

    return data;
}