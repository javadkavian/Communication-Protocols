#ifndef I2CMULTIPLEXER_H
#define I2CMULTIPLEXER_H


#include <CPS4042/Hardwares/Comm/I2CMux.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/LogColors.h>
#include <algorithm>
#include <iostream>

class I2CMultiplexer : public AbstractSketch<Boards::I2CMux>
{
public:
    explicit I2CMultiplexer(Boards::I2CMux* node)
        : AbstractSketch<Boards::I2CMux>{node}
    {}

private:
    Byte m_packet[3];
    int  m_index = 0;

public:

    std::int32_t setup(Boards::I2CMux::Gpio& gpio) override
    {
        std::cout << CLR_GREEN << "[I2CMux] setup completed\n";
        node()->i2c.init(0x29);
        return 0;
    }

    std::int32_t loop(Boards::I2CMux::Gpio& gpio) override
    {
        node()->i2c.run(gpio);

        // std::cout << CLR_GREEN
        //           << "[I2CMux] I2C State: "
        //           << node()->i2c.getState()
        //           << std::endl;

        if(node()->i2c.getState() == "ReceivingDataBits" && node()->i2c.isDataAvailable())
        {
            Byte byte = node()->i2c.read();

            std::cout << CLR_CYAN
                      << "[I2CMux] : value received: "
                      << std::dec
                      << (int) (byte)
                      << std::endl;
        }

        delay(100);
        return 0;
    }
};

#endif  // I2CMULTIPLEXER_H
