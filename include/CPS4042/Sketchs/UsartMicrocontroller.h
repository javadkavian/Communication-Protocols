#ifndef USARTMICROCONTROLLER_H
#define USARTMICROCONTROLLER_H

#include <CPS4042/Hardwares/Boards/Esp8266.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/LogColors.h>

#include <iostream>
#include <random>
#include <cstdint>

class UsartMicroController : public AbstractSketch<Boards::Esp8266> {
public:
    explicit UsartMicroController(Boards::Esp8266* node) : AbstractSketch<Boards::Esp8266>{node} {}

private:
    Byte m_packet[3];
    int m_index = 0;

public:
    std::int32_t setup(Boards::Esp8266::Gpio& gpio) override {
        std::cout << CLR_GREEN << "[ESP8266] : setup completed\n";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, 255);
        Byte address = dist(gen);

        node()->usart.write(address);

        std::cout << CLR_YELLOW
                  << "[ESP8266] : sent address to USB : 0x"
                  << std::hex
                  << (int)(address & 0xFF)
                  << std ::endl;
        return 0;
    }

    std::int32_t loop(Boards::Esp8266::Gpio& gpio) override {
        Byte receivedData = node()->usart.read();
        if (receivedData != 0) {
            std::cout << CLR_YELLOW
                      << "[ESP8266] : received data: 0x"
                      << std::hex
                      << (int)(receivedData & 0xFF)
                      << std::endl;
        }
        node()->usart.run(gpio);
        delay(100);
        return 0;
    }
};

#endif  // USARTMICROCONTROLLER_H
