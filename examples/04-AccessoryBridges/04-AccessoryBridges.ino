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
// Example 4: HomeKit Bridges and Bridge Accessories      //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h"

void setup() {

  // So far we've created HomeKit devices that each contain just a single Accessory.  It is also possible for a
  // HomeKit device to contain multiple, distinct Accessories, each represented by a separate Accessory Tile in the Home App.
  // For example, a single HomeKit device may control multiple lighting appliances, such as a Floor Lamp, a Desk Fan,
  // and some Recessed Lights, instead of just a single appliance with multiple functions, such as in our Ceiling Fan example.
 
  // Apple calls a single HomeKit device that contains more than one Accessory a "Bridge" device. There is nothing special you
  // need to add to your HomeSpan sketch to configure it as a Bridge.  This is because beginning with iOS 27, as long your sketch
  // contains more than one Accessory, the Home App will automatically consider it a Bridge device.

  // However, there is one caveat:  when pairing a Bridge device, the Home App assumes that the very first Accessory defined
  // represents the Bridge itself.  The Home App does not create a Tile for this "Bridge" Accessory, but it does provide links to
  // the Bridge from within the Settings Panel of all the other Accessories in your sketch.  As such, the only Services you
  // should instantiate in the first Accessory are non-operational Services, such as the required AccessoryInformation() Service.
  // Do NOT add any operational Services, such as a LightBulb() or Fan(), to the first Accessory in a Bridge device. These Services
  // can be created in any Accessory except for the first one defined in your sketch.

  // To summarize ---
  //
  //  * if your device only operates a single appliance, you only need to create ONE Accessory (as shown in Examples 1, 2 and 3)
  //
  //  * if your device operates two separate appliances (represented by two separate Accessory Tiles), you need to
  //    create THREE Accessories.  The first will be the "Bridge" Accessory containing only the AccessoryInformation() Service;
  //    the second and third will be the operating Accessories containing whatever Services you need for your appliances.

  // Example 4 below demonstrates how to create a Bridge device containing 4 operating appliances:
 
  Serial.begin(115200); 

  homeSpan.begin(Category::Bridges,"HomeSpan Bridge");    // Here we specify the Bridges() Category, though you can choose any Category you want

  /////////    

  new SpanAccessory();                                    // The first Accessory defined is the "Bridge" Accessory.  It contains nothing but the AccessoryInformation() Service
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("My Bridge");                // This is the name that the Home App will display once you begin the pairing process

  /////////    

  new SpanAccessory();                                    // The second Accessory will be our first operating appliance: the Advanced Ceiling Fan from Example 3
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Variable-Speed Fan");
                      
    new Service::LightBulb();
      new Characteristic::On(true);
      new Characteristic::Brightness(50);
      new Characteristic::ConfiguredName("Main Light");

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Night Light");       
      (new Characteristic::Brightness())->setRange(0,100,50);
    
    new Service::Fan();
      new Characteristic::Active();             
      new Characteristic::RotationDirection();
      (new Characteristic::RotationSpeed(50))->setRange(0,100,25);
      new Characteristic::ConfiguredName("Big Fan");

  /////////    

  new SpanAccessory();                                    // Our third Accessory controls two different Floor Lamps      
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Floor Lamps"); 

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Chair Lamp");

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Couch Lamp");
      
  /////////    

  new SpanAccessory();                                    // Our fourth Accessory controls dimmable Recessed Lights
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Recessed Lights"); 

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::Brightness();

  /////////    

  new SpanAccessory();                                    // And our fifth Accessory controls a simple Desk Lamp
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Desk Lamp");

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Reading Light");


} // end of setup()

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // end of loop()

//////////////////////////////////////

// ------ More about Bridges ------
//
//  * CAN you create a Bridge device even for a single operating appliance?  Yes. Such a sketch would define TWO Accessories.
//    The first would be the Bridge and the second would be the operating appliance.  SHOULD you create a Bridge device even
//    for a single operating appliance?  Simply a matter of taste --- the Accessory Tile will operate the same way in either case.
//
//  * How many Accessories can you create in a single Bridge device?  HAP specifications state that a Bridge device may contain
//    up to 150 Accessories. Yes, this has been tested with HomeSpan.
//

// ------ More about the Name() and ConfiguredName() Characteristics ------
//
//  One advantage of devices with multiple Accessories is that they make for great tutorials showing how different
//  settings impact the look and function of different Accessories.  As discussed in Example 2, if an Accessory has more
//  than one Service, you can provide names for each Service that the Home App will display when you open its Accessory Tile.
//
//  Note that in the sketch above, the second and third Accessories each have multiple Services of the same type.  As a result,
//  the Home App will use the Name() Characteristics to label each Accessory Tile, but the ConfiguredName() Characteristics
//  will be used to label the controls for each "duplicated" Service shown once you open each Accessory Tile.
//
//  In contrast, the fourth Accessory only has a single Service, and thus there would seem to be no need to create a
//  ConfiguredName() Characteristic, since it would not be displayed by the Home App when you open the Accessory Tile.
//
//  But in the fifth Accessory we added a ConfiguredName() Characteristic to the LightBulb() Service even though it is the
//  only Service defined for the Accessory and thus this name will NOT be displayed under the Lightbulb Control when you open
//  the Accessory Tile.  However, as you will see in the Home App if you pair this sketch, when you include both a
//  Name() Characteristic and a ConfiguredName() Characteristic for an Accessory that contains only a single controlling Service,
//  the Accessory Tile itself displays the ConfiguredName("Reading Light") instead of the Name("Desk Lamp")!
//
// Why is this interesting?  Because HomeKit treats the Name() and ConfiguredName() Characteristics very differently.  The Name()
// Characteristic is only read by the Home App once during pairing, and never again.  If after pairing a device you update the sketch and
// change the Name() Characteristic for any Accessory, it will NOT be reflected in the Home App.  Similarly, if from within the Home App
// you change the name of an Accesssory Tile whose name is based on the Name() Characteristic, the Home App will NOT inform your device of
// the update.  The Name() Characteristic on your device will therefore no longer match the name shown in the Home App after changes are made.
//
// In contrast, the ConfiguredName() Characteristic is fully read-write.  If you change it in your sketch, the changes will be reflected in
// the Home App.  And if you change it in the Home App, an update will be transmitted to your device to keep everything in sync.
//
// To see this for yourself, after pairing the above sketch, type 'I' into your Serial Monitor for a complete list of the values of every
// Characteristic.  Make some changes to various names in the Home App and type 'I' again.  You should see that any name created with the
// ConfiguredName() Characteristic stays in sync with the Home App.  Any name created with the Name() Characteristic does not reflect such changes.




