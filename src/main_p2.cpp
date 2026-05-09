// #include <CPS4042/Sketchs/HardDisk.h>
// // #include <CPS4042/Sketchs/I2CMultiplexer.h>
// #include <CPS4042/Sketchs/UsartMicrocontroller.h>
// #include <CPS4042/Sketchs/Sensor.h>
// #include <CPS4042/Units/Bit.h>
// #include <CPS4042/Units/Byte.h>
// #include <CPS4042/Wires/Pin.h>
// #include <CPS4042/main.h>

// std::int32_t
// main()
// {
//     Boards::Esp8266 esp8266;
//     Sensors::Usb usb;

//     auto            linkRed    = std::make_shared<Link>();
//     auto            linkBlack  = std::make_shared<Link>();
//     auto            linkGreen  = std::make_shared<Link>();
//     auto            linkYellow = std::make_shared<Link>();

//     CPS_SET_OBJECT_NAME(esp8266);
//     CPS_SET_OBJECT_NAME(usb);

//     CPS_SET_OBJECT_NAME_PTR(linkRed);
//     CPS_SET_OBJECT_NAME_PTR(linkBlack);
//     CPS_SET_OBJECT_NAME_PTR(linkGreen);
//     CPS_SET_OBJECT_NAME_PTR(linkYellow);

//     esp8266.gpio().vdd1.attachLink(linkRed);
//     esp8266.gpio().gnd1.attachLink(linkBlack);
//     esp8266.gpio().rx.attachLink(linkGreen);
//     esp8266.gpio().tx.attachLink(linkYellow);
//     esp8266.gpio().tx.setCanRead(false);

//     usb.gpio().vdd.attachLink(linkRed);
//     usb.gpio().gnd.attachLink(linkBlack);
//     usb.gpio().rx.attachLink(linkGreen);
//     usb.gpio().rx.setCanRead(false);
//     usb.gpio().tx.attachLink(linkYellow);

//     UsartMicroController micro(&esp8266);
//     HardDisk        disSen(&usb);

//     micro.start();
//     disSen.start();

//     return Application::exec();
// }
