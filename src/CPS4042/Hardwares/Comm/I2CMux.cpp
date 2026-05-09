#include<CPS4042/Hardwares/Comm/I2CMux.h>



std::string Boards::I2CMux::I2C::getState()
{
    switch (m_state) {
        case State :: Idle:
            return "Idle";
            break;
        case State :: SendingAddressBits:
            return "SendingAddressBits";
            break;
        case State :: WaitingForAck:
            return "WaitingForAck";
            break;
        case State :: ReceivingDataBits:
            return "ReceivingDataBits";
            break;
        default:
            break;
    }
}


void Boards::I2CMux::I2C::init(Byte address)
{
    m_targetAddress = ByteVector<Byte>(address);
    m_targetAddressByteIndex = m_targetAddress.size() - 1;
    m_state         = State::SendingAddressBits;
    m_started       = true;
}


void Boards :: I2CMux::I2C::write(Byte byte)
{
    this->m_buffer.push(byte);
}

Byte Boards :: I2CMux::I2C::read()
{
    if (this->m_buffer.empty())
        return Byte(0);

    auto b = this->m_buffer.front();
    this->m_buffer.pop();
    return b;
}

void Boards :: I2CMux::I2C::run(Gpio& gpio)
{

    if(!m_started)
        return;

    switch(m_state)
    {
        case State::SendingAddressBits:
        {
            if(m_targetAddressByteIndex < 0)
            {
                m_state = State::WaitingForAck;
                std :: cout << CLR_GREEN << "[I2CMux] : Sent address bytes successfully. Awaiting acknowledge from sensor...\n";
            }
            else{
                if (m_currSensor == 1) {
                    gpio.sda.write(m_targetAddress[m_targetAddressByteIndex]);
                }
                else {
                    gpio.sda2.write(m_targetAddress[m_targetAddressByteIndex]);
                }
                std :: cout <<CLR_RED << "[I2CMux] : Current sending byte : " << std::hex << (int) m_targetAddress[m_targetAddressByteIndex] << std::endl;
                m_targetAddressByteIndex--;
            }
            break;
        }
        case State::WaitingForAck:
        {
            bool hasBitToRead = (m_currSensor == 1) ? gpio.sda.hasBitToRead() : gpio.sda2.hasBitToRead();
            if (hasBitToRead) {
                Bit bit = (m_currSensor == 1) ? gpio.sda.readBit() : gpio.sda2.readBit();

                bool ack = bit == Bit::One;
                if(ack)
                {
                    m_state = State::ReceivingDataBits;
                    std::cout << CLR_YELLOW << "[I2CMux] : Received acknowledge.\n";
                }
                else
                {
                    std::cout << CLR_YELLOW << "[I2CMux] : Did not received acknowledge.\n";
                }
            }
            break;
        }
        case State::ReceivingDataBits:
        {
            bool hasByteToRead = (m_currSensor == 1) ? gpio.sda.hasByteToRead() : gpio.sda2.hasByteToRead();
            if(hasByteToRead){
                Byte recievedData = (m_currSensor == 1) ? gpio.sda.read() : gpio.sda2.read();
                m_buffer.push(recievedData);
            }
            break;
        }
        case State::Idle:
            break;
    }


}


void Boards::I2CMux::USART::run(Gpio& gpio)
{
    switch (m_state) {
        case State ::Idle:
            if(gpio.tx.hasBitToRead()){
                Bit readBit = gpio.tx.readBit();
                if(readBit == Bit::Zero){
                    std :: cout << CLR_BLUE
                               << "[I2CMux:USART] : Received start signal\n";
                    m_isFlagDetected = true;
                    m_state = State::ReceivingDataBits;
                }
            }
            break;
        case State::ReceivingDataBits:
            if(gpio.tx.hasByteToRead()){
                Byte recievedByte = gpio.tx.read();
                std :: cout << CLR_BLUE
                           << "[I2CMux:USART] : Read data : 0x"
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
            break;
        case State::SendingStartSignal:
            gpio.rx.write(Bit::Zero);
            m_state = State ::SendingDataBits;
            std :: cout << CLR_BLUE << "[I2CMux:USART] : sent start signal" << std::endl;
            break;
        case State::SendingDataBits:
            gpio.rx.write(m_buffer.front());
            m_buffer.pop();
            m_state = State::SendingFinishSignal;
            std :: cout << CLR_BLUE << "[I2CMux:USART] : sent a byte" << std::endl;
            break;
        case State::SendingFinishSignal:
            gpio.rx.write(Bit::One);
            if(!m_buffer.empty()){
                m_state = State::SendingStartSignal;
            }
            else{
                m_state = State::Idle;
            }
            std :: cout << CLR_BLUE << "[I2CMux:USART] : sent finish signal" << std::endl;
            break;
        default:
            break;
    }
}

void Boards::I2CMux::USART::write(Byte byte)
{
    this->m_buffer.push(byte);
    this->m_state = State ::SendingStartSignal;
}




Byte Boards::I2CMux::USART::read()
{
    if(m_readBuffer.empty()){
        return Byte(0);
    }
    Byte readByte = m_readBuffer.front();
    m_readBuffer.pop();
    return readByte;
}

Boards::I2CMux::USART::State Boards::I2CMux::USART::getState()
{
    return m_state;
}

void Boards::I2CMux::USART::setState(Boards::I2CMux::USART::State new_state)
{
    m_state = new_state;
}

