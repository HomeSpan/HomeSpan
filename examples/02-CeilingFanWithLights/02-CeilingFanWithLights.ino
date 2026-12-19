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
// Example 2: A simple on/off ceiling fan with two        //
//            integrated on/off lights                    //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h"         // Always start by including the HomeSpan library

void setup() {

  // Example 2 builds on Example 1 to show how adding multiple Services to a single Accessory allows us to create a multi-featured Accessory,
  // such as a Ceiling Fan with both a Main Light and a Night Light.  This example also introduces the optional ConfiguredName() Characteristic
  // which can be used to provide specific names for each Service.  This is needed so we can provide labels in the Home App for the user to know
  // which Light Bulb switch operates the Main Light, and which operates the Night Light

  // For clarity, comments have been removed for lines that are the same as in the previous example
   
  Serial.begin(115200);

  homeSpan.begin(Category::Fans,"HomeSpan Ceiling Fan");    // Initialize HomeSpan - note the Category has been set to "Fans"

  new SpanAccessory();
  
    new Service::AccessoryInformation();                    // As in the prior example, for each Accessory we must always create the required AccessoryInformation() Service first
      new Characteristic::Identify();
      new Characteristic::Name("My Ceiling Fan");             // Here we create a name for the Accessory Tile (which can be changed anytime in the Home App)

    new Service::LightBulb();                               // Next we create our first LightBulb() Service
      new Characteristic::On();                               // As before, we need to defined the required On() Characteristic().  And then...
      new Characteristic::ConfiguredName("Main Light");       // NEW:  We use the ConfiguredName() Characteristic to provide a name for this specific Service

    new Service::LightBulb();                               // Now we add in the second LightBulb() Service...
      new Characteristic::On();                               // create the required On() Characteristic...
      new Characteristic::ConfiguredName("Night Light");      // ...and provide its name

    new Service::Fan();                                     // Finally, we create the Fan() Service
      new Characteristic::Active();                           // Note the Fan() Service requires the Active() Characteristic to turn the fan on and off
      new Characteristic::ConfiguredName("Big Fan");          // And as above, let's create a name for this specific Service


  // If everything worked correctly, after pairing you should see a single Tile in the Home App labeled "My Ceiling Fan".
  // When you click on that Tile the Home App should then show three switch controls:
  // 
  //  * one Light switch labeled "Main Light"
  //  * one Light switch labeled "Night Light", and
  //  * a Fan switch with...no label?

  // The reason why there is no label for the Fan switch is that (at least as of iOS 27.2) the Home App only shows
  // labels on controls if they are not unique within a single Accessory and therefore require labels to distinguish.
  // Since there is only one Fan() Service in our example, there is no ambiguity and thus the Home App ignores the name
  // we specified.  To check this yourself, uncomment the lines below to add a second Fan() Service, and see what happens:

    // new Service::Fan();                                     // add a second Fan Service
    //   new Characteristic::Active();                  
    //   new Characteristic::ConfiguredName("Small Fan");

  // Note that normally when you make changes to Services and Characteristics in a sketch you need to unpair your device,
  // reset the HomeKit Device ID by typing 'H' into the Serial Monitor, and then re-pair the device in the Home App.  However,
  // certain types of changes, such as adding a new Service at the end of a sketch, do not alter any of the current Services
  // but only extend the sketch's HAP database.  In such cases you do not need to unpair and re-pair.  Simply re-compile the
  // sketch, and after it has re-connected to the network, close the Home App and open it again (or just wait a minute or so).
  // The Accessory should be automarically updated to reflect the new sketch, and you should see that your Accessory now has:
  //
  //  * one Light switch labeled "Main Light"
  //  * one Light switch labeled "Night Light"
  //  * one Fan switch labeled "Big Fan", and 
  //  * one Fan switch labeled "Small Fan", exactly as expected.

  // Some additional points to note:
  //
  //  * The names you specify with the ConfiguredName() Characteristic can be changed at any time from the Home App via the
  //    Settings Panel for the Accessory.  However, unlike the Name() Characteristic associated with the Accessory Tile,
  //    the names of the individual Services set with ConfiguredName() are shown only after pairing is completed --- they are
  //    not shown in the Home App during the pairing process itself.
  //
  //  * As noted above, the ConfiguredName() Characteristic is optional.  If not specified, the Home App will choose names
  //    for each Service and ensure they are unique (e.g. Light 1, Light 2, Fan 1, Fan 2, etc.)
  //
  //  * For Accessories containing multiple, independent Services (such as in the above sketch), the Home App has an option
  //    (avaiable on Home App's Settings Panel for the Accessory) to "Show as Separate Tiles".  When you do so, each Service
  //    appears as its own Tile with the ConfiguredName() specified above without regard to whether or not there is more than
  //    one similar Service.
  //
  //  
  
} // end of setup()

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // end of loop()
