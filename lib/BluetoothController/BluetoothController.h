#include "DeviceController.h"
#include "BluetoothSerial.h"

class BluetoothController : public DeviceController{
protected:
    inline static BluetoothController* _bluetoothController = nullptr;
    String myName = "ESP32-BT-Master";
    BluetoothSerial _bs;
    DeviceController* _devicecontrl = nullptr;
    BluetoothController();
    const int _size_buf = 50 * 1024;
    inline static uint8_t _buffer[50 * 1024];// = new uint8_t [130];//243904 244072
public:
    bool IsConnect = false;
    void Connect();
    BluetoothController(BluetoothController &other) = delete;
    void operator=(const BluetoothController &) = delete;
    static BluetoothController* GetInstance();
    void GetMsgDir(uint16_t index);
    bool GetMsgFile(uint16_t index, bool& flag);
    void GetSizeDir();
    bool IsConnectFl();
    
    //void SendMessage();
};
