// #include <CPS4042/Sketchs/HardDisk.h>
#include <CPS4042/Sketchs/I2CMultiplexer.h>
#include <CPS4042/Sketchs/I2CMuxSensor1.h>
#include <CPS4042/Sketchs/I2CMuxSensor2.h>

#include <CPS4042/Hardwares/Comm/I2CMux.h>
#include <CPS4042/Hardwares/Boards/Esp8266.h>
#include <CPS4042/Hardwares/Sensors/VL530X2.h>
#include <CPS4042/Sketchs/I2CMuxMicrocontroller.h>



#include <CPS4042/Units/Bit.h>
#include <CPS4042/Units/Byte.h>
#include <CPS4042/Wires/Pin.h>
#include <CPS4042/main.h>

std::int32_t main() {
    Boards::Esp8266 esp8266;
    Boards::I2CMux i2cmux;
    Sensors::Vl530x vl530x_a;
    Sensors::Vl530x2 vl530x_b;


    auto            linkRed    = std::make_shared<Link>();
    auto            linkBlack  = std::make_shared<Link>();
    auto            linkGreen  = std::make_shared<Link>();
    auto            linkYellow = std::make_shared<Link>();

    auto linkRed_a = std::make_shared<Link>();
    auto linkBlack_a = std::make_shared<Link>();
    auto linkGreen_a = std::make_shared<Link>();
    auto linkYellow_a = std::make_shared<Link>();

    auto linkRed_b = std::make_shared<Link>();
    auto linkBlack_b = std::make_shared<Link>();
    auto linkGreen_b = std::make_shared<Link>();
    auto linkYellow_b = std::make_shared<Link>();

    CPS_SET_OBJECT_NAME(esp8266);
    CPS_SET_OBJECT_NAME(i2cmux);
    CPS_SET_OBJECT_NAME(vl530x_a);
    CPS_SET_OBJECT_NAME(vl530x_b);

    CPS_SET_OBJECT_NAME_PTR(linkRed);
    CPS_SET_OBJECT_NAME_PTR(linkBlack);
    CPS_SET_OBJECT_NAME_PTR(linkGreen);
    CPS_SET_OBJECT_NAME_PTR(linkYellow);

    CPS_SET_OBJECT_NAME_PTR(linkRed_a);
    CPS_SET_OBJECT_NAME_PTR(linkBlack_a);
    CPS_SET_OBJECT_NAME_PTR(linkGreen_a);
    CPS_SET_OBJECT_NAME_PTR(linkYellow_a);

    CPS_SET_OBJECT_NAME_PTR(linkRed_b);
    CPS_SET_OBJECT_NAME_PTR(linkBlack_b);
    CPS_SET_OBJECT_NAME_PTR(linkGreen_b);
    CPS_SET_OBJECT_NAME_PTR(linkYellow_b);

    i2cmux.gpio().vdd1.attachLink(linkRed_a);
    i2cmux.gpio().gnd1.attachLink(linkBlack_a);
    i2cmux.gpio().scl.attachLink(linkGreen_a);
    i2cmux.gpio().sda.attachLink(linkYellow_a);

    vl530x_a.gpio().vdd.attachLink(linkRed_a);
    vl530x_a.gpio().gnd.attachLink(linkBlack_a);
    vl530x_a.gpio().scl.attachLink(linkGreen_a);
    vl530x_a.gpio().sda.attachLink(linkYellow_a);

    i2cmux.gpio().vdd2.attachLink(linkRed_b);
    i2cmux.gpio().gnd2.attachLink(linkBlack_b);
    i2cmux.gpio().scl2.attachLink(linkGreen_b);
    i2cmux.gpio().sda2.attachLink(linkYellow_b);

    vl530x_b.gpio().vdd.attachLink(linkRed_b);
    vl530x_b.gpio().gnd.attachLink(linkBlack_b);
    vl530x_b.gpio().scl.attachLink(linkGreen_b);
    vl530x_b.gpio().sda.attachLink(linkYellow_b);



    esp8266.gpio().vdd1.attachLink(linkRed);
    esp8266.gpio().gnd1.attachLink(linkBlack);
    esp8266.gpio().rx.attachLink(linkGreen);
    esp8266.gpio().tx.attachLink(linkYellow);
    esp8266.gpio().tx.setCanRead(false);

    i2cmux.gpio().vdd3.attachLink(linkRed);
    i2cmux.gpio().gnd3.attachLink(linkBlack);
    i2cmux.gpio().rx.attachLink(linkGreen);
    i2cmux.gpio().rx.setCanRead(false);
    i2cmux.gpio().tx.attachLink(linkYellow);

    I2CMuxMicroController micro(&esp8266);

    I2CMultiplexer mux(&i2cmux);
    I2CMuxSensor1 disSen_a(&vl530x_a);
    I2CMuxSensor2 disSen_b(&vl530x_b);

    micro.start();

    mux.start();
    disSen_a.start();
    disSen_b.start();


    return Application::exec();
}
