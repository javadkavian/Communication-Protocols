#ifndef I2CMUXSENSOR2_H
#define I2CMUXSENSOR2_H


#include <CPS4042/Hardwares/Sensors/VL530X2.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/LogColors.h>
#include <random>
#include <algorithm>
#include <iostream>

class I2CMuxSensor2 : public AbstractSketch<Sensors::Vl530x2>
{
public:
    explicit I2CMuxSensor2(Sensors::Vl530x2* node)
        : AbstractSketch<Sensors::Vl530x2>{node}
    {}

private:
    bool m_packetPrepared = false;

public:

    std::int32_t setup(Sensors::Vl530x2::Gpio& gpio) override
    {
        std::cout << CLR_MAGENTA << "[VL530X2] setup completed\n";
        node()->i2c.init(Byte(0x29));
        return 0;
    }

    std::int32_t loop(Sensors::Vl530x2::Gpio& gpio) override
    {
        static std::mt19937 rng{std::random_device{}()};
        static std::uniform_int_distribution<Byte> dist(50, 100);

        // std::cout << CLR_MAGENTA
        //           << "[VL530X2] I2C State: "
        //           << node()->i2c.getState()
        //           << std::endl;

        if(node()->i2c.getState() == "SendingDataBits")
        {
            Byte value = dist(rng);

            std::cout << CLR_MAGENTA
                      << "[VL530X2] Generated value: "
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

#endif  // I2CMUXSENSOR2_H
