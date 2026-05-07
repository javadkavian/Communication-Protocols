#include<CPS4042/Hardwares/Comm/Usb.h>

void Sensors :: Usb::USART::run(Gpio& gpio)
{
    if(gpio.tx.hasByteToRead()) {
        Byte readByte = gpio.tx.read();
        std :: cout << "Read Byte:" << std :: hex << (int) readByte << std :: endl;
    }
}
