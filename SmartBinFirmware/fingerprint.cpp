#include "fingerprint.h"
#include "preferences_manager.h"

/*****************************************************
 * CHECK DATABASE
 *****************************************************/

void checkFingerprintDatabase()
{
    finger.getTemplateCount();

    Serial.print("Fingerprint Templates: ");
    Serial.println(finger.templateCount);

    if(finger.templateCount > 0)
    {
        fingerprintEnrolled = true;
        setFingerprintEnrolled(true);
    }
    else
    {
        fingerprintEnrolled = false;
        setFingerprintEnrolled(false);
    }
}

/*****************************************************
 * INFORMATION
 *****************************************************/

bool fingerprintsExist()
{
    finger.getTemplateCount();

    return finger.templateCount > 0;
}

uint16_t fingerprintCount()
{
    finger.getTemplateCount();

    return finger.templateCount;
}

/*****************************************************
 * VERIFY
 *****************************************************/

bool verifyFingerprint()
{
    if(finger.getImage() != FINGERPRINT_OK)
        return false;

    if(finger.image2Tz() != FINGERPRINT_OK)
        return false;

    if(finger.fingerSearch() != FINGERPRINT_OK)
        return false;

    Serial.print("Fingerprint ID: ");
    Serial.println(finger.fingerID);

    return true;
}

/*****************************************************
 * ENROLL
 *****************************************************/

bool enrollFingerprint(uint16_t id)
{
    lcd.clear();
    lcd.print("Place Finger");

    while(finger.getImage() != FINGERPRINT_OK)
    {
        delay(50);
    }

    if(finger.image2Tz(1) != FINGERPRINT_OK)
        return false;

    lcd.clear();
    lcd.print("Remove Finger");

    delay(2000);

    while(finger.getImage() != FINGERPRINT_NOFINGER)
    {
        delay(50);
    }

    lcd.clear();
    lcd.print("Place Again");

    while(finger.getImage() != FINGERPRINT_OK)
    {
        delay(50);
    }

    if(finger.image2Tz(2) != FINGERPRINT_OK)
        return false;

    if(finger.createModel() != FINGERPRINT_OK)
        return false;

    if(finger.storeModel(id) != FINGERPRINT_OK)
        return false;

    fingerprintEnrolled = true;

    setFingerprintEnrolled(true);

    Serial.println("Fingerprint Enrolled");

    return true;
}

/*****************************************************
 * DELETE ONE
 *****************************************************/

bool deleteFingerprint(uint16_t id)
{
    if(finger.deleteModel(id) != FINGERPRINT_OK)
        return false;

    checkFingerprintDatabase();

    return true;
}

/*****************************************************
 * DELETE ALL
 *****************************************************/

bool deleteAllFingerprints()
{
    if(finger.emptyDatabase() != FINGERPRINT_OK)
        return false;

    fingerprintEnrolled = false;

    setFingerprintEnrolled(false);

    Serial.println("Fingerprint Database Cleared");

    return true;
}