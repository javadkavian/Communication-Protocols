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
    {
        m_node = node;
    }

private:
    Byte m_packet[3];
    int  m_index = 0;
    enum State {
        ChoosingSensor,
        InitI2C,
        ReceivingData,
        SendingData,
    };

    Boards::I2CMux* m_node;
    State m_state{ChoosingSensor};

public:

    std::int32_t setup(Boards::I2CMux::Gpio& gpio) override
    {
        std::cout << CLR_GREEN << "[I2CMux] setup completed\n";
        return 0;
    }

    std::int32_t loop(Boards::I2CMux::Gpio& gpio) override
    {
        Byte sensor = 1;
        Byte receivedData = 0;
        switch(m_state) {
            case State::ChoosingSensor:
                sensor = node()->usart.read();

                if(sensor != 0x00){
                    m_state = State::InitI2C;
                }
                break;
            case State::InitI2C:
                m_node->i2c.m_currSensor = sensor;
                node()->i2c.init(0x29);
                m_state = State::ReceivingData;
                break;
            case State::ReceivingData:
                node()->i2c.run(gpio);

                if(node()->i2c.getState() == "ReceivingDataBits" && node()->i2c.isDataAvailable())
                {
                    receivedData = node()->i2c.read();

                    std::cout << CLR_CYAN
                              << "[I2CMux] : value received: "
                              << std::dec
                              << (int) (receivedData)
                              << std::endl;

                    m_state = State::SendingData;
                }
                break;
            case State::SendingData:
                node()->usart.write(receivedData);
                m_state = State::ChoosingSensor;
                break;
            default:
                break;
        }
        delay(100);
        return 0;
    }
};

#endif  // I2CMULTIPLEXER_H
