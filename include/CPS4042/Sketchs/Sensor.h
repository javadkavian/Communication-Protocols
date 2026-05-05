#ifndef SENSOR_H
#define SENSOR_H

#include <CPS4042/Hardwares/Sensors/VL530X.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/LogColors.h>
#include <random>
#include <algorithm>
#include <iostream>

class Sensor : public AbstractSketch<Sensors::Vl530x>
{
public:
    explicit Sensor(Sensors::Vl530x* node)
        : AbstractSketch<Sensors::Vl530x>{node}
    {}

private:
    bool m_packetPrepared = false;

public:

    std::int32_t setup(Sensors::Vl530x::Gpio& gpio) override
    {
        std::cout << CLR_MAGENTA << "[VL530X] setup completed\n";
        node()->i2c.init(Byte(0x29));
        return 0;
    }

    std::int32_t loop(Sensors::Vl530x::Gpio& gpio) override
    {
        static std::mt19937 rng{std::random_device{}()};
        static std::uniform_int_distribution<std::uint16_t> dist(0,4000);

        std::cout << CLR_MAGENTA
                  << "[VL530X] I2C State: "
                  << node()->i2c.getState()
                  << std::endl;

        if(node()->i2c.getState() == "SendingDataBits" && !m_packetPrepared)
        {
            std::uint16_t value = dist(rng);

            Byte high = static_cast<Byte>((value >> 8) & 0xFF);
            Byte low  = static_cast<Byte>(value & 0xFF);

            UByte uhigh = static_cast<UByte>(high);
            UByte ulow  = static_cast<UByte>(low);

            Byte checksum =
                static_cast<Byte>(std::max(uhigh, ulow) - std::min(uhigh, ulow));

            std::cout << CLR_MAGENTA
                      << "[VL530X] Generated value: "
                      << value
                      << std::endl;

            node()->i2c.write(high);
            node()->i2c.write(low);
            node()->i2c.write(checksum);

            m_packetPrepared = true;
        }

        if(node()->i2c.getState() == "Idle")
        {
            m_packetPrepared = false;
        }

        node()->i2c.run(gpio);

        delay(100);
        return 0;
    }
};

#endif
