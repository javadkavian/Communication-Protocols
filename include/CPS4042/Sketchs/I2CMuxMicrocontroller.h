#ifndef I2CMUXMICROCONTROLLER_H
#define I2CMUXMICROCONTROLLER_H


#include <CPS4042/Hardwares/Boards/Esp8266.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/LogColors.h>

#include <iostream>
#include <random>
#include <cstdint>

class I2CMuxMicroController : public AbstractSketch<Boards::Esp8266> {
public:
    explicit I2CMuxMicroController(Boards::Esp8266* node) : AbstractSketch<Boards::Esp8266>{node} {}

private:
    Byte m_packet[3];
    int m_index = 0;
    enum State {
        SendingAddress,
        ReceivingData,
    };

    State m_state{SendingAddress};
    Byte address{1};

public:
    std::int32_t setup(Boards::Esp8266::Gpio& gpio) override {
        std::cout << CLR_GREEN << "[ESP8266] : setup completed\n";
        return 0;
    }

    std::int32_t loop(Boards::Esp8266::Gpio& gpio) override {
        switch(m_state) {
            case State::SendingAddress:
                node()->usart.write(address);
                address = (address == 1) ? 2 : 1;

                std::cout << CLR_YELLOW
                          << "[ESP8266] : sent address to USB : 0x"
                          << std::hex
                          << (int)(address & 0xFF)
                          << std ::endl;

                m_state = State::ReceivingData;
                break;
            case State::ReceivingData:


                Byte receivedData = node()->usart.read();
                if (receivedData != 0) {
                    std::cout << CLR_YELLOW
                              << "[ESP8266] : received data: 0x"
                              << std::hex
                              << (int)(receivedData & 0xFF)
                              << std::endl;
                    m_state = State::SendingAddress;
                }
                break;
        }
        node()->usart.run(gpio);
        delay(100);
        return 0;
    }
};


#endif  // I2CMUXMICROCONTROLLER_H
