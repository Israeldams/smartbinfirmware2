#include "sensors.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/

void initializeSensors()
{
    pinMode(WASTE_TRIG_PIN, OUTPUT);
    pinMode(WASTE_ECHO_PIN, INPUT);

    pinMode(APPROACH_TRIG_PIN, OUTPUT);
    pinMode(APPROACH_ECHO_PIN, INPUT);

    pinMode(BATTERY_ADC_PIN, INPUT);
}

/*****************************************************
 * ULTRASONIC
 *****************************************************/

float readDistance(uint8_t trigPin,
                   uint8_t echoPin)
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    long duration =
        pulseIn(echoPin, HIGH, 30000);

    if(duration == 0)
        return -1;

    return duration * 0.0343 / 2.0;
}

/*****************************************************
 * BIN LEVEL
 *****************************************************/

int calculateFillPercentage()
{
    if(!lidClosed)
        return fillPercentage;

    float distance =
        readDistance(
            WASTE_TRIG_PIN,
            WASTE_ECHO_PIN
        );

    if(distance < 0)
        return fillPercentage;

    float empty =
        getBinEmptyDistance();

    float full =
        getBinFullDistance();

    if(distance >= empty)
        return 0;

    if(distance <= full)
        return 100;

    float percent =
        ((empty - distance) /
        (empty - full)) * 100.0;

    percent = constrain(percent,0,100);

    fillPercentage = (int)percent;

    return fillPercentage;
}

/*****************************************************
 * USER DETECTION
 *****************************************************/

bool detectUser()
{
    float distance =
        readDistance(
            APPROACH_TRIG_PIN,
            APPROACH_ECHO_PIN
        );

    if(distance < 0)
        return false;

    if(distance > APPROACH_THRESHOLD)
        return false;

    return true;
}

/*****************************************************
 * BATTERY VOLTAGE
 *****************************************************/

float readBatteryVoltage()
{
    int adc =
        analogRead(BATTERY_ADC_PIN);

    float voltage =
        (adc / ADC_RESOLUTION) *
        ADC_REFERENCE;

    voltage *=
        ((DIVIDER_R1 + DIVIDER_R2)
        / DIVIDER_R2);

    batteryVoltage = voltage;

    return batteryVoltage;
}

/*****************************************************
 * BATTERY PERCENTAGE
 *****************************************************/

int calculateBatteryPercentage()
{
    float voltage =
        readBatteryVoltage();

    /*
        3S Lithium Battery

        12.6V = 100%

        9.0V = 0%
    */

    float percent =
        ((voltage - 9.0) /
        (12.6 - 9.0)) * 100.0;

    percent =
        constrain(percent,0,100);

    batteryPercentage =
        (int)percent;

    return batteryPercentage;
}