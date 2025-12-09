#include <Arduino.h>
#include <BluetoothSerial.h>

class Device{
private:
    uint8_t* _macAdress;
    bool _connectionState = false;
    bool _SD;
    // uint16_t _Dir_cur;
    uint16_t _DirAll;
    //int16_t _File;
    // size_t _Length;
    // uint16_t _SPS;
    // uint16_t _Channels;
    // String _Time;
    // uint8_t _Batt;
public:
    Device(uint8_t* macAdress);
    void SetControllerState();
    bool GetControllerState();
    uint8_t* GetMacAdress();
    void SetData(String strDir);
    uint16_t GetDirAll();
    void SetDirAll(uint16_t dirall);
};