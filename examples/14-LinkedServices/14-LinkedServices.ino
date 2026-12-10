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
// Example 14: Linked Services                            //
//             * implementing a multi-head Spa Shower     //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 

  // HAP normally treats multiple Services created within the same Accessory as independent of one another.  However, certain HAP Services are designed to represent a central point
  // of control over other, more typical Services.  For example, you can create an Accessory with one or more Valve Services, each operating independently.  But HAP also includes a
  // Faucet Service that can be used to "control" one or more Valve Services.  This is done by LINKING the Faucet Service to one or more Valve Services.
  //
  // Only a few types of HAP Services allow/require links to be made to other Services, and only a few types of Services can be selected as a link.
  //
  // Linked Services can be created in HomeSpan using the addLink() method.  For example, if spaShower is a pointer to a Faucet Service, and showerHead and handSprayer are both
  // pointers to Valve Services, you can link the faucet to the valves as follows:
  //
  //   spaShower->addLink(showerHead);
  //   spaShower->addLink(handSprayer);
  //
  // The addLink method returns a pointer to the object that called it, which provides you with the option of combining both methods above into a single line as follows:
  //
  //   spaShower->addLink(showerHead)->addLink(handSprayer);
  // 
  // You can also retrieve a vector of all the Services you have linked to another Service using the getLinks() method.  This method takes an optional template argument so that instead
  // returning a vector of pointers to the generic SpanService class, it will recast those into a specific Service.  For example, from within a Faucet Service containing linked Valves
  // defined in MyValveService, use `for(auto valve : getLinks<MyValveService *>()) { if(valve->active->getVal()) ... }` to check which Valves are active.

  // Note that HAP does *not* provide any of the actual logic that's needed for the "controlling" Service to operate the "linked" Services.  This must still be programmed by the user.
  // More so, the logic needs to conform with the behavior HAP expects for the Service as outlined in the HAP documention for the controlling Service.  The only thing HAP really does with
  // Linked Services, besides making you do extra work, is to provide a customized Tile that shows you the controlling Service and the Services to which it is linked.

  // Also as noted above, only a few Services support the Linked Services protcol.  If you use the addLink() method with Services that do not support linkages, HAP will simply ignore
  // the linkage request.  But the reverse is not true.  If you implement a Service that requires other Linked Services (such as a Faucet) you MUST create those linkages for the 
  // Service to operate properly.
  
  // Example 14 below demonstrates Linked Services by implementing a multi-head Spa Shower using one HAP Faucet Service and four HAP Valve Services.  As usual, we will create
  // our own "child" Services from HAP's Faucet and Valve Services so we can add the logic required to implement our device.  However, instead of placing all that logic in separate
  // *.h files, we include them directly in the main sketch file (below) to illustrate an alternative way of organizing your sketch code.

  // Also, to help demonstrate the effect of Linking Services, the example implements two Accessories each containing one Faucet and four Valves with the only difference that in the 
  // first Accessory the Valves are linked to the Faucet and in the second they are not.  The differences between the two will be very apparent in the Home App once you pair the device.

//////////////////////////////////////

  // The Faucet() and Valve() Services

  // The HAP Valve() Service requires both an Active() Characteristic and an InUse() Characteristic.  The Active() Characteristic controls whether a Valve is open (active) or closed (inactive).
  // This Characteristic is normally controlled by the user through the Home App.  The InUse() Characteristic specifies whether there is water (or gas, etc.) actually flowing
  // through the Valve.  This is because opening a Valve does not necessarily mean water will be flowing.  There may be another real-world "master" Valve that also needs to be open
  // before water can begin flowing. Or there may be another Service that must also be active to enable water to flow through the Valve.  Hence, InUse() can either be true or false
  // if the Valve is open, but it can only be false if the Valve is closed. The Home App cannot change the InUse() Characteristic.  It is only read by the Home App as a status.

  // It is possible to create a multi-valve Accessory where each Valve is controlled independently from the Home App, and HomeSpan uses internal logic to determine, based
  // on the combination of Valves that are open or closed, which Valves have water flowing (InUse=true) and which do not (InUse=false).

  // The HAP Faucet Service is an "overlay" used to create a "central control switch" for all the Valves linked to it.  When Valves are Linked to a Faucet within a single Accessory,
  // the Home App displays each Valve as a small icon on the control page of the Faucet.  Clicking a Valve icon toggles it open/close, and changes the icon accordingly.  However, water
  // is not supposed to flow unless the Faucet control switch itself is also turned on.  Thus, the logic you need to encode to implement a Linked Faucet() Service is to set the
  // InUse() Characteristic of a Valve to `true` ONLY if the Valve Service() AND the Faucet() Service are both active.  If the Faucet() Service is not active, but the Valve() Service is,
  // the InUse() Characteristic of all Valve() Services needs to be set to `false`.  Similarly, if the Faucet() Service is activated, the InUse() Characteristic of each Valve() Service
  // that is already active must be set to `true`.  This mimics how an actual Shower with a central controlling switch would operate.

  // In addition, the Home App displays one of 4 status messages as you operate the Faucet and Valve controls:

  // OFF:      The Faucet switch is OFF, AND the InUse() Characteristic for EVERY Valve is set to FALSE (no water flowing anywhere);
  // STOPPING: The Faucet switch is OFF, BUT at least one Valve still has its InUse() Characteristic set to TRUE.  Presumably this means the Valve is in the process of turning off;
  // STARTING: The Faucet switch is ON, BUT the InUse() Characteristic for EVERY Valve is set to FALSE.  This indicates the Shower is waiting for water to start flowing;
  // RUNNING:  The Faucet switch in ON, AND at least one of the Valves has its InUse() Characteristic set to TRUE.  This indicates water is flowing.

  // Here is the complete example:

//////////////////////////////////////

struct DEV_Valve : Service::Valve {                 // This defines a simple Valve

  // Note below we used a different style to define the Characteristics.  Instead of defining a pointer to SpanCharacteristic and than instantiating the object with `new`
  // in the constructor, we create the Characteristic in the declaration itself.  This means that when we call methods for these objects we will use `.` instead of `->`,
  // such as active.getVal() instead of active->getVal().

  Characteristic::Active active{};                 // Create the Active() Characteristic       
  Characteristic::InUse inUse{};                   // Create the InUse() Characteristic

  // For the ConfiguredName() Characteristic we revert to using a pointer followed by `new` in the constructor.  Why?  Because we want to initialize ConfiguredName() with
  // the valveName parameter passed in the constructor, so we need to defer creation of the object until then.  However, where in previous examples we had set
  // the declaration as `SpanCharacteristic *name;` here we use `Characteristic::ConfiguredName *name;` instead.  Either is fine since `name` would be instantiated in 
  // the contructor as a Characteristic::ConfiguredName() in either case.  The choice is purely stylistic.

  Characteristic::ConfiguredName *name;            // Define a pointer to the ConfiguredName() Characteristic

  DEV_Valve(const char *valveName){                                           // The constructor takes the name of the Valve as an argument

    new Characteristic::ValveType(Characteristic::ValveType::SHOWER_HEAD);    // Specify the Valve Type as a Shower Head
    name = new Characteristic::ConfiguredName(valveName);                     // Now instantiate (create) the ConfiguredName() Characteristic initialized with the valveName argument
  }

  // Note there is nothing in this structure except the constructor.  Neither an `update()` nor `loop()` method is needed.  All the logic is in the Faucet() Service below.

};

//////////////////////////////////////

struct DEV_Faucet : Service::Faucet {             // This defines a simple Faucet

  Characteristic::Active active{};                // The only Characteristic needed is Active()    

  DEV_Faucet(const char *faucetName){                 // The constructor takes a single argument: the name of the Faucet
    new Characteristic::ConfiguredName(faucetName);   // Here is yet another stylistic change - compare with how we declared and created ConfiguredName() above in the Valve() Service
  }

  // This is where ALL the logic governing the Valves lives

  void loop() override {                                              // Create the `loop()` method to continously poll the Active() Characteristics of Faucet and all Valves

    for(auto valve : getLinks<DEV_Valve *>()) {                       // Here we use `getLinks` to loop over a vector of pointers to the DEV_Valve Services that were linked to the Faucet
      if(active.timeVal()>2000 && valve->active.timeVal()>2000){      // Do not take any action until at least two seconds have elapsed to simulate the time it takes a Valve to open/close

        if(active.getVal() && valve->active.getVal() && !valve->inUse.getVal()){      // If the Faucet AND the Valve are both active, but InUse() is `false`...
            valve->inUse.setVal(true);                                                // ...turn on water!
            LOG0("Valve: %s = Water Flowing\n",valve->name->getString());
          }

        if((!active.getVal() || !valve->active.getVal()) && valve->inUse.getVal()){   // If either the Faucet OR the Valve is no active and InUse() is `true`...
          valve->inUse.setVal(false);                                                 // ...turn off water!
          LOG0("Valve: %s = Water Stopped\n",valve->name->getString());
        }
      }
    }
  }
};

//////////////////////////////////////

void setup() {

  Serial.begin(115200);
  
  homeSpan.begin(Category::ShowerSystems,"HomeSpan Shower");

  SPAN_ACCESSORY("Shower Test");

  // Below we create two versions of the Accessory - the first Links the Valves to the Faucet and the second simply implements each Service without any Linking.
  // The difference are significant as shown in the Home App.  Note the logic implemented above in the Service definitions is designed for the Linked version,
  // and will NOT function correctly for the Unlinked version of the Accessory (the controls will just say "Waiting...")

  SPAN_ACCESSORY("Shower 1");                       // A Shower Accessory that uses Linked Services
    (new DEV_Faucet("Linked Shower"))               // Since there is only a single standalone Service, the Home App will use this name for the Tile
    ->addLink(new DEV_Valve("Overhead"))            // the Home App does not display the name of the Linked Services, but these can be found (and changes) in the Setting Panel of the Accessory
    ->addLink(new DEV_Valve("Jet 1"))
    ->addLink(new DEV_Valve("Jet 2"))
    ->addLink(new DEV_Valve(("Sprayer")));

  SPAN_ACCESSORY("Shower 2");                       // A Shower Accessory that does not use Linked Services
    new DEV_Faucet("Unlinked Shower");              // Since there as multiple standalone Services, the Home App will retain "Shower 2" for the Tile, but will NOT show this name on the Control
    new DEV_Valve("Overhead");                      // These names will show up on the controls since there is more than one copy
    new DEV_Valve("Jet 1");
    new DEV_Valve("Jet 2");
    new DEV_Valve("Sprayer");

} // end of setup()

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // end of loop()

//////////////////////////////////////

