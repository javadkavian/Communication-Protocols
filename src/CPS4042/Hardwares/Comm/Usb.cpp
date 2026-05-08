#include<CPS4042/Hardwares/Comm/Usb.h>

void Sensors::Usb::USART::run(Gpio& gpio)
{
    // switch (m_state) {
    // case State::ReceivingAddressBits:
    //     if (hasByteToRead()) {
    //         Byte address = read();
    //         std::cout << "[USB] Read Byte:" << std::hex << (int) address << std::endl;

    //         m_state = State::SendingDataBits;
    //     }
    //     break;
    // case State::SendingDataBits:
    //     // m_state = State::ReceivingBitsSent;
    //     break;
    // default:
    //     break;
    // }
}

void Sensors::Usb::USART::write(Byte byte)
{
    m_usb->gpio().rx.write(Bit::Zero);
    m_usb->gpio().rx.write(Bit::Zero);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);

    m_usb->gpio().rx.write(Bit::One);
    m_usb->gpio().rx.write(Bit::One);
}

bool Sensors::Usb::USART::hasByteToRead()
{
    return m_usb->gpio().tx.hasByteToRead();
}


Byte Sensors::Usb::USART::read()
{
    return m_usb->gpio().tx.read();
}

Sensors::Usb::USART::State Sensors::Usb::USART::getState()
{
    return m_state;
}

 void Sensors::Usb::USART::setState(Sensors::Usb::USART::State new_state)
{
    m_state = new_state;
}
