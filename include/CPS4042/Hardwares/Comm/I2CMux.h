#ifndef I2CMUX_H
#define I2CMUX_H

#include <CPS4042/Hardwares/Board.h>
#include <CPS4042/Protocols/Protocol.h>
#include <CPS4042/Units/BaudRate.h>
#include <CPS4042/Wires/Pin.h>
#include <boost/pfr.hpp>
#include <CPS4042/Utils/Queue.h>
#include <CPS4042/Utils/LogColors.h>

namespace Boards
{

using I2CMuxVoltage = VoltageLevel3_3v;

template <BaudRate BR, BitRate BTR, typename WorkingVoltageTp>
    requires std::is_base_of_v<AbstractVoltageLevel, WorkingVoltageTp>
struct I2CMuxGpio
{
public:
    Pins::Vdd<WorkingVoltageTp>     vdd1 {BR, BTR, "I2CMux::vdd1"};    // Pin 0
    Pins::Gnd<WorkingVoltageTp>     gnd1 {BR, BTR, "I2CMux::gnd1"};    // Pin 1

    Pins::Vdd<WorkingVoltageTp>     vdd2 {BR, BTR, "I2CMux::vdd2"};    // Pin 2
    Pins::Gnd<WorkingVoltageTp>     gnd2 {BR, BTR, "I2CMux::gnd2"};    // Pin 3

    Pins::Vdd<WorkingVoltageTp>     vdd3 {BR, BTR, "I2CMux::vdd3"};    // Pin 4
    Pins::Gnd<WorkingVoltageTp>     gnd3 {BR, BTR, "I2CMux::gnd3"};    // Pin 5

    Pins::Rx<WorkingVoltageTp>      rx {BR, BTR, "I2CMux::rx"};        // Pin 6
    Pins::Tx<WorkingVoltageTp>      tx {BR, BTR, "I2CMux::tx"};        // Pin 7

    Pins::Sda<WorkingVoltageTp>     sda {BR, BTR, "I2CMux::sda"};      // Pin 8
    Pins::Scl<WorkingVoltageTp>     scl {BR, BTR, "I2CMux::scl"};      // Pin 9

    Pins::Sda<WorkingVoltageTp>     sda2 {BR, BTR, "I2CMux::sda2"};      // Pin 8
    Pins::Scl<WorkingVoltageTp>     scl2 {BR, BTR, "I2CMux::scl2"};      // Pin 9

    Pins::Digital<WorkingVoltageTp> d0 {BR, BTR, "I2CMux::d0"};    // Pin 10
    Pins::Digital<WorkingVoltageTp> d1 {BR, BTR, "I2CMux::d1"};    // Pin 11
    Pins::Digital<WorkingVoltageTp> d2 {BR, BTR, "I2CMux::d2"};    // Pin 12
    Pins::Digital<WorkingVoltageTp> d3 {BR, BTR, "I2CMux::d3"};    // Pin 13
    Pins::Digital<WorkingVoltageTp> d4 {BR, BTR, "I2CMux::d4"};    // Pin 14
    Pins::Digital<WorkingVoltageTp> d5 {BR, BTR, "I2CMux::d5"};    // Pin 15
    Pins::Analog<WorkingVoltageTp>  a0 {BR, BTR, "I2CMux::a1"};    // Pin 16
};

class I2CMux
    : public Board<BaudRates::B115200, BitRates::same(BaudRates::B115200),
                   Frequency::F320khz, I2CMuxVoltage, I2CMuxGpio>
{
public:
    explicit I2CMux() :
          Parent {"I2CMux::Processor"}
    {
        m_processor->communicationClockChanged.connect(
            [this](Bit edge) {
                m_gpio.scl2.nextEdge(edge);
                m_gpio.scl.nextEdge(edge);
            });



        m_processor->installProtocol(&i2c);
        m_processor->installProtocol(&usart);

        std::cout << "one instance of I2CMux" << " created." << std::endl;
    }

    class I2C : public Protocols::AbstractI2C<I2CMux, Gpio>
    {
    public:
        explicit I2C(I2CMux* b) :
              Protocols::AbstractI2C<I2CMux, Gpio> {b}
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
            SendingAddressBits,
            WaitingForAck,
            ReceivingDataBits
        };

        int                 m_currSensor{1};
    private:


        State               m_state {State::Idle};
        ByteVector<Byte>    m_targetAddress {0};
        bool                m_prevScl {false};
        int                 m_targetAddressByteIndex{0};


    } mutable i2c {this};

    class USART : public Protocols::AbstractUsart<I2CMux, Gpio>
    {
    public:
        explicit USART(I2CMux* b) :
              Protocols::AbstractUsart<I2CMux, Gpio> {b}
        {}

        void
        write(Byte byte) override;

        Byte
        read() override;

        void
        run(Gpio& gpio) override;

        enum class State {
            Idle,
            ReceivingDataBits,
            ReceivingFinishBit,
            SendingStartSignal,
            SendingDataBits,
            SendingFinishSignal
        };

        State getState();
        void setState(State new_state);

    private:
        State m_state {State::Idle};
        Queue<Byte> m_readBuffer;


    } mutable usart {this};

protected:
    inline void
    startModule() override
    {}
};
}    // namespace Boards

#endif  // I2CMUX_H
