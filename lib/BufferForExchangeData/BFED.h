#include <BluetoothController.h>

class BFED : public BluetoothController{
private:
    inline static BFED* _bfed = nullptr;
    BFED();

public:
    BFED(BFED &other) = delete;
    void operator=(const BFED &) = delete;
    void SendMessage();
    static BFED* GetInstance();
    void GetSetting();
    void AppendAll(String str);
    uint8_t* MACadd(String mac);
};