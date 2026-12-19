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

// Sometimes you need to access Characteristics from outside of the Service structure
// in which they were created so you can read and/or modify them in other parts of
// a sketch, such as from within the main Arduino loop().

// The sketch below is basically the same as Tutorial Example 2, in which we created a
// Ceiling Fan with both a Main Light and a Night Light.  However, this time we will 
// create global pointers to the On() Characteristics that we can then reference in the
// main loop() to do something unique.

#include "HomeSpan.h" 

// We begin by creating two pointers to an On() Characteristic.  These are created
// outside of any class or function so they are globally-scoped and can be
// accessed from anywhere else in this sketch.

// Note that there are just POINTERS to objects.  The objects themselves
// are not yet created.

Characteristic::On *mainLight;     // pointer to an On() Characteristic we will use for the Main Light
Characteristic::On *nightLight;    // pointer to an On() Characteristic we will use for the Night Light

//////////////////////////////////////

void setup() {

  Serial.begin(115200);

  homeSpan.begin(Category::Fans,"HomeSpan Ceiling Fan");

  new SpanAccessory();
  
    new Service::AccessoryInformation();
      new Characteristic::Identify();
      new Characteristic::Name("My Ceiling Fan");

    new Service::LightBulb();                     
      mainLight = new Characteristic::On();               // NEW!  Save the pointer to the Main Light On() Characteristic for re-use in the main loop() below
      new Characteristic::ConfiguredName("Main Light");

    new Service::LightBulb();                    
      nightLight = new Characteristic::On();              // NEW!  Save the pointer to the Night Light On() Characteristic for re-use in the main loop() below
      new Characteristic::ConfiguredName("Night Light");

    new Service::Fan();
      new Characteristic::Active();
      new Characteristic::ConfiguredName("Big Fan");

}

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();

// Because the pointers mainLight and nightLight were created in the global scope, they will still exist even after setup() is completed.
// This means we can use them to access the Characteristics directly.

// Below we check if both lights are on, and if so, we turn off the one that was turned on first.  The net effect is to have HomeSpan
// turn off the Night Light automatically if you turn on the Main Light, and vice versa.

// Note how you can use all the same methods, such as getVal() and setVal(), just as you would do within the update() or loop() methods
// of a defined Service. Caution: always use getVal(), not getNewVal(), which is only formally defined from within the Service update() method.

  if(mainLight->getVal() && nightLight->getVal()){            // if both lights are on, we will turn one of them off
  
    if(mainLight->timeVal()<nightLight->timeVal()){           // if main light was most recently turn on, turn off the night light
      LOG0("Automatically turning off Night Light\n");
      nightLight->setVal(0);
    }
    else {                                                    // else turn off the main light
      LOG0("Automatically turning off Main Light\n");
      mainLight->setVal(0);
    }
  }
  
}

//////////////////////////////////////
