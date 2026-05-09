#ifndef I2CMUXSENSOR1_H
#define I2CMUXSENSOR1_H

#include <CPS4042/Hardwares/Sensors/VL530X.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/LogColors.h>
#include <random>
#include <iostream>

class I2CMuxSensor1 : public AbstractSketch<Sensors::Vl530x>
{
public:
    explicit I2CMuxSensor1(Sensors::Vl530x* node)
        : AbstractSketch<Sensors::Vl530x>{node}
    {}

private:
    bool m_packetPrepared = false;

public:

    std::int32_t setup(Sensors::Vl530x::Gpio& gpio) override
    {
        std::cout << CLR_MAGENTA << "[VL530X1] setup completed\n";
        node()->i2c.init(Byte(0x29));
        return 0;
    }

    std::int32_t loop(Sensors::Vl530x::Gpio& gpio) override
    {
        static std::mt19937 rng{std::random_device{}()};
        static std::uniform_int_distribution<Byte> dist(0,20);

        // std::cout << CLR_MAGENTA
        //           << "[VL530X1] I2C State: "
        //           << node()->i2c.getState()
        //           << std::endl;

        if(node()->i2c.getState() == "SendingDataBits")
        {
            Byte value = dist(rng);

            std::cout << CLR_MAGENTA
                      << "[VL530X1] Generated value: "
                      << std::dec
                      << (int) value
                      << std::endl;

            node()->i2c.write(value);
        }

        node()->i2c.run(gpio);

        delay(100);
        return 0;
    }
};

#endif  // I2CMUXSENSOR1_H
