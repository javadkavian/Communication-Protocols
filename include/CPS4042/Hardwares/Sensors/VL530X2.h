#ifndef VL530X2_H
#define VL530X2_H

#include <CPS4042/Hardwares/Board.h>
#include <CPS4042/Units/BaudRate.h>
#include <CPS4042/Wires/Pin.h>
#include <boost/pfr.hpp>
#include <CPS4042/Utils/ByteStream.h>
#include <iostream>
#include<CPS4042/Utils/LogColors.h>

namespace Sensors
{
using Vl530x2Voltage = VoltageLevel3_3v;

template <std::uint64_t bar, std::uint64_t btr, typename WorkingVoltageTp>
    requires std::is_base_of_v<AbstractVoltageLevel, WorkingVoltageTp>
struct Vl530x2Gpio
{
public:
    Pins::Vdd<WorkingVoltageTp> vdd {bar, btr, "Vl530x2::vdd"};    // Pin 0
    Pins::Gnd<WorkingVoltageTp> gnd {bar, btr, "Vl530x2::gnd"};    // Pin 1
    Pins::Sda<WorkingVoltageTp> sda {bar, btr, "Vl530x2::sda"};    // Pin 2
    Pins::Scl<WorkingVoltageTp> scl {bar, btr, "Vl530x2::scl"};    // Pin 3
};

class Vl530x2 : public Board<BaudRates::NotSpecified,
                            BitRates::same(BaudRates::NotSpecified),
                            Frequency::Drived, Vl530x2Voltage, Vl530x2Gpio>
{
public:
    inline static constexpr Byte address = 0x29;

    explicit Vl530x2() :
          Parent {"Vl530x2::processor"}
    {
        m_processor->installProtocol(&i2c);

        std::cout << "one instance of Vl530x2" << " created." << std::endl;
    }

    class I2C : public Protocols::AbstractI2C<Vl530x2, Gpio>
    {

    public:
        explicit I2C(Vl530x2* b) :
              Protocols::AbstractI2C<Vl530x2, Gpio> {b}
        {}

        std :: string getState();

        void
        init(Byte address) override;

        void
        write(Byte byte) override;

        Byte
        read() override;

        void
        run(Gpio& gpio) override;

        enum class State {
            Idle,
            ReceivingAddressBits,
            SendAck,
            SendingDataBits
        };
    private:


        State m_state {State::Idle};
        ByteVector<Byte>  m_ownAddress {0};
        Queue<Byte> m_recievedAddressQueue;
        int m_addressByteIndex;



    } mutable i2c {this};

protected:
    inline void
    startModule() override
    {
        m_gpio.scl.onNextEdge([this](Vl530x2Voltage level) {
            auto bit = Voltage::toBit(level);

            if(bit == Bit::One)    // positive edge
            {
                m_processor->nextCycle(m_gpio);
            }
        });
    }
};

}    // namespace Sensors

#endif  // VL530X2_H
