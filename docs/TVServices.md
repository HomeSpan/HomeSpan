# Television Services and Characteristics

HomeSpan includes a number of undocumented Television Services and Characteristics that are not part of HAP-R2.  Though the UUID and specifications for each Television Service and Characteristic have been identified by the broader HomeKit community, it is only by trial-and-error that proper usage can be determined.  This page documents the results of experimenting with the different Television Services and Characteristics within HomeSpan using the Home App as of iOS 27.2.  This documentation should be considered reliable, but Apple can of course change the behavior of such Services and Characteristics within the Home App at any time and without notice.

### `Category::Television`

Use `Category::Television` as the category in `homeSpan.begin()` to specify a Television Accessory.  This causes the Home App to display a TV icon in the Accessory Tile.  However, this only seems to work for the first Accessory implemented.  If you create a device with multiple Television Accessories, or place a Television Accessory behind a Bridge Accessory, the icon for the TV Tile converts to a generic HomeKit symbol.

### `Service::Television()`

Use `Service::Television()` as the Service to create a Television Accessory Tile.  It support two primary Characteristics:

* `Characteristic::Active()` - this HAP-R2 standard Characteristic is used to turn the TV on or off.  It is a *required* Characteristic.

* `Characteristic::ConfiguredName()` - this is the name of the TV and is a *required* Characteristic.  The Home App seems to ignore the usual `Name()` Characteristic set under the `AccessoryInformation()` Service and instead uses only the `ConfiguredName()` Characteristic as the name for the Accessory Tile.

Based on the above, the following code snippet defines a simple TV Accessory with a basic on/off switch:

```C++
new Service::Television();
  new Characteristic::Active(0);                    // set power to OFF at start-up
  new Characteristic::ConfiguredName("Sony TV");    // set name of TV to "Sony TV"
```
More advanced control of a TV can enabled with these *optional* Characteristics:

* `Characteristic::RemoteKey()` - this write-only numerical Characteristic enables HomeSpan to read button presses from the Remote Control widget on an iPhone that can be found under the Control Center.  This widget is normally used to control Apple TVs, but it seems any Television Accessory created per above can also be operated from the Remote Control widget.  The layout of the widget (which cannot be modified) includes 4 arrows, a central select button, a play/pause button, a large "back" button, and an "info" button.  When a "key" is pressed, the Home App sends an update to `Characteristic::RemoteKey()` that can be read by HomeSpan using the usual `update()` method.  Values are as follows:
  
  * 4 = up arrow  
  * 5 = down arrow
  * 6 = left arrow
  * 7 = right arrow
  * 8 = center select button
  * 9 = back button
  * 11 = play/pause button
  * 15 = info button
  
* `Characteristic::PowerModeSelection()` - this write-only Characteristic causes the text "View TV Settings" to appear in the Home App under the Settings page for a TV Accessory.  When this text is pressed, the Home App sends an update with value=0 to `Characteristic::PowerModeSelection()` that can be read by HomeSpan using the usual `update()` method.

* `Characteristic::ActiveIdentifier()` - this numerical Characteristic is used to control the input source for the TV (e.g. HDMI-1, HDMI-2, Netflix, etc.).  It is only used when input sources are defined and linked using `Service::InputSource()` (see below), in which case it is a *required* Characteristic.

* `Characteristic::DisplayOrder()` - this TLV8 Characteristic is used to control the order in which linked Input Sources are displayed in the Home App
  * absent specifying the order with this Characteristic, the Home App will display the Input Sources in a random order within the selection section (under the power button), and in numerical order on the settings page of the Accessory based on the numeric Identifier for each Input Source
  * the format of the TLV8 object used by this Characteristic is a series of TLV8 "Identifier" records with TAG=1 and a VALUE set to the Identifer of a particular Input Source; the "Identifier" records should each be separated by an empty TLV8 record with TAG=0
  * example, the following code snippet sets the display order for three input sources with Identifiers 10, 20, and 30 to be 20, 30, and then 10:

```C++
TLV8 orderTLV;             // create an empty TLV8 object named "orderTLV"

orderTLV.add(1,20);        // TAG=1, VALUE=20 (the Identifier of the first Input Source to be displayed)
orderTLV.add(0);           // TAG=0  (empty record used as a separator)
orderTLV.add(1,30);        // TAG=1, VALUE=30 (the Identifier of the second Input Source to be displayed)
orderTLV.add(0);           // TAG=0  (empty record used as a separator)
orderTLV.add(1,10);        // TAG=1, VALUE=10 (the Identifier of the third Input Source to be displayed)

new Characteristic::DisplayOrder(orderTLV);    // instantiate the DisplayOrder Characteristic and set its value to the orderTLV object
```   

### `Service::InputSource()`

Use `Service::InputSource()` to create a new input source selection for the TV, such as HDMI-1, HDMI-2, Netflix, etc.  The use of `Service::InputSource()` is optional - it is perfectly okay to create a Television Service without the ability to select different Input Sources.  However, if used, each Input Source Service added should be defined in the *same* Accessory as the Television Service to which it applies, and ***must*** be linked to that Television Service using `addLink()`.  The Home App behaves unexpectedly if it finds any Input Source Services that are not linked to a Television Service.

Input Sources can appear in two places within the Home App.  The first is in the Input Source "Selector" that is shown below the On/Off power button when you open the controls for a TV (i.e. long-press the Accessory Tile).  This is how you change the Input Source for the TV.  The second place that Input Sources appear is on the Settings page for a TV Accessory.  This is where you can change the name of an Input Source, as well as choose whether to show or hide a particular Input Source in the Input Source Selector.

The overall idea is that your sketch should implement a TV Accessory containing a full list of all potential inputs, using names that match the labels on the TV, such as "HDMI 1", "Component 1", "HDMI 2", etc.  If your TV Remote has dedicated buttons for Netflix, HBO Max, Amazon Prime, etc. you can add these to the list as well. Once this generic list is created, you can then rename each Input Source directly from within the Home App whenever needed.  For example you might rename "HDMI 1" to "Comcast Cable", and "HDMI 2" to "Sony Blue-Ray".  If you have nothing connected to the "Component 1" Input Source, you can choose to hide it from the Input Source Selector.  This makes it easy to modify your TV Input Sources without ever having to change or update your HomeSpan sketch.

All of this is accomplished by using the following Characteristics:

* `Characteristic::ConfiguredName()` - similar to how it's used when applied to `Service::Television()`, this *required* Characteristic allows you set the default name for an Input Source

* `Characteristic::Identifier()` - this *required* numerical Characteristic sets an ID for each Input Source.  Any unsigned 32-bit number can be used as an ID, provided it is *unique* and not used by any other Input Source in the same TV Service.  When you use the Input Source Selector in the Home App to choose a particular Input Source, the `Characteristic::ActiveIdentifier()` from the `Television()` Service (see above) will be updated with a value that matches the ID corresponding to the chosen Input Source.  Within HomeSpan you simply use the `update()` method to determine when `Characteristic::ActiveIdentifer()` is updated, and, based on its value, which Input Source was chosen.

* `Characteristic::IsConfigured()` - this *required* Characteristic determines whether an Input Source is configured for use by the TV.  If `IsConfigured()` is set to 0, the Input Source will not appear in the Settings page nor as a choice in the Input Source Selector.  If `IsConfigured()` is set to 1, the Input Source will appear in the Settings page, and may or may not be shown as a choice in the Input Source Selector depending on the value of `Characteristic::CurrentVisibilityState()`, as described below.

* `Characteristic::CurrentVisibilityState()` - this *required* Characteristic determines whether an Input Source will appear as a choice in the Input Source Selector.  If `CurrentVisibilityState()` is set to 0, then provided that `IsConfigured()` is set to 1, the Input Source will be shown in the Input Source Selector.  If `CurrentVisibilityState()` is set to 1, or if `IsConfigured()` is set to 0, the Input Source will not be shown in the Input Source Selector.

* `Characteristic::TargetVisibilityState()` - if defined, this *optional* Characteristic creates a check-box next to the name of the Input Source on the Settings page allowing you to choose whether to show or hide the Input Source in the Input Source Selector.  Note that the `TargetVisibilityState()` and `CurrentVisibilityState()` Characteristics work in tandem much like any current-state/target-state pair.  Clicking the check-box next to the name of an Input Source causes the Home App to send an update request to HomeSpan, where a value of 0 ironically means the checkbox is *checked*, and 1 means it is *unchecked* (the reverse of what you might expect!).  If you read this update in HomeSpan you can then use `setVal()` to change the `CurrentVisibiltyState()` to match the `TargetVisibilityState()`.  Once the `CurrentVisibilityState()` is updated, the Home App will then update its list of Input Sources shown in the Input Source Selector accordingly.

### `Service::TelevisionSpeaker()`

This Service allows you to change the volume of a TV using the iPhone's physical volume control buttons when operating the TV via the iPhone's Remote Control widget (found in the iPhone Control Center).  Similar the Input Source Service above, the Television Speaker Service ***must*** be linked to a Television Service using `addLink()`.  The Television Speaker Service supports the following Characteristics:

* `Characteristic::VolumeControlType()` - this *required* read-only Characteristic is supposed to set the behavior of the volume control, but it seems to have no effect, except to cause problems if it is not defined!

* `Characteristic::VolumeSelector()` - this *required* write-only Characteristic is updated whenever the user is operating the TV via the iPhone's Remote Control widget and the physical volume control buttons are pressed.  The Home App sends a value of 0 when the up-volume button is pressed, and value of 1 when the down-volume button is pressed.  These values can be read the usual way by creating an `update()` method for a class that is derived from the `TelevisionSpeaker()` Service.

* `Characteristic::Mute()` - this *optional* Characteristic is updated whenever the user is operating the TV via the iPhone's Remote Control widget and presses the mute icon.  Each press causes the Home App to toggle between sending HomeSpan an updated value of `true` and `false`, though the mute icon does not appear to indicate its state.  These values can be read the usual way by creating an `update()` method for a class that is derived from the `TelevisionSpeaker()` Service.

* 
### Examples

* Please see [*File → Examples → HomeSpan → Other Examples → Television*](../examples/Other%20Examples/Television) for a complete worked example demonstrating the use of all the Services and Characteristics described above.
* For details on how to use TLV8 records with the DisplayOrder Characteristic, see [Tutorial Example 19 - TLV8 Characteristics](../examples/19-TLV8_Characteristics).

### Credits

Much thanks to @unreality for the PR to include Television codes and associated functionality!





---

[↩️](../README.md) Back to the Welcome page
