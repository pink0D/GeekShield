//
// Copyright (c) Dmitry Akulov. All rights reserved.
//
// Repository info:     https://github.com/pink0D/M5Bluepad
// Contact information: pink0D.github@gmail.com
//
// Licensed under the MIT license. See LICENSE file in the project root for details.
//


//
// IMPORTANT
// Before upload, set partition scheme to "Minimal SPIFFS (Large APPS with OTA)" 
//

#include <BluepadHub.h>

#include <web/WebConfig.h>
#include <web/ProfileManager.h>
#include <web/BluetoothSettings.h>
#include <web/MultiServoController.h>
#include <web/MouldKingController.h>

#include <NeoPixelStatusIndicator.h>
#include <MultiFunctionButton.h>
#include <MultiServoUnit.h>
#include <ServoPWM.h>

#include "geek_mk_files.h"

bluepadhub::NeoPixelStatusIndicator NeoPixelStatusIndicator;
bluepadhub::MultiFunctionButton MultiFunctionButton;

bluepadhub::web::WebConfig WebConfig;
bluepadhub::web::ProfileManager ProfileManager;
bluepadhub::web::BluetoothSettings BluetoothSettings;

bluepadhub::MultiServoUnit<6, bluepadhub::ServoPWM> ServoUnit;
bluepadhub::web::MultiServoController MultiServoController(ServoUnit, "GeekServo");

bluepadhub::web::MouldKingController MouldKingController("Mould King");

class : public bluepadhub::Profile {

  void setup() {

    NeoPixelStatusIndicator.setBrightness(20); 
    NeoPixelStatusIndicator.begin(26);  

    MultiFunctionButton.begin(27);      

    WebConfig.setDefaultHostname("mkgeek");
    WebConfig.setDefaultSSID("MKGEEK");
    WebConfig.webServer.addWebFiles(geek_mk_web_data);
    WebConfig.begin();

    BluetoothSettings.begin();

    MultiServoController.begin();

    MouldKingController.enableAdvancedChannels();
    //MouldKingController.enableMultiModule();
    MouldKingController.begin();

    // ProfileManager must be set up last so it loads configs for all other components
    ProfileManager.begin();

    // set up devices after their configs have been updated during profile loading

    int servo_pins [] = {32, 33, 25, 18, 19, 21};

    for (int i=0; i<ServoUnit.getServoCount(); i++) {
        ServoUnit.servo(i)->begin(servo_pins[i]);
    }
  };

  void processBluepadController(BluepadController* ctl) {   

    MultiServoController.processBluepadController(this, ctl);
    MouldKingController.processBluepadController(this, ctl);

    if (wasClicked(ctl->miscStart())) {
      WebConfig.startWiFi();
    }
  };

  void failsafe() {    
    MultiServoController.stop();
    MouldKingController.stop();
  };

  // empty method because MK::applyUpdates() is inside MouldKingController.processBluepadController
  void afterProcessBluepadController() override {
  };

} WebConfigProfile;


void setup() {
  BluepadHub.begin();
}

void loop() {
  BluepadHub.update();
}
