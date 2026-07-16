#include "BLEManager.h"
#include "WiFiManager.h"
#include "StateMachine.h"
#include "TemperatureManager.h"
#include "Logger.h"
#include "StorageManager.h"

BLEManager bleManager;

// Characteristic Callbacks for receiving WiFi SSID
class WiFiProvisionSSIDCallbacks : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic* pCharacteristic) {
        std::string value = pCharacteristic->getValue();
        if (value.length() > 0 && value.length() <= 32) {
            strncpy(bleManager.m_provisionSSID, value.c_str(), sizeof(bleManager.m_provisionSSID) - 1);
            bleManager.m_provisionSSID[value.length()] = '\0';
            logger.logWarning("BLE: SSID written");
        }
    }
};

// Characteristic Callbacks for receiving WiFi Password and triggering connection
class WiFiProvisionPassCallbacks : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic* pCharacteristic) {
        std::string value = pCharacteristic->getValue();
        if (value.length() > 0 && value.length() <= 64) {
            strncpy(bleManager.m_provisionPass, value.c_str(), sizeof(bleManager.m_provisionPass) - 1);
            bleManager.m_provisionPass[value.length()] = '\0';
            bleManager.m_credentialsReceived = true;
            logger.logWarning("BLE: Password written & credentials latch active");
        }
    }
};

BLEManager::BLEManager()
    : m_initialized(false),
      m_advertising(false),
      m_enabled(true),
      m_credentialsReceived(false),
      m_pServer(nullptr),
      m_pService(nullptr),
      m_pSSIDChar(nullptr),
      m_pPassChar(nullptr),
      m_pInfoChar(nullptr) {
    m_provisionSSID[0] = '\0';
    m_provisionPass[0] = '\0';
}

void BLEManager::begin() {
    SystemSettings settings = storageManager.loadSettings();
    
    // Initialize BLE Device
    BLEDevice::init(settings.deviceName);
    
    // Create BLE Server
    m_pServer = BLEDevice::createServer();
    
    // Create BLE Service
    m_pService = m_pServer->createService("4fafc201-1fb5-459e-8fcc-c5c9c331914b");
    
    // Create Characteristics
    m_pSSIDChar = m_pService->createCharacteristic(
        "beb5483e-36e1-4688-b7f5-ea07361b26a8",
        BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_READ
    );
    m_pSSIDChar->setCallbacks(new WiFiProvisionSSIDCallbacks());

    m_pPassChar = m_pService->createCharacteristic(
        "cba1e984-0d3c-497d-b52b-bf2d8e4125b2",
        BLECharacteristic::PROPERTY_WRITE
    );
    m_pPassChar->setCallbacks(new WiFiProvisionPassCallbacks());

    m_pInfoChar = m_pService->createCharacteristic(
        "eef3d810-5678-4a92-b13c-1df5c9384bc2",
        BLECharacteristic::PROPERTY_READ
    );
    
    // Start Service
    m_pService->start();
    m_initialized = true;
    
    // Start advertising initially
    startAdvertising();
    logger.logWarning("BLE Manager initialized & advertising");
}

void BLEManager::update() {
    if (!m_initialized) return;

    // 1. Commit received WiFi configuration
    if (m_credentialsReceived) {
        m_credentialsReceived = false;
        logger.logWarning("BLE provisioning triggering WiFi connection...");
        wifiManager.setCredentials(m_provisionSSID, m_provisionPass);
    }

    // 2. Control advertising based on cooking state
    State state = stateMachine.getCurrentState();
    bool isCookingState = (state == State::PREHEATING || state == State::LOWERING || 
                           state == State::COOKING || state == State::LIFTING || 
                           state == State::FLIPPING || state == State::FINISHED);

    if (isCookingState && m_advertising) {
        stopAdvertising();
        logger.logWarning("BLE Advertising stopped: Cooking in progress");
    } else if (!isCookingState && !m_advertising && m_enabled) {
        startAdvertising();
        logger.logWarning("BLE Advertising started: Idle");
    }

    // 3. Update Status Information (Read-only attribute)
    if (m_advertising) {
        char infoBuf[96];
        snprintf(infoBuf, sizeof(infoBuf), "Device:%s;State:%s;TempL:%.1f;TempR:%.1f;IP:%s",
                 storageManager.loadSettings().deviceName,
                 stateMachine.getStateString(),
                 temperature.getLeftTemp(),
                 temperature.getRightTemp(),
                 wifiManager.getIPAddress().c_str());
        m_pInfoChar->setValue(infoBuf);
    }
}

void BLEManager::startAdvertising() {
    if (!m_initialized || m_advertising) return;
    
    BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID("4fafc201-1fb5-459e-8fcc-c5c9c331914b");
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  // functions that help with iPhone connections
    pAdvertising->setMinPreferred(0x12);
    
    BLEDevice::startAdvertising();
    m_advertising = true;
}

void BLEManager::stopAdvertising() {
    if (!m_initialized || !m_advertising) return;
    
    BLEDevice::getAdvertising()->stop();
    m_advertising = false;
}

void BLEManager::setEnabled(bool enabled) {
    m_enabled = enabled;
    if (!enabled && m_advertising) {
        stopAdvertising();
    }
}

bool BLEManager::isAdvertising() const {
    return m_advertising;
}
