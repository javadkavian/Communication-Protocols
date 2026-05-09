cmake_minimum_required(VERSION 3.19)
project(CPS4042 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)

add_executable(CPS4042
    include/CPS4042/main.h
    src/main.cpp


    include/CPS4042/Protocols/Protocol.h
    include/CPS4042/Wires/Link.h
    include/CPS4042/Wires/Pin.h
    include/CPS4042/Hardwares/Transmitter.h
    include/CPS4042/Units/Bit.h
    include/CPS4042/Units/Byte.h
    include/CPS4042/Units/Voltage.h
    include/CPS4042/Utils/Queue.h
    include/CPS4042/Hardwares/Board.h
    include/CPS4042/Hardwares/Processor.h
    include/CPS4042/Units/Frequency.h
    include/CPS4042/Units/BaudRate.h
    include/CPS4042/Hardwares/Boards/Esp8266.h
    include/CPS4042/Hardwares/Sensors/VL530X.h
    include/CPS4042/Globals/Object.h
    include/CPS4042/Sketchs/AbstractSketch.h

    include/CPS4042/Sketchs/Sensor.h
    include/CPS4042/Sketchs/Microcontroller.h
    include/CPS4042/Utils/Wave.h
    include/CPS4042/Utils/ByteStream.h

    include/CPS4042/Sketchs/HardDisk.h
    src/CPS4042/Hardwares/Boards/Esp8266.cpp
    src/CPS4042/Hardwares/Sensors/VL530X.cpp
    include/CPS4042/Utils/LogColors.h
    include/CPS4042/Hardwares/Comm/Usb.h
    src/CPS4042/Hardwares/Comm/Usb.cpp
    include/CPS4042/Sketchs/UsartMicrocontroller.h
    src/main_p1.cpp
    src/main_p2.cpp
    include/CPS4042/Hardwares/Comm/I2CMux.h
    src/CPS4042/Hardwares/Comm/I2CMux.cpp
    include/CPS4042/Sketchs/I2CMultiplexer.h
    include/CPS4042/Hardwares/Sensors/VL530X2.h
    src/CPS4042/Hardwares/Sensors/VL530X2.cpp

    include/CPS4042/Sketchs/I2CMuxSensor1.h
    include/CPS4042/Sketchs/I2CMuxSensor2.h
    include/CPS4042/Sketchs/I2CMuxMicrocontroller.h










)

target_include_directories(CPS4042
    PRIVATE
        ./include
        ~/elearn/CPS/HWs/HW1/boost_1_84_0
)

target_link_directories(CPS4042
    PRIVATE
        ~/elearn/CPS/HWs/HW1/boost_build_mingw/boost_build_mingw/install/lib
)

include(GNUInstallDirs)

install(TARGETS CPS4042
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
