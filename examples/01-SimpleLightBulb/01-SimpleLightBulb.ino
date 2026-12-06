/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2020-2026 Gregg E. Berman
 *  
 *  https://github.com/HomeSpan/HomeSpan
 *  
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is
 *  furnished to do so, subject to the following conditions:
 *  
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *  
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *  
 ********************************************************************************/
 
////////////////////////////////////////////////////////////
//                                                        //
//    HomeSpan: A HomeKit implementation for the ESP32    //
//    ------------------------------------------------    //
//                                                        //
// Example 1: A non-functioning on/off light control      //
//            constructed from basic HomeSpan components  //
//                                                        //
////////////////////////////////////////////////////////////


  // WELCOME TO HOMESPAN!
  
  // This first example introduces the HomeSpan library and demonstrates how to implement a simple on/off light control
  // using a combination of HomeSpan Accessory, Service, and Characteristic objects.  Once this sketch has been uploaded
  // to your HomeSpan device and the device is paired to your home, a new "lightbulb" tile will appear in the Home App of your iPhone,
  // iPad, or Mac.
  
  // Though the tile will be fully operational (i.e. you can change the status of the lightbulb from "on" or "off"), we won't yet connect
  // an actual light or LED to the HomeSpan device, so nothing real will light up.  Instead, in this and the next few examples, we'll focus
  // on learning about the different ways HomeKit controls can be configured.  Starting in Example 5, we'll connect an LED to the device
  // and introduce the methods that actually turn the LED on and off from your Home App.

  // NOTE: All HomeSpan examples are best understood when reviewed in conjunction with the documentation provided on the HomeSpan GitHub page.
  // See https://github.com/HomeSpan/HomeSpan for details and references.  In particular, you may want to review the HomeSpan API Overview
  // page before proceeding.

  // LET'S GET STARTED...

#include "HomeSpan.h"         // HomeSpan sketches always begin by including the HomeSpan library

void setup() {                // Your HomeSpan code should be placed within the standard Arduino setup() function
 
  Serial.begin(115200);       // Start a serial connection so you can receive HomeSpan diagnostics and control the device using HomeSpan's Command-Line Interface (CLI)

  // The HomeSpan library creates a global object named "homeSpan" that encapsulates all HomeSpan functionality.
  // The begin() method is used to initialize HomeSpan and start all HomeSpan processes.
  
  // The first two parameters are the Device Category and Device Name, which are used by HomeKit to configure the icon and name
  // of the device shown in the Home App when initially pairing a HomeSpan device with your iPhone.  Other optional
  // parameters for the begin() method are detailed in the HomeSpan API Reference.
  
  // IMPORTANT: The Device Name you choose below MUST BE UNIQUE across all your HomeSpan devices!

  homeSpan.begin(Category::Lighting,"HomeSpan LightBulb");   // initializes HomeSpan; sets the Device Name to "HomeSpan Lightbulb" and the Device Category to Lighting

  // Next, we construct a simple HAP Accessory Database with a single Accessory containing two Services,
  // each with their own required and some optional Characteristics.
  
  new SpanAccessory();                              // Begin by creating a new Accessory using SpanAccessory(), no arguments needed

    new Service::AccessoryInformation();            // HAP requires every Accessory to FIRST implement an AccessoryInformation() Service

  // The only REQUIRED Characteristic for the AccessoryInformation() Service is the special Identify() Characteristic.  We will see
  // how it gets used in a later example.  For now, we just need to make sure it is included:
  
      new Characteristic::Identify();               // Create the required Identify Characteristic (no arguments needed)
      
  // The Accessory Information Service also includes five OPTIONAL Characteristics.  The first one, the Name() Characteristic, is important
  // since it lets you define the Name of the Accessory itself.  This is different from the Device Name you defined above.  Whereas the Device Name
  // is only used to show you the name of the device when pairing, the Name() Characteristic is displayed in the Home App as the name on the Accessory Tile itself.

  // During pairing, when the Home App asks you to name your Accessory, it will pre-populate the field with the name you have chosen with this Characteristic.
  // You can change it while pairing, or at any other time in the future via the Settings Panel for the Accessory Tile in the Home App, so the name you pick
  // below is not all that critical.  But it helps inform the user of what Accessory is being paired.  Note if you do not create a Name() Characteristic,
  // the Home App will not pre-populate an Accessory Name for you when pairing, but will require you to type in an Accessory Name before pairing proceeds.

  // Here we pre-populate the Accessory with the name "My Light":

      new Characteristic::Name("My Light");

  // The other four optional Characteristics are for informational purposes only --- their values are displayed in the Home App's Settings Panel for each Accessory.
  // Feel free to uncomment the lines and implement any combination of them, or none at all.
                                                      
      // new Characteristic::Manufacturer("HomeSpan");   // Manufacturer of the Accessory (arbitrary text string, and can be the same for every Accessory)
      // new Characteristic::SerialNumber("123-ABC");    // Serial Number of the Accessory (arbitrary text string, and can be the same for every Accessory)
      // new Characteristic::Model("120-Volt Lamp");     // Model of the Accessory (arbitrary text string, and can be the same for every Accessory)
      // new Characteristic::FirmwareRevision("0.9");    // Firmware of the Accessory (arbitrary text string, and can be the same for every Accessory)

  // Now that the required AccessoryInformation() Service and its Characteristics have been defined, we can finally create our LightBulb() Service

    new Service::LightBulb();                       // Create the LightBulb() Service
      new Characteristic::On();                       // This Service requires the On() Characterstic to turn the light on and off

  // That's all that's needed to define a database from scratch, including all required HAP elements, to control a single lightbulb.
  // Of course this sketch does not yet contain any code to implement the actual operation of the light - there is nothing to
  // turn on and off.  But you'll still see a Light Bulb tile show up in your Home App with an ability to toggle it on and off.

} // end of setup()

//////////////////////////////////////

void loop(){

  // The code in setup above implements the Accessory Attribute Database, but performs no operations.  HomeSpan itself must be
  // continuously polled to look for requests from Controllers, such as the Home App on your iPhone.  The poll() method below is all that
  // is needed to perform this continuously in each iteration of loop()
  
  homeSpan.poll();         // run HomeSpan!
  
} // end of loop()

// Congratulations!  You've created your first HomeSpan sketch, ready to be uploaded to your ESP32 board and paired with HomeKit.
//
//
