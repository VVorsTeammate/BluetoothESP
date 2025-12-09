#include "DeviceController.h"

void DeviceController::Append(uint8_t* macadr){
    Serial.println("Append");
    if(_realSize == 0){
        Serial.println("Append1");
        Device* newDevice = new Device(macadr);
        _devices[_realSize] = newDevice;
        _realSize++;
        _currentDevice = _devices[0];
        _indexCurDevice = 0;
        return;
    }
    else if(_realSize == 2){
        Serial.println("Append2");
        return;
    }

    for (int i = 0; i < _realSize; i ++){
        int count = 0;
        for (int j = 0; j < 6; j ++){
            if (_devices[i]->GetMacAdress()[j] == macadr[j]){
                count++;
            }
        }
        if (count == 6){
            return ;
        }
    }
    Device* newDevice = new Device(macadr);
    _devices[_realSize] = newDevice;
}

size_t DeviceController::GetSize(){
    return _realSize;
}

DeviceController::DeviceController(){}

Device* DeviceController::GetCurrentDiv(){
    return _currentDevice;
}

void DeviceController::Next(){
    Serial.println("Next");
    if (_indexCurDevice == (2 - 1)){
        _indexCurDevice = 0;
        
    }
    else {
        _indexCurDevice ++;
    }
    _currentDevice = _devices[_indexCurDevice];
}

void DeviceController::Clear(uint8_t* mac){
    Serial.println("Clear");
    for (int i = 0; i < 2; i ++){
        if(_devices[i] == nullptr) break;
        int count = 0;
        for (int j = 0; j < 6; j ++){
            if (_devices[i]->GetMacAdress()[j] == mac[j]){
                count++;
            }
        }
        if (count == 6){
            delete _devices[i];
            _devices[i] = nullptr;
            i--;
            _realSize--;
        }
    }
}