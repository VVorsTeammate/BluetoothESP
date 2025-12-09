#include "BFED.h"


BFED::BFED(){
    _bluetoothController = BluetoothController::GetInstance();
}

BFED* BFED::GetInstance(){
    if(_bfed == nullptr){
        _bfed = new BFED();
        }
        return _bfed;
}


void BFED::SendMessage(){
    Serial.println("SendMessage");
    
    _bluetoothController->Connect();
    delay(4000);
    _bluetoothController->GetSizeDir();
    uint16_t i = 0;
    int count = 0;
    if(_currentDevice == nullptr){
        Serial.println("Where devices?");
        _bs.disconnect();
        DeviceController::Next();
        return;
    }
    
    if(_bluetoothController->IsConnectFl()){
        while(i < _currentDevice->GetDirAll()){
            _bluetoothController->GetMsgDir(i);
            delay(2000);
            Serial2.write(_buffer, _size_buf);
            Serial.println("Shapka!");

            bool flag = true;
            uint16_t j = 0;
            uint16_t k = 0;
            while(flag){
                j = 0;
                bool flagforfile = true;
                while (j < 4){
                        if (j < 3){
                            flag = _bluetoothController->GetMsgFile(k, flagforfile);
                        }
                        else flag = false;
                        j++;
                        Serial.println("Send to second ESP");
                        //Serial2.println(String(_buffer, _size_buf));
                        Serial2.write(_buffer, _size_buf);
                        delay(600);
                    }
                    k++;
                }
                delay(60000);
                i++;
            }
        }
    _bs.disconnect();
    DeviceController::Next();
    delay(1000);
}

void BFED::GetSetting(){
    Serial.println("GetSetting");
    String str;
    while(Serial2.available() > 0){
        str = Serial2.readStringUntil('\n');
        Serial.println(str);
    }
    AppendAll(str);
}

void BFED::AppendAll(String str){
    while(_realSize != 0){
        Clear(_currentDevice->GetMacAdress());
        Next();
    }
    for(int i = 0; i < 2; i++){
        Append(MACadd(str));
    }
}

uint8_t* BFED::MACadd(String mac){
    std::string str = mac.c_str();
    str.erase(0, str.length() - 18);
    char* macAdr = const_cast<char*>(str.c_str());
    uint8_t *adress = new uint8_t [6];
    int values[6];
    int i;
    if( 6 == sscanf(macAdr, "%x:%x:%x:%x:%x:%x%*c",&values[0], &values[1], &values[2],&values[3], &values[4], &values[5] ) ){
        for( i = 0; i < 6; ++i ){
            adress[i] = (uint8_t) values[i];
        }
    } 
    return adress;
}