#include<Esp8266.h>


void Esp8266::I2C::init(Byte address)
{
    m_targetAddress = address;
    m_state         = State::SendingAddressBits;
    m_bitIndex      = 7;
    m_txByte        = address;
    m_started       = true;
}

void Esp8266::I2C::write(Byte byte)
{
    this->m_buffer.push(byte);
}

Byte Esp8266::I2C::read()
{
    if (!this->m_buffer.size())
        return Byte(0);

    auto b = this->m_buffer.front();
    this->m_buffer.pop();
    return b;
}
