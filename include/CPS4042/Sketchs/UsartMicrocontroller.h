#ifndef USARTMICROCONTROLLER_H
#define USARTMICROCONTROLLER_H

#include <CPS4042/Hardwares/Boards/Esp8266.h>
#include <CPS4042/Sketchs/AbstractSketch.h>
#include <CPS4042/Utils/ByteStream.h>
#include <CPS4042/Utils/LogColors.h>

#include <algorithm>
#include <iostream>

class UsartMicroController : public AbstractSketch<Boards::Esp8266> {
public:
    explicit UsartMicroController(Boards::Esp8266* node) : AbstractSketch<Boards::Esp8266>{node} {}

private:
    Byte m_packet[3];
    int m_index = 0;

public:
    std::int32_t setup(Boards::Esp8266::Gpio& gpio) override {
        std::cout << CLR_GREEN << "[ESP8266] setup completed\n";
        return 0;
    }

    std::int32_t loop(Boards::Esp8266::Gpio& gpio) override {
        node()->usart.run(gpio);

        delay(100);
        return 0;
    }
};

#endif  // USARTMICROCONTROLLER_H
