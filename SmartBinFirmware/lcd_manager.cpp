#include "lcd_manager.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/

void initializeDisplay()
{
    lcd.init();

    lcd.backlight();

    lcd.clear();
}

/*****************************************************
 * BASIC DISPLAY
 *****************************************************/

void clearLCD()
{
    lcd.clear();
}

void showLCD(String line1,
             String line2)
{
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print(line1);

    lcd.setCursor(0,1);
    lcd.print(line2);

    Serial.println("----------------");
    Serial.println(line1);
    Serial.println(line2);
    Serial.println("----------------");
}

/*****************************************************
 * BOOT
 *****************************************************/

void showBootScreen()
{
    showLCD(
        "EverythingTech",
        "Booting..."
    );
}

/*****************************************************
 * WIFI
 *****************************************************/

void showWiFiConnecting()
{
    showLCD(
        "Connecting",
        "WiFi..."
    );
}

void showWiFiConnected()
{
    showLCD(
        "WiFi Connected",
        ""
    );
}

/*****************************************************
 * PROVISION
 *****************************************************/

void showProvisioning()
{
    showLCD(
        "Provisioning",
        "Please Wait"
    );
}

void showProvisionSuccess()
{
    showLCD(
        "Provisioned",
        "Success"
    );
}

/*****************************************************
 * FINGERPRINT
 *****************************************************/

void showFingerprintEnroll()
{
    showLCD(
        "Enroll",
        "Fingerprint"
    );
}

/*****************************************************
 * TELEGRAM
 *****************************************************/

void showTelegramWaiting()
{
    showLCD(
        "Register",
        "Telegram"
    );
}

/*****************************************************
 * NORMAL OPERATION
 *****************************************************/

void showIdleScreen()
{
    String line2 =
        "Fill " +
        String(fillPercentage) +
        "%";

    showLCD(
        "Ready",
        line2
    );
}

void showOpeningScreen()
{
    showLCD(
        "Opening",
        "Please Wait"
    );
}

void showOpenScreen()
{
    showLCD(
        "Door Open",
        "Dispose Waste"
    );
}

void showClosingScreen()
{
    showLCD(
        "Closing",
        "Please Wait"
    );
}

/*****************************************************
 * FULL BIN
 *****************************************************/

void showBinFull()
{
    showLCD(
        "BIN FULL",
        "Scan Finger"
    );
}

/*****************************************************
 * ERROR
 *****************************************************/

void showError(String message)
{
    showLCD(
        "ERROR",
        message
    );
}