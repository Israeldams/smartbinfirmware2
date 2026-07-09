#include "preferences_manager.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/

void initializePreferences()
{
    preferences.begin("SmartBin", false);

    provisioned = preferences.getBool(
        "Provisioned",
        false
    );

    telegramRegistered = preferences.getBool(
        "Telegram",
        false
    );

    fingerprintEnrolled = preferences.getBool(
        "Fingerprint",
        false
    );

    productID = preferences.getString(
        "ProductID",
        ""
    );

    apiKey = preferences.getString(
        "ApiKey",
        ""
    );

    Serial.println("Preferences Loaded");
}


/*****************************************************
 * PROVISIONED
 *****************************************************/

bool isProvisioned()
{
    return preferences.getBool(
        "Provisioned",
        false
    );
}

void setProvisioned(bool value)
{
    preferences.putBool(
        "Provisioned",
        value
    );

    provisioned = value;
}


/*****************************************************
 * PRODUCT ID
 *****************************************************/

String getProductID()
{
    return preferences.getString(
        "ProductID",
        ""
    );
}

void setProductID(String value)
{
    preferences.putString(
        "ProductID",
        value
    );

    productID = value;
}


/*****************************************************
 * API KEY
 *****************************************************/

String getApiKey()
{
    return preferences.getString(
        "ApiKey",
        ""
    );
}

void setApiKey(String value)
{
    preferences.putString(
        "ApiKey",
        value
    );

    apiKey = value;
}


/*****************************************************
 * TELEGRAM
 *****************************************************/

bool isTelegramRegistered()
{
    return preferences.getBool(
        "Telegram",
        false
    );
}

void setTelegramRegistered(bool value)
{
    preferences.putBool(
        "Telegram",
        value
    );

    telegramRegistered = value;
}


/*****************************************************
 * FINGERPRINT
 *****************************************************/

bool isFingerprintEnrolled()
{
    return preferences.getBool(
        "Fingerprint",
        false
    );
}

void setFingerprintEnrolled(bool value)
{
    preferences.putBool(
        "Fingerprint",
        value
    );

    fingerprintEnrolled = value;
}


/*****************************************************
 * BIN EMPTY DISTANCE
 *****************************************************/

float getBinEmptyDistance()
{
    return preferences.getFloat(
        "BinEmpty",
        BIN_EMPTY_DISTANCE
    );
}

void setBinEmptyDistance(float value)
{
    preferences.putFloat(
        "BinEmpty",
        value
    );
}


/*****************************************************
 * BIN FULL DISTANCE
 *****************************************************/

float getBinFullDistance()
{
    return preferences.getFloat(
        "BinFull",
        BIN_FULL_DISTANCE
    );
}

void setBinFullDistance(float value)
{
    preferences.putFloat(
        "BinFull",
        value
    );
}
void resetWiFiSettings()
{
    preferences.remove("wifiSSID");
    preferences.remove("wifiPASS");
}