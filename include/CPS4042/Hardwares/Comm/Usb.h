#ifndef USB_H
#define USB_H

#include <CPS4042/Hardwares/Board.h>
#include <CPS4042/Units/BaudRate.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/LogColors.h>
#include <CPS4042/Wires/Pin.h>

#include <boost/pfr.hpp>
#include <iostream>

namespace Sensors {
using UsbVoltage = VoltageLevel3_3v;

template <std::uint64_t bar, std::uint64_t btr, typename WorkingVoltageTp>
    requires std::is_base_of_v<AbstractVoltageLevel, WorkingVoltageTp>
struct UsbGpio {
public:
    Pins::Vdd<WorkingVoltageTp> vdd{bar, btr, "Usb::vdd"};  // Pin 0
    Pins::Gnd<WorkingVoltageTp> gnd{bar, btr, "Usb::gnd"};  // Pin 1
    Pins::Sda<WorkingVoltageTp> sda{bar, btr, "Usb::sda"};  // Pin 2
    Pins::Scl<WorkingVoltageTp> scl{bar, btr, "Usb::scl"};  // Pin 3

    Pins::Rx<WorkingVoltageTp> rx{bar, btr, "Usb::rx"};
    Pins::Tx<WorkingVoltageTp> tx{bar, btr, "Usb::tx"};
};

class Usb : public Board<BaudRates::NotSpecified, BitRates::same(BaudRates::NotSpecified),
                         Frequency::F320khz, UsbVoltage, UsbGpio> {
public:
    inline static constexpr Byte address = 0x29;

    explicit Usb() : Parent{"Usb::processor"} {
        m_processor->installProtocol(&usart);

        std::cout << "one instance of Usb created." << std::endl;
    }

    class USART : public Protocols::AbstractUsart<Usb, Gpio>
    {
    public:
        explicit USART(Usb* b) :
              Protocols::AbstractUsart<Usb, Gpio> {b}
        {
            m_usb = b;
        }

        void
        write(Byte byte) override
        {}

        Byte
        read() override
        {
            return 0;
        }

        void
        run(Gpio& gpio) override;

        enum class State {
            ReceivingAddressBits,
            SendingDataBits,
        };

        State getState();
        void setState(State new_state);

    private:
        State m_state {State::ReceivingAddressBits};
        Usb* m_usb;



    } mutable usart {this};

protected:
    inline void startModule() override {
        m_gpio.scl.onNextEdge([this](UsbVoltage level) {
            auto bit = Voltage::toBit(level);

            if (bit == Bit::One)  // positive edge
            {
                m_processor->nextCycle(m_gpio);
            }
        });
    }
};

}  // namespace Sensors

#endif  // USB_H
