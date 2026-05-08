#include<CPS4042/Hardwares/Comm/Usb.h>

void Sensors::Usb::USART::run(Gpio& gpio)
{
    switch (m_state) {
    case State ::Idle:
        if(gpio.tx.hasBitToRead()){
            Bit readBit = gpio.tx.readBit();
            if(readBit == Bit::Zero){
                std :: cout << CLR_BLUE
                           << "[USB] : Received start signal\n";
                m_isFlagDetected = true;
                m_state = State::ReceivingDataBits;
            }
        }
        break;
    case State::ReceivingDataBits:
        if(gpio.tx.hasByteToRead()){
            Byte recievedByte = gpio.tx.read();
            std :: cout << CLR_BLUE
                        << "[USB] : Read data : 0x"
                        << std::hex
                        << (int)(recievedByte & 0xFF)
                        << std ::endl;

            m_readBuffer.push(recievedByte);
            m_state = State::ReceivingFinishBit;
        }
        break;

    case State::ReceivingFinishBit:
        if(gpio.tx.hasBitToRead()){
            Bit readBit = gpio.tx.readBit();
            if(readBit == Bit::One){
                m_state = State ::Idle;
            }
        }

    case State::SendingStartSignal:
        gpio.rx.write(Bit::Zero);
        m_state = State ::SendingDataBits;
        std :: cout << CLR_BLUE << "[USB] : sent start signal" << std::endl;
        break;
    case State::SendingDataBits:
        gpio.rx.write(m_buffer.front());
        m_buffer.pop();
        m_state = State::SendingFinishSignal;
        std :: cout << CLR_BLUE << "[USB] : sent a byte" << std::endl;
        break;
    case State::SendingFinishSignal:
        gpio.rx.write(Bit::One);
        if(!m_buffer.empty()){
            m_state = State::SendingStartSignal;
        }
        else{
            m_state = State::Idle;
        }
        std :: cout << CLR_BLUE << "[USB] : sent finish signal" << std::endl;
        break;
    default:
        break;
    }
}

void Sensors::Usb::USART::write(Byte byte)
{
    this->m_buffer.push(byte);
    this->m_state = State ::SendingStartSignal;
}




Byte Sensors::Usb::USART::read()
{
    if(m_readBuffer.empty()){
        return Byte(0);
    }
    Byte readByte = m_readBuffer.front();
    m_readBuffer.pop();
    return readByte;
}

Sensors::Usb::USART::State Sensors::Usb::USART::getState()
{
    return m_state;
}

 void Sensors::Usb::USART::setState(Sensors::Usb::USART::State new_state)
{
    m_state = new_state;
}
