#include "wifi_utils.h"

#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>

static const char * WIFI_PREFS_NS = "wifi";
static const char * WIFI_PREFS_KEY_SSID = "ssid";
static const char * WIFI_PREFS_KEY_PWD = "password";

static char wifi_ssid[33] = "";
static char wifi_password[64] = "";

void wifi_utils_begin(const char * ssid, const char * password)
{
    if(ssid == NULL || password == NULL) return;

    strlcpy(wifi_ssid, ssid, sizeof(wifi_ssid));
    strlcpy(wifi_password, password, sizeof(wifi_password));

    WiFi.mode(WIFI_STA);
    WiFi.begin(wifi_ssid, wifi_password);
}

bool wifi_utils_load_saved(void)
{
    Preferences prefs;
    if(!prefs.begin(WIFI_PREFS_NS, true)) return false;

    String ssid = prefs.getString(WIFI_PREFS_KEY_SSID, "");
    String password = prefs.getString(WIFI_PREFS_KEY_PWD, "");
    prefs.end();

    if(ssid.length() == 0) return false;

    wifi_utils_begin(ssid.c_str(), password.c_str());
    return true;
}

void wifi_utils_save_credentials(void)
{
    if(wifi_ssid[0] == '\0') return;

    Preferences prefs;
    if(!prefs.begin(WIFI_PREFS_NS, false)) return;

    prefs.putString(WIFI_PREFS_KEY_SSID, wifi_ssid);
    prefs.putString(WIFI_PREFS_KEY_PWD, wifi_password);
    prefs.end();
}

void wifi_utils_clear_credentials(void)
{
    Preferences prefs;
    if(!prefs.begin(WIFI_PREFS_NS, false)) return;

    prefs.remove(WIFI_PREFS_KEY_SSID);
    prefs.remove(WIFI_PREFS_KEY_PWD);
    prefs.end();
}

void wifi_utils_disconnect(void)
{
    WiFi.disconnect();
}

bool wifi_utils_is_connected(void)
{
    return (WiFi.status() == WL_CONNECTED);
}

const char * wifi_utils_get_ip(void)
{
    static char ip_str[16];
    strlcpy(ip_str, WiFi.localIP().toString().c_str(), sizeof(ip_str));
    return ip_str;
}

const char * wifi_utils_get_ssid(void)
{
    return wifi_ssid;
}
