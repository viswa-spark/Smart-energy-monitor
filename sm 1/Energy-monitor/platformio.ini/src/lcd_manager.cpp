#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "lcd_manager.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

void initLCD()
{
    Wire.begin(21, 22);

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Energy Monitor");

    lcd.setCursor(0, 1);
    lcd.print("Starting...");

    delay(2000);
}

void displayData(EnergyData data)
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Volt:");
    lcd.print(data.voltage, 1);
    lcd.print("V");
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Curr:");
    lcd.print(data.current, 3);
    lcd.print("A");
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Power:");
    lcd.print(data.power, 1);
    lcd.print("W");
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Energy:");
    lcd.print(data.energy, 3);
    lcd.print("kWh");
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Freq:");
    lcd.print(data.frequency, 1);
    lcd.print("Hz");
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PF:");
    lcd.print(data.pf, 2);
    delay(2000);
}