/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2021-2026 Gregg E. Berman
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
 
// HomeSpan Television Service Example

// Demonstrates how to use the Television(), InputSource(), and
// TelevisionSpeaker() Services supported by the Home App as of iOS 27.

#include "HomeSpan.h"

///////////////////////////////

struct TVSource : Service::InputSource {

  Characteristic::CurrentVisibilityState currentVis{currentVis.VISIBLE,true};         // Indicates whether or not a specific TVSource is visible as a choice in the Home App source selector for the TV
  Characteristic::TargetVisibilityState targetVis{targetVis.VISIBLE,true};            // Creates a checkbox on the Settings Panel for the TV allowing the user to set the visibility of each configured TVSource
  Characteristic::IsConfigured configured{true,true};                                 // Indicates whether a specific TVSource is configured and thus available at all in the Settings Panel for the TV

  Characteristic::ConfiguredName *sourceName;                                         // Name of the TVSource - can be changed at any time in Home App
  Characteristic::Identifier *sourceID;                                               // A fixed (static) Identifier Code for the TVSource

  TVSource(uint32_t id, const char *name) : Service::InputSource() {
    sourceID = new Characteristic::Identifier(id);
    sourceName = new Characteristic::ConfiguredName(name,true);
  }

  void loop() override {
    if(currentVis.getVal()!=targetVis.getVal())             // Set the TVSource visibility to match any changes in user-requested target visibility
      currentVis.setVal(targetVis.getVal());
  }
};

///////////////////////////////

struct TVSpeaker : Service::TelevisionSpeaker {

  Characteristic::VolumeSelector volume;                    // Applicable only from Remote Control Widget on iPhone
  Characteristic::Mute mute;                                // Applicable only from Remote Control Widget on iPhone

  TVSpeaker() : Service::TelevisionSpeaker() {
    new Characteristic::VolumeControlType;                  // Required, but meaningless Characteristic
  }

  boolean update() override {

    if(volume.updated()){
      LOG0("Volume key pressed: %s\n",volume.getNewVal()?"DOWN":"UP");
    }

    if(mute.updated()){
      LOG0("Mute key pressed: %s\n",mute.getNewVal()?"MUTE":"UN-MUTE");
    }

    return(true);
  }
};

///////////////////////////////

struct HomeSpanTV : Service::Television {

  Characteristic::Active power{0,true};                         // TV On/Off (set to Off at start-up)
  Characteristic::ActiveIdentifier selectedInput{3,true};       // Sets HDMI 3 on start-up
  Characteristic::RemoteKey remoteKeyPress;                     // Used to receive button presses from the Remote Control widget
  Characteristic::PowerModeSelection viewTVSettings;            // Adds "View TV Setting" option to Selection Screen

  HomeSpanTV(const char *name) : Service::Television() {
    LOG0("Configured HomeSpan TV: '%s'\n",name);
    new Characteristic::ConfiguredName(name);                   // REQUIRED for a TV - Home App uses ConfiguredName() and not the name of the Accessory for the Accessory Tile

    // For fun, immediately below we create two optional, user-defined CLI functions to view and
    // interact with the TVSource Characteristics from the Serial Monitor. See further below for details.

    new SpanUserCommand('s', "- show all Input Sources", listSources, this);
    new SpanUserCommand('t', "<source> - toggle enable/disable", toggleSource, this);
  }

  boolean update() override {

    if(power.updated()){
      LOG0("Set TV Power to: %s\n",power.getNewVal()?"ON":"OFF");
    }

    if(selectedInput.updated()){
      for(auto tvSource : getLinks<TVSource *>("InputSource")){                     // Loop over all Linked Services of type "InputSource" to find matching Identifier
        if(tvSource->sourceID->getVal()==selectedInput.getNewVal())
          LOG0("Set Input Source to '%s'\n",tvSource->sourceName->getString());
      }        
    }

    if(viewTVSettings.updated()){
      LOG0("Received request to \"View TV Settings\"\n");
    }
    
    if(remoteKeyPress.updated()){
      LOG0("Remote Control key pressed: ");
      switch(remoteKeyPress.getNewVal()){
        case remoteKeyPress.UP:
          LOG0("UP ARROW\n");
          break;
        case remoteKeyPress.DOWN:
          LOG0("DOWN ARROW\n");
          break;
        case remoteKeyPress.LEFT:
          LOG0("LEFT ARROW\n");
          break;
        case remoteKeyPress.RIGHT:
          LOG0("RIGHT ARROW\n");
          break;
        case remoteKeyPress.CENTER:
          LOG0("SELECT\n");
          break;
        case remoteKeyPress.BACK:
          LOG0("BACK\n");
          break;
        case remoteKeyPress.PLAY_PAUSE:
          LOG0("PLAY/PAUSE\n");
          break;
        case remoteKeyPress.INFO:
          LOG0("INFO\n");
          break;
        default:
          Serial.print("UNKNOWN KEY\n");
      }
    }

    return(true);
  }

  // Below are the two optional user-defined CLI functions we instantiated above.  The first, listSources,
  // prints to the Serial Monitor the name of each TVSource Linked to the TV; whether the TVSource is
  // configured for use; and if so, whether it is visible as a choice in the Home App source selector.
  // To use, type '@s' into the Serial Monitor.

  // Note that from within the Home App Settings Panel for TV, users can change the name and visibility of
  // each TVSource. However, the Home App does not provide a control for the user to set whether a TVSource
  // is configured.  If a TVSource has been configured (as initially set in this sketch), it shows up in the
  // Settings Panel; else it does not and is not accessible in the Home App.

  // To solve this shortcoming in the Home App, the second CLI function, toggleSource, provides a way to
  // toggle the configurability of each TVSource directly from the Serial Monitor.  To use, type '@t "source"'
  // into the Serial Monitor, where source is the name of the TVSource to toggle.  Name matches are case-insensitive
  // and the function trims all leading and trailing spaces.  Toggling the configurabilty of a TVSource cause it to
  // either show up in, or be removed from, the TV Settings Panel.

  static void listSources(const char *buf, void *arg){

    HomeSpanTV *tv = (HomeSpanTV *)arg;
    LOG0("\n");
    for(auto tvSource : tv->getLinks<TVSource *>("InputSource"))                     // Loop over all Linked Services of type InputSource()
      LOG0("Source=%-10s  Configured=%-3s    Visible=%-3s\n",tvSource->sourceName->getString(),
            tvSource->configured.getVal()?"YES":"NO",tvSource->configured.getVal()?(tvSource->currentVis.getVal()?"NO":"YES"):"N/A");
    LOG0("\n");
  }

  static void toggleSource(const char *buf, void *arg){

    HomeSpanTV *tv = (HomeSpanTV *)arg;

    String name = String(buf+1);
    name.trim();

    buf++;
    while(*buf==' ')   // strip out any leading spaces
      buf++;

    boolean found=false;
    for(auto tvSource : tv->getLinks<TVSource *>("InputSource")){                    // Loop over all Linked Services of type InputSource()
      if(!strcasecmp(name.c_str(),tvSource->sourceName->getString())){
        found=true;
        if(tvSource->configured.getVal()){
          LOG0("Source '%s' has been disabled\n",tvSource->sourceName->getString());
          tvSource->configured.setVal(false);
          tvSource->targetVis.setVal(1);
        } else {
          LOG0("Source '%s' has been enabled\n",tvSource->sourceName->getString());
          tvSource->configured.setVal(true);
        }
      }
    }
    if(!found)
      LOG0("Source '%s' not found\n",name.c_str());
  }

};

///////////////////////////////

void setup() {
  
  Serial.begin(115200);
 
  homeSpan.begin(Category::Television,"HomeSpan Television");

  SPAN_ACCESSORY("Test TV");                        // NOTE: Home App behavior unique to TVs - this name will be used ONLY during pairing, and NOT for the Accessory Tile

  (new HomeSpanTV("My TV"))                         // Define a Television Service - the name specified here is what the Home App will use for the Accessory Tile
    ->addLink(new TVSource(10,"HDMI-1"))            // Link in the TV Source Inputs
    ->addLink(new TVSource(20,"HDMI-2"))
    ->addLink(new TVSource(30,"HDMI-3"))
    ->addLink(new TVSource(100,"Amazon"))
    ->addLink(new TVSource(110,"Netflix"))
    ->addLink(new TVSource(120,"Hulu"))
    ->addLink(new TVSpeaker())                      // Link in the TV Speaker
    ;
      
}

///////////////////////////////

void loop() {
  homeSpan.poll();
}
