#include<CPS4042/Hardwares/Comm/Usb.h>

void Sensors :: Usb::USART::run(Gpio& gpio)
{
    switch (m_state) {
    case State::ReceivingBitsSent:
        if (gpio.tx.hasByteToRead()) {
            Byte address = gpio.tx.read();
            std::cout << "[USB] Read Byte:" << std::hex << (int) address << std::endl;

            m_state = State::SendingDataBits;
        }
        break;
    case State::SendingDataBits:
        gpio.rx.write(Bit::Zero);
        gpio.rx.write(Bit::Zero);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        gpio.rx.write(Bit::One);
        gpio.rx.write(Bit::One);

        m_state = State::ReceivingBitsSent;
        break;
    default:
        break;
    }
}

Sensors::Usb::USART::State Sensors::Usb::USART::getState()
{
    return m_state;
}

 void Sensors::Usb::USART::setState(Sensors::Usb::USART::State new_state)
{
    m_state = new_state;
}
