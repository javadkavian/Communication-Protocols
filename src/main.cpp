// #include <CPS4042/Sketchs/HardDisk.h>
#include <CPS4042/Sketchs/I2CMultiplexer.h>
#include <CPS4042/Sketchs/Sensor.h>
#include <CPS4042/Sketchs/Sensor2.h>

#include <CPS4042/Hardwares/Comm/I2CMux.h>
#include <CPS4042/Hardwares/Sensors/VL530X2.h>


#include <CPS4042/Units/Bit.h>
#include <CPS4042/Units/Byte.h>
#include <CPS4042/Wires/Pin.h>
#include <CPS4042/main.h>

std::int32_t main() {
    Boards::I2CMux i2cmux;
    Sensors::Vl530x vl530x;
    Sensors::Vl530x2 vl530x_b;

    auto linkRed = std::make_shared<Link>();
    auto linkBlack = std::make_shared<Link>();
    auto linkGreen = std::make_shared<Link>();
    auto linkYellow = std::make_shared<Link>();

    auto linkRed_b = std::make_shared<Link>();
    auto linkBlack_b = std::make_shared<Link>();
    auto linkGreen_b = std::make_shared<Link>();
    auto linkYellow_b = std::make_shared<Link>();

    CPS_SET_OBJECT_NAME(i2cmux);
    CPS_SET_OBJECT_NAME(vl530x);
    CPS_SET_OBJECT_NAME(vl530x_b);


    CPS_SET_OBJECT_NAME_PTR(linkRed);
    CPS_SET_OBJECT_NAME_PTR(linkBlack);
    CPS_SET_OBJECT_NAME_PTR(linkGreen);
    CPS_SET_OBJECT_NAME_PTR(linkYellow);

    CPS_SET_OBJECT_NAME_PTR(linkRed_b);
    CPS_SET_OBJECT_NAME_PTR(linkBlack_b);
    CPS_SET_OBJECT_NAME_PTR(linkGreen_b);
    CPS_SET_OBJECT_NAME_PTR(linkYellow_b);

    i2cmux.gpio().vdd1.attachLink(linkRed);
    i2cmux.gpio().gnd1.attachLink(linkBlack);
    i2cmux.gpio().scl.attachLink(linkGreen);
    i2cmux.gpio().sda.attachLink(linkYellow);

    vl530x.gpio().vdd.attachLink(linkRed);
    vl530x.gpio().gnd.attachLink(linkBlack);
    vl530x.gpio().scl.attachLink(linkGreen);
    vl530x.gpio().sda.attachLink(linkYellow);


    i2cmux.gpio().vdd2.attachLink(linkRed_b);
    i2cmux.gpio().gnd2.attachLink(linkBlack_b);
    i2cmux.gpio().scl2.attachLink(linkGreen_b);
    i2cmux.gpio().sda2.attachLink(linkYellow_b);

    vl530x_b.gpio().vdd.attachLink(linkRed_b);
    vl530x_b.gpio().gnd.attachLink(linkBlack_b);
    vl530x_b.gpio().scl.attachLink(linkGreen_b);
    vl530x_b.gpio().sda.attachLink(linkYellow_b);

    I2CMultiplexer micro(&i2cmux);
    Sensor disSen(&vl530x);
    Sensor2 disSen_b(&vl530x_b);


    micro.start();
    disSen.start();
    disSen_b.start();

    return Application::exec();
}
