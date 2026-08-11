#ifndef WIFI_UTILS_H
#define WIFI_UTILS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

/**
 * @brief Start connecting to the given WiFi network as a station (non-blocking).
 *
 * @param ssid     The network SSID
 * @param password The network password
 */
void wifi_utils_begin(const char * ssid, const char * password);

/**
 * @brief Try to load the saved credentials from NVS and start connecting.
 *
 * @return true if credentials were found in NVS and a connection attempt started,
 *         false if no saved credentials exist
 */
bool wifi_utils_load_saved(void);

/**
 * @brief Persist the current SSID/password to NVS.
 */
void wifi_utils_save_credentials(void);

/**
 * @brief Remove the saved credentials from NVS.
 */
void wifi_utils_clear_credentials(void);

/**
 * @brief Disconnect from the current WiFi network.
 */
void wifi_utils_disconnect(void);

/**
 * @brief Check whether the WiFi connection is established.
 *
 * @return true if connected, otherwise false
 */
bool wifi_utils_is_connected(void);

/**
 * @brief Get the current IP address string ("0.0.0.0" if not connected).
 *
 * @return Pointer to a static string, valid until the next call.
 */
const char * wifi_utils_get_ip(void);

/**
 * @brief Get the SSID used for the current/last connection attempt.
 *
 * @return Pointer to a static string, valid until the next begin() call.
 */
const char * wifi_utils_get_ssid(void);

#ifdef __cplusplus
}
#endif

#endif /* WIFI_UTILS_H */
