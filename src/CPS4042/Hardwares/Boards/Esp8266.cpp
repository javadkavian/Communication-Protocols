#include<CPS4042/Hardwares/Boards/Esp8266.h>


void Boards :: Esp8266::I2C::init(Byte address)
{
    m_targetAddress = address;
    m_state         = State::SendingAddressBits;
    m_bitIndex      = 7;
    m_txByte        = address;
    m_started       = true;
}


void Boards :: Esp8266::I2C::write(Byte byte)
{
    this->m_buffer.push(byte);
}

Byte Boards :: Esp8266::I2C::read()
{
    if (this->m_buffer.empty())
        return Byte(0);

    auto b = this->m_buffer.front();
    this->m_buffer.pop();
    return b;
}
