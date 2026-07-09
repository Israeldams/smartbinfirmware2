#include "hardware.h"

/*****************************************************
 * SERIAL
 *****************************************************/

void initializeSerial()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("======================================");
    Serial.println("EverythingTech Smart Bin");
    Serial.println("Firmware v2.0.0");
    Serial.println("======================================");
}


/*****************************************************
 * LCD
 *****************************************************/

void initializeLCD()
{
    lcd.init();

    lcd.backlight();

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("EverythingTech");

    lcd.setCursor(0,1);
    lcd.print("Booting...");
}


/*****************************************************
 * GPIO
 *****************************************************/

void initializeGPIO()
{
    pinMode(WASTE_TRIG_PIN,OUTPUT);
    pinMode(WASTE_ECHO_PIN,INPUT);

    pinMode(APPROACH_TRIG_PIN,OUTPUT);
    pinMode(APPROACH_ECHO_PIN,INPUT);

    pinMode(SOLENOID_PIN,OUTPUT);

    pinMode(LIMIT_SWITCH_PIN,INPUT_PULLUP);

    pinMode(DOOR_SWITCH_PIN,INPUT_PULLUP);

    pinMode(RESET_BUTTON_PIN,INPUT_PULLUP);

    pinMode(BATTERY_ADC_PIN,INPUT);

    digitalWrite(SOLENOID_PIN,LOW);
}


/*****************************************************
 * PWM
 *****************************************************/

void initializePWM()
{
    ledcSetup(
        PWM_CHANNEL,
        PWM_FREQUENCY,
        PWM_RESOLUTION
    );

    ledcAttachPin(
        MOTOR_PWM_PIN,
        PWM_CHANNEL
    );

    ledcWrite(
        PWM_CHANNEL,
        0
    );
}


/*****************************************************
 * FINGERPRINT
 *****************************************************/

void initializeFingerprint()
{
    FPSerial.begin(
        FP_BAUDRATE,
        SERIAL_8N1,
        FP_RX_PIN,
        FP_TX_PIN
    );

    finger.begin(FP_BAUDRATE);

    if(!finger.verifyPassword())
    {
        lcd.clear();

        lcd.setCursor(0,0);
        lcd.print("FP Sensor");

        lcd.setCursor(0,1);
        lcd.print("Not Found");

        Serial.println("Fingerprint sensor not detected.");

        systemState = ERROR_MODE;

        while(true)
        {
            delay(100);
        }
    }

    Serial.println("Fingerprint Ready");
}


/*****************************************************
 * ALL HARDWARE
 *****************************************************/

void initializeHardware()
{
    initializeSerial();

    initializeLCD();

    initializeGPIO();

    initializePWM();

    initializeFingerprint();

    Serial.println("Hardware Initialized.");
}