#ifndef MICROCONTROLLER_H
#define MICROCONTROLLER_H

#include <CPS4042/Hardwares/Boards/Esp8266.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/LogColors.h>
#include <algorithm>
#include <iostream>

class MicroController : public AbstractSketch<Boards::Esp8266>
{
public:
    explicit MicroController(Boards::Esp8266* node)
        : AbstractSketch<Boards::Esp8266>{node}
    {}

private:
    Byte m_packet[3];
    int  m_index = 0;

public:

    std::int32_t setup(Boards::Esp8266::Gpio& gpio) override
    {
        std::cout << CLR_GREEN << "[ESP8266] setup completed\n";
        node()->i2c.init(0x29);
        return 0;
    }

    std::int32_t loop(Boards::Esp8266::Gpio& gpio) override
    {
        node()->i2c.run(gpio);

        std::cout << CLR_GREEN
                  << "[ESP8266] I2C State: "
                  << node()->i2c.getState()
                  << std::endl;

        if(node()->i2c.getState() == "ReceivingDataBits" && node()->i2c.isDataAvailable())
        {
            Byte b = node()->i2c.read();

            m_packet[m_index++] = b;

            if(m_index == 3)
            {
                Byte b0 = m_packet[0];
                Byte b1 = m_packet[1];
                Byte checksum = m_packet[2];

                ByteStream<std::uint16_t> stream;
                stream << static_cast<UByte>(b0);
                stream << static_cast<UByte>(b1);

                if(stream.isReady())
                {
                    std::uint16_t value = stream.take();

                    UByte ub0 = static_cast<UByte>(b0);
                    UByte ub1 = static_cast<UByte>(b1);

                    Byte expected =
                        static_cast<Byte>(std::max(ub0, ub1) - std::min(ub0, ub1));

                    if(expected == checksum)
                    {
                        std::cout << CLR_CYAN
                                  << "[ESP8266] Valid value received: "
                                  << std :: hex << (int) value << std::endl;
                    }
                    else
                    {
                        std::cout << CLR_RED
                                  << "[ESP8266] Checksum mismatch"
                                  << std::endl;
                    }
                }

                m_index = 0;
            }
        }

        delay(100);
        return 0;
    }
};

#endif
