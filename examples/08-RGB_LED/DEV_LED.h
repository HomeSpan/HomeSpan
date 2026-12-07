
////////////////////////////////////
//   DEVICE-SPECIFIC LED SERVICES //
////////////////////////////////////

struct DEV_LED : Service::LightBulb {               // ON/OFF LED

  int ledPin;                                       // pin number defined for this LED
  SpanCharacteristic *power;                        // reference to the On Characteristic
  
  DEV_LED(int ledPin) : Service::LightBulb(){       // constructor() method

    power=new Characteristic::On();                 
    this->ledPin=ledPin;                            
    pinMode(ledPin,OUTPUT);                         
    
    LOG0("Configuring On/Off LED: Pin=");       // initialization message
    LOG0(ledPin);
    LOG0("\n");

  } // end constructor

  boolean update() override {                   // update() method

    LOG1("Updating On/Off LED on pin=");
    LOG1(ledPin);
    LOG1(":  Current Power=");
    LOG1(power->getVal()?"ON":"OFF");
    LOG1("  |  New Power=");
    LOG1(power->getNewVal()?"ON":"OFF");
    LOG1("\n");

    digitalWrite(ledPin,power->getNewVal());      
   
    return(true);                               // return true
  
  } // update
};
      
//////////////////////////////////

struct DEV_DimmableLED : Service::LightBulb {       // Dimmable LED

  LedPin *ledPin;                                   // reference to Led Pin
  SpanCharacteristic *power;                        // reference to the On Characteristic
  SpanCharacteristic *level;                        // reference to the Brightness Characteristic
  
  DEV_DimmableLED(int pin) : Service::LightBulb(){       // constructor() method

    power=new Characteristic::On();     
                
    level=new Characteristic::Brightness(50);       // Brightness Characteristic with an initial value of 50%
    level->setRange(0,100,10);                      // sets the range of the Brightness to be from a min of 0%, to a max of 100%, in steps of 10%

    LOG0("Configuring Dimmable LED: Pin=%d\n",pin);    // initialization message

    this->ledPin=new LedPin(pin);                   // configures a PWM LED for output to the specified pin
    
  } // end constructor

  boolean update() override {                       // update() method

    LOG1("Updating Dimmable LED on pin=%d  Current Power=%s  Current Brightness=%d%%  |",ledPin->getPin(),power->getVal()?"ON":"OFF",level->getVal());
  
    if(power->updated())
      LOG1("  New Power=%s",power->getNewVal()?"ON":"OFF");

    if(level->updated())
      LOG1("  New Brightness=%d%%",level->getNewVal()); 

    LOG1("\n");
    
    ledPin->set(power->getNewVal()*level->getNewVal());    
   
    return(true);                               // return true
  
  } // update
};
      
//////////////////////////////////

// BELOW IS THE NEW DEV_RgbLED() Service that controls a common-cathode RGB LED

struct DEV_RgbLED : Service::LightBulb {       // RGB LED (Command Cathode)

  LedPin *redPin, *greenPin, *bluePin;
  
  SpanCharacteristic *power;                   // reference to the On Characteristic
  SpanCharacteristic *H;                       // reference to the Hue Characteristic
  SpanCharacteristic *S;                       // reference to the Saturation Characteristic
  SpanCharacteristic *V;                       // reference to the Brightness Characteristic
  
  DEV_RgbLED(int red_pin, int green_pin, int blue_pin) : Service::LightBulb(){       // constructor() method

    power=new Characteristic::On();                    
    H=new Characteristic::Hue(0);              // instantiate the Hue Characteristic with an initial value of 0 out of 360
    S=new Characteristic::Saturation(0);       // instantiate the Saturation Characteristic with an initial value of 0%
    V=new Characteristic::Brightness(100);     // instantiate the Brightness Characteristic with an initial value of 100%
    
    this->redPin=new LedPin(red_pin);          // configures a PWM LED for output to the RED pin
    this->greenPin=new LedPin(green_pin);      // configures a PWM LED for output to the GREEN pin
    this->bluePin=new LedPin(blue_pin);        // configures a PWM LED for output to the BLUE pin
 
    LOG0("Configuring RGB LED: Pins=(%d,%d,%d)\n",redPin->getPin(),greenPin->getPin(),bluePin->getPin());
    
  } // end constructor

  boolean update() override {                  // update() method

    boolean p;
    float v, h, s, r, g, b;

    h=H->getVal<float>();                      // get and store all current values.  Note the use of the <float> template to properly read the values
    s=S->getVal<float>();
    v=V->getVal<float>();                      // though H and S are defined as FLOAT in HAP, V (which is brightness) is defined as INT, but will be re-cast appropriately
    p=power->getVal();

    LOG1("Updating RGB LED: Pins=(%d,%d,%d): ",redPin->getPin(),greenPin->getPin(),bluePin->getPin());

    if(power->updated()){
      p=power->getNewVal();
      LOG1("Power=%s->%s, ", power->getVal()?"ON":"OFF", p?"ON":"OFF");
    } else {
      LOG1("Power=%s, ",p?"ON":"OFF");
    }
      
    if(H->updated()){
      h=H->getNewVal<float>();
      LOG1("H=%.0f->%.0f, ",H->getVal<float>(),h);
    } else {
      LOG1("H=%.0f, ",h);
    }

    if(S->updated()){
      s=S->getNewVal<float>();
      LOG1("S=%.0f->%.0f, ",S->getVal<float>(),s);
    } else {
      LOG1("S=%.0f, ",s);
    }

    if(V->updated()){
      v=V->getNewVal<float>();
      LOG1("V=%.0f->%.0f  ",V->getVal<float>(),v);
    } else {
      LOG1("V=%.0f  ",v);
    }

    // Here we call a static function of LedPin that converts HSV to RGB.
    // Parameters must all be floats in range of H[0,360], S[0,1], and V[0,1]
    // R, G, B, returned [0,1] range as well

    LedPin::HSVtoRGB(h,s/100.0,v/100.0,&r,&g,&b);   // since HomeKit provides S and V in percent, scale down by 100

    int R, G, B;

    R=p*r*100;                                      // since LedPin uses percent, scale back up by 100, and multiple by status of power (either 0 or 1)
    G=p*g*100;
    B=p*b*100;

    LOG1("RGB=(%d,%d,%d)\n",R,G,B);

    redPin->set(R);                      // update each ledPin with new values
    greenPin->set(G);    
    bluePin->set(B);    
      
    return(true);                               // return true
  
  } // update
};
      
//////////////////////////////////
