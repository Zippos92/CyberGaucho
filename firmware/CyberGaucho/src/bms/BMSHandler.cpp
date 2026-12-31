#include "BMSHandler.h"

BMSHandler::BMSHandler() : lastPower(0), lastConnectionAttempt(0) {
}

BMSHandler::~BMSHandler() {
}

void BMSHandler::init(const char* macAddress) {
    bmsClient.init(macAddress);
}

bool BMSHandler::connect() {
    bool ok = bmsClient.connect();
    // connect() blocks, so the interval starts when the attempt ends
    lastConnectionAttempt = millis();
    return ok;
}

bool BMSHandler::isConnected() {
    return bmsClient.isConnected();
}

bool BMSHandler::isReady() {
    return bmsClient.isConnected() && bmsClient.hasData();
}

void BMSHandler::disconnect() {
    bmsClient.disconnect();
}

void BMSHandler::update() {
    if(isConnected()) {
        bmsClient.update();
        // Update the calculated power
        lastPower = getTotalVoltage() * getCurrent();
    } else {
        // Try to reconnect if disconnected (rate limited)
        if (millis() - lastConnectionAttempt >= reconnectInterval) {
            Serial.println("Reconnecting to the BMS...");
            connect();
        }
    }
}

float BMSHandler::getTotalVoltage() const {
    return bmsClient.getTotalVoltage();
}

float BMSHandler::getCurrent() const {
    return bmsClient.getCurrent();
}

int BMSHandler::getSOC() const {
    return bmsClient.getSOC();
}

int BMSHandler::getTemperature() const {
    return bmsClient.getCellTemp();
}

float BMSHandler::getPower() const {
    return lastPower;
}

// Additional getters
float BMSHandler::getCellVoltageSum() const {
    return bmsClient.getCellVoltageSum();
}

int BMSHandler::getMosfetTemperature() const {
    return bmsClient.getMosfetTemp();
}

String BMSHandler::getSOH() const {
    return bmsClient.getSOH();
}

float BMSHandler::getRemainingCapacity() const {
    return bmsClient.getRemainingAh();
}

float BMSHandler::getFullCapacity() const {
    return bmsClient.getFullCapacityAh();
}

String BMSHandler::getProtectionState() const {
    return bmsClient.getProtectionState();
}

String BMSHandler::getHeatState() const {
    return bmsClient.getHeatState();
}

String BMSHandler::getBalanceMemory() const {
    return bmsClient.getBalanceMemory();
}

String BMSHandler::getFailureState() const {
    return bmsClient.getFailureState();
}

String BMSHandler::getBalancingState() const {
    return bmsClient.getBalancingState();
}

String BMSHandler::getBatteryState() const {
    return bmsClient.getBatteryState();
}

uint32_t BMSHandler::getDischargesCount() const {
    return bmsClient.getDischargesCount();
}

float BMSHandler::getDischargesAhCount() const {
    return bmsClient.getDischargesAhCount();
}

std::vector<float> BMSHandler::getCellVoltages() const {
    return bmsClient.getCellVoltages();
}

const BMSClient::BMSData& BMSHandler::getRawData() const {
    return bmsClient.getData();
}
