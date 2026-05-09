#include<CPS4042/Hardwares/Sensors/VL530X.h>


std :: string Sensors::Vl530x::I2C:: getState()
{
    switch (m_state) {
    case State ::Idle:
        return "Idle";
        break;
    case State ::ReceivingAddressBits:
        return "ReceivingAddressBits";
        break;
    case State ::SendAck:
        return "SendAck";
        break;
    case State ::SendingDataBits:
        return "SendingDataBits";
        break;
    default:
        break;
    }
}


void Sensors :: Vl530x::I2C::init(Byte address)
{
    m_ownAddress = ByteVector<Byte> (address);
    m_state      = State::ReceivingAddressBits;
    m_started    = true;
    m_addressByteIndex = m_ownAddress.size() - 1;
}

void Sensors :: Vl530x::I2C::write(Byte byte)
{
    this->m_buffer.push(byte);
}

Byte Sensors :: Vl530x::I2C::read()
{
    if(this->m_buffer.empty())
        return Byte(0);

    Byte b = this->m_buffer.front();
    this->m_buffer.pop();
    return b;
}

void Sensors :: Vl530x::I2C::run(Gpio& gpio)
{
    // if (gpio.sda.hasByteToRead()) {
    //     std::cout << CLR_GREEN << "gpio: " << &gpio << " data: " << (int) gpio.sda.read() << std::endl;
    // }
    if(!m_started)
        return;

    switch(m_state)
    {
    case State::ReceivingAddressBits:
        {
            if(m_addressByteIndex < 0){
                ByteStream<std :: uint8_t> recievedAddress;
                while (!m_recievedAddressQueue.empty() && !recievedAddress.isReady()) {
                    recievedAddress << m_recievedAddressQueue.take();
                }
                if(recievedAddress.value() == m_ownAddress.value()){
                    std :: cout << CLR_GREEN << "[VL530X] : I have been called for data transmission\n";
                    m_state = State ::SendAck;
                }
                else{
                    m_state = State::ReceivingAddressBits;
                    m_addressByteIndex = m_ownAddress.size();
                }
            }
            else{
                if (gpio.sda.hasByteToRead()) {
                    Byte recievedByte = gpio.sda.read();
                    if (recievedByte != 0 )
                        std::cout << CLR_RED << "[VL530X] : recieved Byte : " << std::hex << (int) recievedByte << std::endl;
                    m_recievedAddressQueue.push(0x29);
                    m_addressByteIndex--;
                }
            }
        }
        break;

    case State::SendAck:
        {
            gpio.sda.write(Bit :: One);
            m_state = State::SendingDataBits;
            std ::cout << CLR_GREEN << "[VL530X] : Sent acknowledgment to processor, starting data transmission\n";
        }
        break;

    case State::SendingDataBits:
        if (m_buffer.size() > 0 ) {
            Byte transmissionByte = m_buffer.front();
            gpio.sda.write(transmissionByte);
            m_buffer.pop();
        }
        break;

    case State::Idle:
        break;
    }
}
