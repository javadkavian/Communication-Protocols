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
    m_ownAddress = address;
    m_state      = State::ReceivingAddressBits;
    m_started    = true;
    m_bitIndex   = 7;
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
    bool scl = m_currentClock == Bit::One;
    bool rising = (!m_prevScl && scl);
    m_prevScl = scl;

    if(!m_started)
        return;

    switch(m_state)
    {
    case State::ReceivingAddressBits:
        if(rising)
        {
            bool bit = gpio.sda.readBit() == Bit::One;
            m_rxByte = (m_rxByte & ~(1 << m_bitIndex)) | (bit << m_bitIndex);

            if(--m_bitIndex < 0)
            {
                if(m_rxByte == m_ownAddress)
                {
                    m_state = State::SendAck;
                }
                else
                {
                    m_state = State::Idle;
                }
            }
        }
        break;

    case State::SendAck:
        if(rising)
        {
            gpio.sda.write(Bit :: One);

            m_state = State::SendingDataBits;
            m_bitIndex = 7;

            if(!this->m_buffer.empty())
                m_rxByte = this->m_buffer.front();
            else
                m_rxByte = Byte(0);
        }
        break;

    case State::SendingDataBits:
        if(rising)
        {
            bool bit = (m_rxByte >> m_bitIndex) & 0x01;
            gpio.sda.write(bit ? Bit :: One : Bit :: Zero);

            if(--m_bitIndex < 0)
            {

                if(this->m_buffer.size())
                    this->m_buffer.pop();

                if(this->m_buffer.size())
                {
                    m_rxByte = this->m_buffer.front();
                    m_bitIndex = 7;
                }
                else
                {
                    m_state = State::Idle;
                }
            }
        }
        break;

    case State::Idle:
        break;
    }
}
