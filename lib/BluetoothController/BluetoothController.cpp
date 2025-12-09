#include "BluetoothController.h"

void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param){
    switch (event)
    {
    case ESP_SPP_INIT_EVT:
        Serial.println("ESP_SPP_INIT_EVT");
        break;
    case ESP_SPP_UNINIT_EVT:
        Serial.println("ESP_SPP_UNINIT_EVT");
        break;
    case ESP_SPP_DISCOVERY_COMP_EVT:
        Serial.println("ESP_SPP_DISCOVERY_COMP_EVT");
        break;
    case ESP_SPP_OPEN_EVT:
        //Событие установки соединения
        break;
    case ESP_SPP_CLOSE_EVT:
        BluetoothController::GetInstance()->IsConnect = false;
        Serial.println("ESP_SPP_CLOSE_EVT");
        break;    
    case ESP_SPP_START_EVT:
        Serial.println("ESP_SPP_START_EVT");
        break;  
    case ESP_SPP_CL_INIT_EVT:
        BluetoothController::GetInstance()->IsConnect = true;
        Serial.println("ESP_SPP_CL_INIT_EVT");
        break;  
    case ESP_SPP_DATA_IND_EVT:
        //Событие возникает при получении данных
        break;  
    case ESP_SPP_CONG_EVT:
        Serial.println("ESP_SPP_CONG_EVT");
        break;  
    case ESP_SPP_WRITE_EVT:
        Serial.println("ESP_SPP_WRITE_EVT");
        break;  
    case ESP_SPP_SRV_OPEN_EVT:
        Serial.println("ESP_SPP_SRV_OPEN_EVT");
        break;  
    case ESP_SPP_SRV_STOP_EVT:
        Serial.println("ESP_SPP_SRV_STOP_EVT");
        break; 
    default:
        Serial.println("Exception event");
        break;
    }
}

BluetoothController::BluetoothController(){
        _bs.begin(myName, true);
        _bs.register_callback(btCallback);
        
    }

void BluetoothController::Connect(){
    if(_currentDevice == nullptr) return;
    Serial.println("Connect1");
    if(!_bs.connected()){
        Serial.println("Connect2");   
        if (DeviceController::GetSize() == 0){
            return ;
        }
        Serial.println("Connect3");  
        bool isconnected;
        uint8_t *address;
        address = _currentDevice->GetMacAdress(); // = {0xAA, 0xBB, 0xCC, 0x11, 0x22, 0x33}
        for (int i = 0; i < 6; i++){
            Serial.println(address[i]);
        }
        isconnected = _bs.connect(address);
        delay(10000);

        if(isconnected){
            Serial.println("Connected Successfully!");
            for (int i = 0; i < 6; i++){
                Serial.println(address[i]);
            }
        }
        else {
            int count = 0;
            while(!_bs.connected(3000) && count != 2){
                Serial.println("Failed to connect. Make sure remote device is available and in range, then restart app.");
                isconnected = _bs.connect(address);
                delay(10000);
                if(isconnected){
                    Serial.println("Connected Successfully!");
                    for (int i = 0; i < 6; i++){
                        Serial.println(address[i]);
                    }
                }
                count++;
            }
        }
    }
    delay(2000);
}


BluetoothController* BluetoothController::GetInstance(){
    if(_bluetoothController == nullptr){
            _bluetoothController = new BluetoothController();
        }
        return _bluetoothController;
}



bool BluetoothController::IsConnectFl(){
    return _bs.connected();
    // Serial.println("IsConnectFl");
    // _bs.println("FIND");
    // delay(2000);
    // uint8_t* str = new uint8_t[4];
    // _bs.readBytes(str, 4);
    // if((str[0] + str[1]) == 154){
    //     return true;
    // }
    // return false;
}

void BluetoothController::GetMsgDir(uint16_t index){
    Serial.println("GetMsgDir");
    if(IsConnectFl()){
        String request1 = "DIR SET " + String(index + 2);
        _bs.println(request1); // "ERROR" "NO DATA==9"
        delay(4000);
        size_t size = _bs.readBytes(_buffer, _size_buf);
        delay(1000);
    }
}

bool BluetoothController::GetMsgFile(uint16_t index, bool& flag){
    Serial.println("GetMSGFile");
    if(flag){
        Serial.println("flag");
        flag = false;
        String request2 = "GET FILE  " + String(index + 1);
        _bs.println(request2);
        delay(100);
        int i = 0;
        if(!(_buffer[0] + _buffer[7] == 143)){
            while (i < _size_buf){
                _buffer[i] = _bs.read();
                i++;
            }
            return true;
        }
        //delay(2000);
        else{
            return false;
        }
    }
    else{
        Serial.println("No flag");
        int i = 0;
        //delay(2000);
        while (i < _size_buf){
            _buffer[i] = _bs.read();
            i++;
        }
        flag = false;
        return true;
    }
}

void BluetoothController::GetSizeDir(){
    Serial.println("GetSizeDir");
    if(_bluetoothController->IsConnectFl()){
        _bs.println("DIR ?");
        delay(2000);
        std::string str = (_bs.readString()).c_str();
        std::string otv;
        std::string det = "\r\n";
        uint16_t res;
        for(size_t i = 0; i < 2; i++){
            otv = str.substr(0, str.find(det));
            if (i == 1){
                otv = str.substr(0, str.find(det));
            }
            str.erase(0, str.find(det) + 2);
        }
        otv.erase(0, otv.find(" "));
        res = atoi(otv.substr(otv.find("/") + 1, otv.size()).c_str());
        _currentDevice->SetDirAll(res);
        
    }
}
