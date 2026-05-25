<p align='center'>
    <img src='image/logo.png' style='width: 45vh;'>
</p>

## Description:
This middleware can automatically control the temperature and humidity of the greenhouse using the **DHT22** sensor, you will also be able to check the amount of light inside the greenhouse and control the lighting and water pump with your phone. You can install it on the **Nodemcu** and **Wemos D1** development board and easily manage your greenhouse with the least necessary equipment.

## Middleware panel:

<div style='display: flex;'>

<img src='image/screenshot_1.jpg' style='margin-right: 3vh;'>

<img src='image/screenshot_2.jpg'>

</div>

## How to connect:
**Wemos D1 mini:**
<img src='image/wemos.jpg' alt='wemos_d1'>

**NodeMCU:**
<img src='image/nodemcu.jpg' alt='nodemcu'>

> **Note:** For consumers with coils such as motors, it is better to use a snubber circuit to prevent induced voltage.

<div style='display: flex;'>

<img src='image/snubber.png' alt='snubber'>

<img src='image/snubber.jpg' alt='snubber'>

</div>

## Necessary equipment:
- Wemos D1 or Nodemcu development board
- DHT22 temperature and humidity sensor
- 4-channel and 2-channel relay module
- Photocell light resistor
- 10kΩ resistor 1/4 Watt
- Breadboard jumper wire

## Monitor serial commands:
You can use the **status** command to get the temperature, humidity and brightness.
```
Golkhune> status
Temperature: 28°C
Humidity: 53%
Brightness: 67%
Uptime: 26H
Minimum temperature: 25°C
Maximum temperature: 31°C
Minimum humidity: 54%
Maximum humidity: 68%
```

With the **output** command, you can find out the status of the relays.
```
Golkhune> output
Heater: ON
Cooler: OFF
Fog_maker: OFF
Fan: ON
Bulb: OFF
Water_pump: OFF
```

With the **control** command, you can know the status of the bulb and the water pump and turn them on and off by entering the **bulb** and **water_pump** command.
```
Golkhune> control
bulb => OFF
water_pump => ON

Golkhune> bulb
bulb => ON

Golkhune> water_pump
water_pump => OFF
```

Using the **settings** command, you can view the settings stored on the module and change their value by putting the = character at the end of their name.
```
Golkhune> settings
access_point_name: Golkhune
access_point_pass: 
set_min_temperature: 20
set_max_temperature: 30
set_min_humidity: 50
set_max_humidity: 70
delay_time: 10s
temperature_scale: celsius

Golkhune> access_point_name=Greenhouse
Access point name saved successfully.

Golkhune> delay_time=20
Delay time saved successfully.
```

> **Note:** If you have forgotten the password of the access point, you can view it using the **settings** command in the serial monitor.
