#ifndef BMS_HANDLER_H
#define BMS_HANDLER_H

#include "BMSClient.h"
#include <vector>

class BMSHandler {
public:
    BMSHandler();
    ~BMSHandler();
    
    // Initialization and connection
    void init(const char* macAddress);
    bool connect();
    bool isConnected();
    bool isReady();  // Connected and holding valid data
    void update();
    void disconnect();
    
    // Basic BMS data
    float getTotalVoltage() const;
    float getCurrent() const;
    int getSOC() const;
    int getTemperature() const;
    float getPower() const;
    
    // Additional BMS data
    float getCellVoltageSum() const;
    int getMosfetTemperature() const;
    String getSOH() const;
    float getRemainingCapacity() const;
    float getFullCapacity() const;
    String getProtectionState() const;
    String getHeatState() const;
    String getBalanceMemory() const;
    String getFailureState() const;
    String getBalancingState() const;
    String getBatteryState() const;
    uint32_t getDischargesCount() const;
    float getDischargesAhCount() const;
    std::vector<float> getCellVoltages() const;
    
    // Direct access to the full data set
    const BMSClient::BMSData& getRawData() const;

private:
    BMSClient bmsClient;
    float lastPower;
    unsigned long lastConnectionAttempt;
    const unsigned long reconnectInterval = 5000; // 5 seconds between reconnection attempts
};

#endif // BMS_HANDLER_H
