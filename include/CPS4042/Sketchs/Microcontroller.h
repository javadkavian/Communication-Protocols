#ifndef MICROCONTROLLER_H
#define MICROCONTROLLER_H

#include <CPS4042/Hardwares/Boards/Esp8266.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/Wave.h>
#include <CPS4042/Utils/LogColors.h>
#include <bitset>

class MicroController : public AbstractSketch<Boards::Esp8266>
{
public:
    explicit MicroController(Boards::Esp8266* node) :
        AbstractSketch<Boards::Esp8266> {node}
    {}

    std::int32_t
    setup(Boards::Esp8266::Gpio& gpio) override
    {
        std::cout << "esp8266 setup completed." << std::endl;

        node()->i2c.init(0x29);

        return 0;
    }

    std::int32_t
    loop(Boards::Esp8266::Gpio& gpio) override
    {
        Byte b0 = node()->i2c.read();
        Byte b1 = node()->i2c.read();
        Byte checksum = node()->i2c.read();

        std::cout << CLR_GREEN << "Microcontroller State : " << node()->i2c.getState() << std::endl;

        ByteStream<std::uint16_t> stream;
        stream << b0 << b1;

        if(stream.isReady())
        {
            std::uint16_t value = stream.take();

            UByte ub0 = static_cast<UByte>(b0);
            UByte ub1 = static_cast<UByte>(b1);

            Byte expected =
                static_cast<Byte>(std::max(ub0, ub1) - std::min(ub0, ub1));

            if(expected == checksum)
            {
                std::cout << "Received valid value: "
                          << value << std::endl;
            }
            else
            {
                std::cout << "Checksum error" << std::endl;
            }
        }

        delay(100);

        return 0;
    }
};


#endif    // MICROCONTROLLER_H
