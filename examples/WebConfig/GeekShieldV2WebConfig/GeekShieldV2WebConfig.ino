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

#include <GeekShield.h>

#include <web/WebConfig.h>
#include <web/ProfileManager.h>
#include <web/BluetoothSettings.h>
#include <web/MultiMotorController.h>
#include <web/MultiServoController.h>

#include "geekshield_files.h"

bluepadhub::web::WebConfig WebConfig;
bluepadhub::web::ProfileManager ProfileManager;
bluepadhub::web::BluetoothSettings BluetoothSettings;

class : public bluepadhub::web::MultiMotorController {
  using bluepadhub::web::MultiMotorController::MultiMotorController;

  void setChannelDefaults(int channel, bluepadhub::web::GenericChannel *settings) override {
    settings->minPower = 25;
  }; 

} MultiMotorController("PF");

bluepadhub::web::MultiServoController MultiServoController("GeekServo");


class : public GeekShieldV2 {

  void setup() {

    WebConfig.setDefaultHostname("geekshield");
    WebConfig.setDefaultSSID("GEEKSHIELD");
    WebConfig.webServer.addWebFiles(geekshield_web_data);
    WebConfig.begin();

    BluetoothSettings.begin();

    MultiMotorController.setUnit(this);
    MultiMotorController.begin();

    MultiServoController.setUnit(this);
    MultiServoController.begin();

    // ProfileManager must be set up last so it loads configs for all other components
    ProfileManager.begin();
  };

  void processBluepadController(BluepadController* ctl) {   

    MultiMotorController.processBluepadController(this, ctl);
    MultiServoController.processBluepadController(this, ctl);

    if (wasClicked(ctl->miscStart())) {
      WebConfig.startWiFi();
    }
  };

  void failsafe() {    
    MultiMotorController.stop();
    MultiServoController.stop();
  };

} WebConfigProfile;


void setup() {
  BluepadHub.begin();
}

void loop() {
  BluepadHub.update();
}
