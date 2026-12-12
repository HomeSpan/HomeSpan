# HomeSpan Tutorials

The HomeSpan library includes many tutorial sketches of increasing complexity that take you through all the functions and features of HomeSpan.  The sketches are extensively annotated, and you'll even learn a lot about HomeKit itself by working through all the examples.  If you've already loaded HomeSpan into your Arduino IDE, the tutorials will be found under *File → Examples → HomeSpan*.  Each sketch is ready to be compiled and uploaded to your ESP32 device so you can see them in action.  Alternatively, you can explore just the code within GitHub by clicking on any of titles below.  Note: you may want to first read through the [HomeSpan API Overview](Overview.md) before exploring the tutorials.  They will probably make a lot more sense if you do!

Each example is designed to be operated after pairing your ESP32 to HomeKit so you can control HomeSpan from the Home App on your iPhone, iPad, or Mac.  If after exploring one example you want to try another example on the same device, you should first use the Home App to unpair the device *and then type 'H' into the Serial Monitor*, which causes HomeSpan to erase any remaining pairing data as well as its HomeKit Device ID.  HomeSpan will then reboot the device and automatically generate a *new* random HomeKit Device ID.  Generating a new Device ID with the 'H' command when making significant changes to sketches ensures the Home App will treat your device as new, and not rely on information it cached from the configuration associated with the previous Device ID.  See the [HomeSpan Command-Line Interface (CLI)](CLI.md) page for details on the 'H' and similar commands.

HomeSpan produces a significant amount of diagnostic log messages you may find useful.  Starting with Example 7, the sketches themselves will also produce example-specific log messages.  Typing 'L0', 'L1', or 'L2', into the Serial Monitor changes the Log Level of messages produced.  Upon start-up HomeSpan will default to 'L0' unless the sketch explicitly sets the Log Level to another value, as shown in some of the examples.  Even if the Log Level is set explicitly in the sketch, it can still be changed from the Serial Monitor at any time by typing 'L0', 'L1', or 'L2'.

All of the functions and methods presented in the examples are fully documented in the [HomeSpan Reference API](Reference.md).  When available, links to additional in-depth documentation explaining the features presented in each example are noted.

>[!NOTE]
> These Tutorials have been updated to reflect the behavior of the Home App as of iOS 27.2.  Apple constantly makes both small and very large changes to how the Home App and HomeKit works, with little notice and often no documentation.  Please feel free to open a new Issue if you find an example that is not functioning according to the description in the tutorial.

### [Example 1 - SimpleLightBulb](../examples/01-SimpleLightBulb)
This first example introduces the HomeSpan library and demonstrates how to implement a simple on/off light control using a combination of HomeSpan Accessory, Service, and Characteristic objects.  Once this sketch has been uploaded to your HomeSpan device and the device is paired to your home, a new "lightbulb" tile will appear in the Home App of your iPhone, iPad, or Mac. Though the tile will be fully operational (i.e. you can change the status of the lightbulb from "on" or "off"), we won't yet connect an actual light or LED to the HomeSpan device, so nothing real will light up.  Instead, in this and the next few examples, we'll focus on learning about the different ways HomeKit controls can be configured.  Starting in Example 5, we'll connect an LED to the device and introduce the methods that actually turn the LED on and off from your Home App.  HomeSpan API topics covered in this example include:

* the `homeSpan` global object, and it's `begin()` and `poll()` methods
* referencing HomeSpan categories defined in the `Categories::` namespace
* instantiating and naming a new `SpanAccessory`
* instantiating HomeSpan Services and Characteristics defined in the `Service::` and `Characteristic::` namespaces

See also: [HomeSpan API Overview](Overview.md)

### [Example 2 - CeilingFanWithLights](../examples/02-CeilingFanWithLights)
Example 2 shows how adding multiple operating Services to a single Accessory allows us to create a multi-featured Accessory, such as a ceiling fan with two integrated lights.  Also demonstrates how the optional `ConfiguredName()` Characteristic can be used to create custom names for each Service.

### [Example 3 - AdvancedCeilingFan](../examples/04-AdvancedCeilingFan)
Example 3 expands on Example 2 by adding Characteristics to set fan speed, fan rotation direction, and light brightness.  New HomeSpan API topics covered in this example include:

* using `setRange()` to set the allowable range and increment values for a Characteristic

### [Example 4 - AccessoryBridges](../examples/04-AccessoryBridges)
Example 4 builds on Example 3 by adding three additional and distinct Accessories to our configuration, each represented by its own Accessory Tile in the Home App. In the parlance of HomeKit, devices with more than one Accessory are known as "Bridge" devices.  This example provides all the details needed to create a fully compliant Bridge Device containing one "Bridge" Accessory and four separate operating Accessories.

### [Example 5 - WorkingLEDs](../examples/05-WorkingLEDs)
Example 5 expands on Example 1 by adding in the code needed to operate actual LEDs connected to an ESP32. Recall that in Example 1 we built out all the functionality to create an Accessory Tile inside the Home App to control an on/off light, even though it did not actually operate anything on the ESP32.  To operate actual devices, HomeSpan needs to be programmed to respond to "update" requests from the Home App by performing some form of operation on a real-world light.  New HomeSpan API topics covered in this example include:

* creating derived device-specific Service structures (classes) from a base HomeSpan Service class
* placing derived Service classes in their own \*.h files for readability and portability
* implementing the virtual `update()` method for your derived Services
* saving references to Characteristic objects with a `SpanCharacteristic *` pointer
* retrieving new and updated Characteristic values with the `getVal()` and `getNewVal()` methods

### [Example 6 - DimmableLED](../examples/06-DimmableLED)
Example 6 changes Example 5 so that LED #2 is now dimmable, instead of just on/off.  New HomeSpan API topics covered in this example include:

* implementing pulse-width-modulation (PWM) to control an LED attached to any ESP32 pin by instantiating an `LedPin()` object
* setting the brightness of an LED using the LedPin `set()` method
* storing similar derived Service classes in the same \*.h file for ease of use

See also: [Pulse Width Modulation](PWM.md)

### [Example 7 - MessageLogging](../examples/07-MessageLogging)
Example 7 illustrates how to add log messages to your HomeSpan sketch.  The configuration is the same as in Example 6 except for the inclusion of new log messages.  New HomeSpan API topics covered in this example include:

* using the `LOG0()`, `LOG1()`, and `LOG2()` macros to create log messages for different log levels
* setting the initial log level for a sketch with the `homeSpan.setLogLevel()` method
* using the `updated()` method to determine if HomeKit has requested an update to a particular Characteristic
* using the `SPAN_ACCESSORY()` macro to replace a very common set of 4 lines frequently used to create and name an Accessory

See also: [Message Logging](Logging.md)

### [Example 8 - RGB_LED](../examples/08-RGB_LED)
Example 8 illustrates how to control a common-cathode RGB LED to set any color and brightness.  New HomeSpan API topics covered in this example include:

* converting HomeKit Hue/Saturation/Brightness levels to Red/Green/Blue levels using `LedPin::HSVtoRGB()`
* using the optional template functionality of `getVal()`, such as `getVal<float>()`

### [Example 9 - ServiceLoops](../examples/09-ServiceLoops)
Example 9 introduces HomeKit *Event Notifications* to implement two new accessories - a Temperature Sensor and an Air Quality Sensor.  Of course we won't actually have these physical devices attached to the ESP32 for the purpose of this example, but we will simulate "reading" their properties on a periodic basis, and notify HomeKit of any changed values.  New HomeSpan API topics covered in this example include:

* implementing the virtual `loop()` method in a derived Service
* keeping track of elapsed time since the last update of a Characteristic with the `timeVal()` method
* setting the value of a Characteristic and triggering an Event Notification with the `setVal()` method

### [Example 10 - TargetStates](../examples/10-TargetStates)
Example 10 demonstrates the simultaneous use of both the `update()` and `loop()` methods by implementing two new Services: a Garage Door Opener and a motorized Window Shade.  Both examples showcase HomeKit's Target-State/Current-State framework.  New HomeSpan API topics covered in this example include:

* using Enumerated Constants to set the values of Characteristics that represent discrete states (e.g. "raising", "closing")

### [Example 11 - EmulatedPushButtons](../examples/11-EmulatedPushButtons)
Example 14 demonstrates how you can use the `setVal()` and `timeVal()` methods inside a Service's `loop()` method to create a tile in the Home App that emulates a pushbutton switch.  In this example pressing the tile in the Home App will cause it to turn on, blink an LED 3 times, and then turn off (just like a real pushbutton might do).

### [Example 12 - RealPushButtons](../examples/12-RealPushButtons)
This example introduces HomeSpan functionality that lets you easily connect real pushbuttons to any pin on your ESP32 device.  These pushbuttons can then be used to manually control any appliance connected to the device, such as a lamp or fan.  In this example we implement 3 pushbuttons to control the power, brightness, and a "favorites" setting of an LED, using a combination of single, double, and long button presses.  Event Notifications are sent back to HomeKit using the `setVal()` method after each pushbutton press so that the Home App Tiles immediately reflect your manual changes to the power and brightness of the LED.  New HomeSpan API topics covered in this example include:

* creating pushbutton objects on any ESP32 pin with `SpanButton()`
* implementing the virtual `button()` method in a derived Service
* parsing SINGLE, DOUBLE, and LONG button presses

### [Example 13 - ProgrammableSwitches](../examples/13-ProgrammableSwitches)
Example 13 does not introduce any new HomeSpan functionality, but instead showcases a unique feature of HomeKit that you can readily access with HomeSpan.  In all prior examples we used the ESP32 to control a local appliance - something connected directly to the ESP32 device.  We've then seen how you can control the device via HomeKit's iOS or MacOS Home App, or by the addition of local pushbuttons connected directly to the ESP32 device. In this example we do the opposite, and use pushbuttons connected to the ESP32 to control OTHER HomeKit devices of any type.  To do so, we use HomeKit's Stateless Programmable Switch Service.

### [Example 14 - LinkedServices](../examples/14-LinkedServices)
Example 14 introduces the HAP concept of Linked Services and demonstrates how they are used through the implementation of a multi-head Shower.  New HomeSpan API topics covered in this example include:

* creating Linked Services using the `addLink()` method
* retrieving a vector of Linked Service using the `getLinks()` method

This is a fairly complex example that purposely uses a variety of coding styles to illustrate the different ways C++ allows you to declare and create objects in HomeSpan.

### [Example 15 - SavingStatus](../examples/15-SavingStatus)
Example 15 demonstrates, through the implementation of two Dimmable LEDs, how the values of Characteristics can be automatically saved in the device's non-volatile storage (NVS) for restoration upon start-up if the device is loses power.   New HomeSpan API topics covered in this example include:

* instructing HomeSpan to store the value of a Characteristic in NVS by setting the second parameter of the constructor to `true`

### [Example 16 - WebLog](../examples/16-WebLog)
Example 16 illustrates, through the implementation of two On/Off LEDs, how to add a Web Log to your HomeSpan sketch, how to syncronize the internal clock of your device using an NTP time server, and how to create your own Web Log messages.  New HomeSpan API topics covered in this example include:

* enabling the HomeSpan Web Log and specifying an optional NTP time server with the `homeSpan.enableWebLog()` method
* using the `WEBLOG()` macro to create Web Log messages

See also: [Message Logging](Logging.md)

### [Example 17 - AdvancedTechniques](../examples/17-AdvancedTechniques)
Example 17 illustrates a number of advanced techniques through the implementation of a "dynamic" bridge that allows Light Accessories to be *interactively* added and deleted at any time without the need to reboot the device.  New HomeSpan API topics covered in this example include:

* creating custom CLI commands using `SpanUserCommand()`
* dynamically deleting Accessories with `homeSpan.deleteAccessory()`
* refreshing the Accessory database (which automatically updates the Home App) using `homeSpan.updateDatabase()`
* using `homeSpan.autoPoll()` to implement HomeSpan Polling in the background (and on the second core, if available)

### [Example 18 - AccessoryIdentifiers](../examples/18-AccessoryIdentifiers)
Example 18 shows how the Identifier Characteristic that is always present in each Accessory's required AccessoryInformation Service can be used to create a custom "identification routine" that can be triggered from within the Home App when pairing a device.  This example does not use any new HomeSpan methods.

### [Example 19 - TLV8 Characteristics](../examples/19-TLV8_Characteristics)
Example 22 demonstrates how to create and utilize TLV8-based Characteristics through the implementation of the DisplayOrder Characteristic used to set the order in which input sources for a Television Service are presented in the Home App.  New HomeSpan API topics covered in this example include:

* creating TLV8 objects using HomeSpan's TLV8 class
* updating TLV8 Characteristics using `setTLV()`

See also: [TLV8 Characteristics](TLV8.md) and [Television Service and Characteristics](TVServices.md)

 
## Other Examples

The following examples showcase a variety of HomeSpan and HomeKit functionality as referenced in different sections of the HomeSpan documentation.  The sketches can be found in the Arduino IDE under *File → Examples → HomeSpan → Other Examples*

### [TableLamp](../examples/Other%20Examples/TableLamp)
A basic implementation of a Table Lamp Accessory. Used as the tutorial in [HomeSpan API Overview](Overview.md)

### [RemoteControl](../examples/Other%20Examples/RemoteControl)
A standalone example that shows how to use HomeSpan's *RFControl* class to produce a custom pulse train.  For illustrative purposes the pulse widths are very long and suitable for output to an LED so you can "see" the pulse train. See the [RF/IR Generation](RMT.md) page for full details

### [ServoControl](../examples/Other%20Examples/ServoControl)
An implementation of a Window Shade that uses HomeSpan's *ServoPin* class to control the horizontal tilt of the slats. See [ServoPin](PWM.md#servopinuint8_t-pin-double-initdegrees-uint16_t-minmicros-uint16_t-maxmicros-double-mindegrees-double-maxdegrees) for full details

### [Television](../examples/Other%20Examples/Television)
An example of HomeKit's *undocumented* Television Service showing how different Characteristics can be used to control a TV's power, input sources, and a few other functions.  See the [Television Services and Characteristics](TVServices.md) page for full details

### [Pixel](../examples/Other%20Examples/Pixel)
Demonstrates how to use HomeSpan's *Pixel* and *Dot* classes to control one- and two-wire Addressable RGB/W/C LEDs.  See the [Addressable RGB LEDs](Pixels.md) page for full details

### [PixelTester](../examples/Other%20Examples/PixelTester)
A sketch to aid in determining the *pixelType* for any RGB/W/C LED Strip.  See the [Addressable RGB LEDs](Pixels.md) page for full details

### [Pixel-RGBWC](../examples/Other%20Examples/Pixel-RGBWC)
An additional Pixel example demonstrating how to implement an RGBWC Pixel light-strip with separate Home App controls for the RGB and WC LEDs

### [CustomService](../examples/Other%20Examples/CustomService)
Demonstrates how to create Custom Services and Custom Characteristics in HomeSpan to implement an Atmospheric Pressure Sensor recognized by the *Eve for HomeKit* app.  See [Custom Characteristics and Custom Services Macros](Reference.md#custom-characteristics-and-custom-services-macros) for full details
 
### [ProgrammableHub](../examples/Other%20Examples/ProgrammableHub)
Demonstrates how to implement a fully programmable Light Accessory Hub that allows the user to *dynamically* add/delete up to 12 Light Accessories directly through a device-hosted *web interface* or via HomeSpan's *command-line inteface*.  Each light can be configured as dimmable/non-dimmable with either no color control, full RGB color control, or color-temperature control.  Builds upon many of the techniques used in [Example 20](../examples/20-AdvancedTechniques)

### [RemoteSensors](../examples/Other%20Examples/RemoteSensors)
Demonstrates how *SpanCast* can be used to transmit messages from a battery-powered remote Air Quality Sensor running a light-weight sketch, to a wall-powered Air Quality Station running a full HomeSpan sketch implementing an Air Quality Sensor Accessory.  See HomeSpan's [SpanCast Repository](https://github.com/HomeSpan/SpanCast) for full details regarding the *SpanCast* class and all of its methods

### [FadingLED](../examples/Other%20Examples/FadingLED)
Demonstrates how the *LedPin* class can use the ESP32's built-in fading control to automatically fade an LED from from one level of brightness to another over a specified period of time. See the [LedPin](PWM.md#pulse-width-modulation-pwm) page for full details

### [MotorizedWindowShade](../examples/Other%20Examples/MotorizedWindowShade)
Demonstrates how to use the *StepperControl* class to operate a stepper motor.  Implements a motorized window shade based on [Example&nbsp;13](../examples/13-TargetStates) above. See the [Stepper Motor Control](Stepper.md) page for full details

### [CustomNVSPartition](../examples/Other%20Examples/CustomNVSPartition)
Demonstrates how to create a Custom Partition Scheme for your sketch by adding a *partitions.csv* file to your sketch folder.  Can be used to expand the size of the non-volatile-storage (NVS) partition, which may be needed when creating a HomeSpan device with many Accessories whose Characteristics you want to save in NVS

### [ExternalReference](../examples/Other%20Examples/ExternalReference)
Demonstrates how to access Characteristics of Services from outside those Services, such as from within the main Arduino `loop()`.  In this sketch we re-create the two LEDs in Example 5 with an added function in the main Arduino `loop()` that checks if both LEDs are on at the same time, and if so, they are automatically turned off

### [MultiThreading](../examples/Other%20Examples/MultiThreading)
Demonstrates how to use HomeSpan in a multi-threaded environment.  In this sketch we re-create a multi-threaded version of the Simple LightBulb in Example 1, but instead of calling `poll()` from the main Arduino `loop()`, we implement logic that sleeps for 10 second intervals (without interefering with HomeSpan!) and then automatically flips the power of the LightBulb from ON to OFF, or OFF to ON, depending on its current setting

---

[↩️](../README.md) Back to the Welcome page
