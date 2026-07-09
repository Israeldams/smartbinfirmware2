#include "motor.h"
#include "sensors.h"
/*****************************************************
 * INITIALIZATION
 *****************************************************/

void initializeMotor()
{
    motorStop();
    lockBin();
}

/*****************************************************
 * MOTOR
 *****************************************************/

void motorRun(uint8_t speed)
{
    ledcWrite(PWM_CHANNEL, speed);
}

void motorStop()
{
    ledcWrite(PWM_CHANNEL, 0);
}

/*****************************************************
 * SOLENOID
 *****************************************************/

void unlockBin()
{
    digitalWrite(SOLENOID_PIN, HIGH);
}

void lockBin()
{
    digitalWrite(SOLENOID_PIN, LOW);
}

/*****************************************************
 * OPEN
 *****************************************************/

void openLid()
{
    unlockBin();

    lidClosed = false;

    currentStatus = "OPENING";

    systemState = OPENING;

    motorRun(MOTOR_OPEN_SPEED);
}

/*****************************************************
 * CLOSE
 *****************************************************/

void closeLid()
{
    currentStatus = "CLOSING";

    systemState = CLOSING;

    motorRun(MOTOR_CLOSE_SPEED);
}

/*****************************************************
 * MOTOR STATE MACHINE
 *****************************************************/

void handleMotor()
{
    switch(systemState)
    {
        case OPENING:

            if(digitalRead(LIMIT_SWITCH_PIN) == LOW)
            {
                motorStop();

                systemState = OPEN;

                currentStatus = "OPEN";

                Serial.println("Lid Open");
            }

            break;

        case OPEN:

            if(!detectUser())
            {
                static unsigned long closeTimer = millis();

                if(millis() - closeTimer > 3000)
                {
                    closeLid();
                }
            }
            else
            {
                closeTimer = millis();
            }

            break;

        case CLOSING:

            if(digitalRead(DOOR_SWITCH_PIN) == LOW)
            {
                motorStop();

                lidClosed = true;

                lockBin();

                systemState = IDLE;

                currentStatus = "NORMAL";

                Serial.println("Lid Closed");
            }

            break;

        default:

            break;
    }
}