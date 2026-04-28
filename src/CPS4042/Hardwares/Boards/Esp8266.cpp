#include<CPS4042/Hardwares/Boards/Esp8266.h>



std :: string Boards::Esp8266::I2C::getState()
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

void Boards :: Esp8266::I2C::run(Gpio& gpio)
{
    bool scl = m_currentClock == Bit :: One;

    bool rising = (!m_prevScl && scl);
    m_prevScl = scl;

    if(!m_started)
        return;

    switch(m_state)
    {
    case State::SendingAddressBits:
        if(rising)
        {
            bool bit = (m_txByte >> m_bitIndex) & 0x01;
            gpio.sda.write(bit ? Bit ::One : Bit::Zero);

            if(--m_bitIndex < 0)
            {
                m_state = State::WaitingForAck;
            }
        }
        break;

    case State::WaitingForAck:
        if(rising)
        {
            bool ack = gpio.sda.readBit() == Bit::One;
            if(ack)
            {
                m_state = State::ReceivingDataBits;
                m_bitIndex = 7;
                m_txByte = 0;
            }
            else
            {
                m_state = State::Idle;
            }
        }
        break;

    case State::ReceivingDataBits:
        if(rising)
        {
            bool bit = gpio.sda.readBit() == Bit :: One;
            m_txByte = (m_txByte & ~(1 << m_bitIndex)) | (bit << m_bitIndex);

            if(--m_bitIndex < 0)
            {
                this->m_buffer.push(m_txByte);

                m_bitIndex = 7;
                m_txByte = 0;

            }
        }
        break;

    case State::Idle:
        break;
    }


}
