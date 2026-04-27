#include<CPS4042/Hardwares/Sensors/VL530X.h>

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
