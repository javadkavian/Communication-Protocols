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

void Esp8266::I2C::run(Gpio& gpio)
{
    bool scl = gpio.scl.isHigh();

    bool rising = (!m_prevScl && scl);
    m_prevScl = scl;

    if(!m_started)
        return;

    switch(m_state)
    {
    case State::SendingAddressBits:
        if(rising)
        {
            // Output next bit of address on SDA
            bool bit = (m_txByte >> m_bitIndex) & 0x01;
            gpio.sda.drive(bit ? High : Low);

            if(--m_bitIndex < 0)
            {
                m_state = State::WaitForAck;
                // Release SDA so slave can ACK
                gpio.sda.release();
            }
        }
        break;
    case State::WaitForAck:
        if(rising)
        {
            bool ack = gpio.sda.isLow();
            if(ack)
            {
                // Slave ACKed -> start reading data
                m_state = State::ReceivingDataBits;
                m_bitIndex = 7;
                m_txByte = 0;
            }
            else
            {
                // No ACK -> stop
                m_state = State::Idle;
            }
        }
        break;

    case State::ReceivingDataBits:
        if(rising)
        {
            // Sample SDA
            bool bit = gpio.sda.isHigh();
            m_txByte = (m_txByte & ~(1 << m_bitIndex)) | (bit << m_bitIndex);

            if(--m_bitIndex < 0)
            {
                // One full byte received
                this->m_buffer.push(m_txByte);

                // Prepare for next byte
                m_bitIndex = 7;
                m_txByte = 0;

                // (Optional) Master could ACK here, but simplified protocol skips it
            }
        }
        break;

    case State::Idle:
        break;
    }
}