#ifndef SENSOR_H
#define SENSOR_H

#include <CPS4042/Hardwares/Sensors/VL530X.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <boost/random/mersenne_twister.hpp>
#include <boost/random/uniform_int_distribution.hpp>
#include <CPS4042/Utils/LogColors.h>
#include <random>


class Sensor : public AbstractSketch<Sensors::Vl530x>
{
public:
    explicit Sensor(Sensors::Vl530x* node) :
        AbstractSketch<Sensors::Vl530x> {node}
    {}

    std::int32_t
    setup(Sensors::Vl530x::Gpio& gpio) override
    {
        std::cout << "vl530x setup completed." << std::endl;
        return 0;
    }

    std::int32_t
    loop(Sensors::Vl530x::Gpio& gpio) override
    {
        static boost::random::mt19937 rng{std::random_device{}()};
        static boost::random::uniform_int_distribution<std::uint16_t> dist(0, 4000);

        std::uint16_t value = dist(rng);

        std::cout << "Sensor value: " << value << std::endl;
        std::cout << CLR_MAGENTA << "Sensor State : " << node()->i2c.getState() << std::endl;

        ByteVector<std::uint16_t> vec(value);

        Byte b0 = vec[0];
        Byte b1 = vec[1];

        UByte ub0 = static_cast<UByte>(b0);
        UByte ub1 = static_cast<UByte>(b1);

        Byte checksum =
            static_cast<Byte>(std::max(ub0, ub1) - std::min(ub0, ub1));

        node()->i2c.write(b0);
        node()->i2c.write(b1);
        node()->i2c.write(checksum);

        delay(100);

        return 0;
    }
};

#endif // SENSOR_H
