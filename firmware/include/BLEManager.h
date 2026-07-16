#pragma once
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

/**
 * @brief Manages BLE for provisioning, discovery, and device information.
 * Disables itself automatically during active cooking states to comply with requirements.
 */
class BLEManager {
public:
    /**
     * @brief Construct a new BLEManager object.
     */
    BLEManager();

    /**
     * @brief Initializes the BLE stack, GATT server, and advertising.
     */
    void begin();

    /**
     * @brief Non-blocking updates. Starts/stops BLE depending on the cooking state.
     */
    void update();

    /**
     * @brief Starts BLE advertising (enables discovery).
     */
    void startAdvertising();

    /**
     * @brief Stops BLE advertising (disables discovery).
     */
    void stopAdvertising();

    /**
     * @brief Sets whether BLE should be active.
     */
    void setEnabled(bool enabled);

    /**
     * @brief Checks if BLE advertising is currently active.
     * @return true if advertising.
     */
    bool isAdvertising() const;

private:
    bool m_initialized;                 ///< True if BLE stack has been initialized
    bool m_advertising;                 ///< True if advertising is active
    bool m_enabled;                     ///< Operational state request flag
    char m_provisionSSID[33];           ///< Buffer for WiFi SSID write
    char m_provisionPass[65];           ///< Buffer for WiFi Password write
    bool m_credentialsReceived;         ///< Latch for committing written credentials

    BLEServer* m_pServer;               ///< BLE Server instance
    BLEService* m_pService;             ///< Main service
    BLECharacteristic* m_pSSIDChar;     ///< SSID write characteristic
    BLECharacteristic* m_pPassChar;     ///< Password write characteristic
    BLECharacteristic* m_pInfoChar;     ///< Device status read characteristic

    friend class WiFiProvisionSSIDCallbacks;
    friend class WiFiProvisionPassCallbacks;
};

extern BLEManager bleManager;
