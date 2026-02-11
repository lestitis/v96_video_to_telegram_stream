
void saveParamCallback() {
  if (wm.server->hasArg("DevName")) {
    String sDevName  = wm.server->arg("DevName");
    devstr = sDevName;
    Serial.println(sDevName);
  }

  if (wm.server->hasArg("chat_id")) {
    String schat_id  = wm.server->arg("chat_id");
    Serial.println(schat_id);
    chat_id = schat_id;
  }
  if (wm.server->hasArg("BOTtoken")) {
    String sBOTtoken  = wm.server->arg("BOTtoken");
    Serial.println(sBOTtoken);
    BOTtoken = sBOTtoken;
    bot.updateToken(BOTtoken);

  }
  if (wm.server->hasArg("phdcam")) {
    String shdcam  = wm.server->arg("phdcam");
    Serial.println(shdcam);
    if (shdcam == "yes") {
      hdcam = true;
      Serial.println("hdcam is yes");
    } else {
      hdcam = false;
      Serial.println("hdcam is not");
    }
  } else {
      hdcam = false;
      Serial.println("no hdcam");
  }
  /* //do this in telegram, rather than wifiman
    if (wm.server->hasArg("CheckAvi")) {
    String sCheckAvi  = wm.server->arg("CheckAvi");
    Serial.println(sCheckAvi);
    if (sCheckAvi == "yes") {
      avi_enabled = true;
    }
    }
    if (wm.server->hasArg("CheckPir")) {
    String sCheckPir  = wm.server->arg("CheckPir");
    Serial.println(sCheckPir);
    if (sCheckPir == "yes") {
      pir_enabled = true;
    }
    }
    if (wm.server->hasArg("CheckTim")) {
    String sCheckTim  = wm.server->arg("CheckTim");
    Serial.println(sCheckTim);
    if (sCheckTim == "yes") {
      tim_enabled = true;
    }
    }
    if (wm.server->hasArg("avispped")) {
    String avispeed  = wm.server->arg("avispeed");
    Serial.println(avispeed);
    int int_avispeed = avispeed.toInt();
    if (int_avispeed == 0) {
      max_frames = 300;
      frame_interval = 0;
      speed_up_factor = 0.5;
    } else {
      max_frames = 300;
      frame_interval = int_avispeed;
      speed_up_factor = int_avispeed / 100;
    }
    }
  */

  
  do_eprom_write();

}
