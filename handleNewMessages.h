void handleNewMessages(int numNewMessages) {
  //Serial.println("handleNewMessages");
  //Serial.println(String(numNewMessages));

  for (int i = 0; i < numNewMessages; i++) {

    // This line gets id of the person who sent the message .. it could be any telegram user
    // remove this line, and all messages get send to you

    // chat_id = String(bot.messages[i].chat_id);

    String text = bot.messages[i].text;
    Serial.printf("\nGot a message %s\n", text);

    String from_name = bot.messages[i].from_name;
    if (from_name == "") from_name = "Guest";

    String hi = "Got: ";
    hi += text;
    bot.sendMessage(chat_id, hi, "Markdown");
///    client.setHandshakeTimeout(120000);
    clientTCP.setHandshakeTimeout(120000);    
    if (text == "/flash") {
      flashState = !flashState;
      Serial.print(flashState);
      digitalWrite(FLASH_LED_PIN, flashState);
    
    }

    if (text.substring(1).toInt() >= 1 && text.substring(1).toInt() <= 1440) {
      TimePhoto_Minutes = text.substring(1).toInt();
      TimePhoto_lasttime = millis();
      do_eprom_write();
    }
    if (text == "/status") {
      String stat = "Device: " + devstr + "\nVer: " + String(vernum) + "\nRssi: " + String(WiFi.RSSI()) + "\nip: " +  WiFi.localIP().toString() + "\nPir Enabled: " + pir_enabled + "\nAvi Enabled: " + avi_enabled + "\nflash Enabled: " + flash_enabled + "\nTim Enabled: " + tim_enabled;
      stat = stat + "\nInterval: " + frame_interval;
      stat = stat + "\nTimer: " + TimePhoto_Minutes;
      stat = stat + "\nmax_pic: " + max_frames;
      stat = stat + "\nflip: " + flip;
      stat = stat + "\nmirror: " + mirror;

      bot.sendMessage(chat_id, stat, "");
    }

    if (text == "/reboot") {
      reboot_request = true;
    }

    if (text == "/reset") {
      reset_request = true;
    }

    if (text == "/flip") {
      sensor_t * s = esp_camera_sensor_get();
      flip=!flip;
      s->set_vflip(s, flip); 
      do_eprom_write();
      bot.sendMessage(chat_id, "flip = "+String(flip), "Markdown");
    }

        if (text == "/mirror") {
      sensor_t * s = esp_camera_sensor_get();
      mirror=!mirror;
      s->set_hmirror(s, mirror);  // 1 mirror   pour M5cam
      do_eprom_write();
      bot.sendMessage(chat_id, "mirror = "+String(mirror), "Markdown");
    }

    if (text == "/enpir") {
      pir_enabled = true;
      do_eprom_write();
    }

    if (text == "/dispir") {
      pir_enabled = false;
      do_eprom_write();
    }

    if (text == "/enavi") {
      avi_enabled = true;
      do_eprom_write();
    }

    if (text == "/disavi") {
      avi_enabled = false;
      do_eprom_write();
    }

    if (text == "/enflash") {
      flash_enabled = true;
    }

    if (text == "/disflash") {
      flash_enabled = false;
    }

    if (text == "/entim") {
      tim_enabled = true;
      TimePhoto_lasttime = millis();
      do_eprom_write();
    }

    if (text == "/distim") {
      tim_enabled = false;
      do_eprom_write();
    }

    if (text == "/fast") {
      max_frames = 300;
      frame_interval = 0;
      speed_up_factor = 0.5;
      pir_enabled = true;
      avi_enabled = true;
      do_eprom_write();
    }

    if (text == "/med") {
      max_frames = 300;
      frame_interval = 125;
      speed_up_factor = 1;
      pir_enabled = true;
      avi_enabled = true;
      do_eprom_write();
    }

    if (text == "/slow") {
      max_frames = 300;
      frame_interval = 500;
      speed_up_factor = 5;
      pir_enabled = true;
      avi_enabled = true;
      do_eprom_write();
    }

    if (text == "/vslow") {
      max_frames = 300;
      frame_interval = 2000;
      speed_up_factor = 20;
      pir_enabled = true;
      avi_enabled = true;
      do_eprom_write();
    }

    for (int j = 0; j < 4; j++) {
      camera_fb_t * newfb = esp_camera_fb_get();
      if (!newfb) {
        Serial.println("Camera Capture Failed");
      } else {
        //Serial.print("Pic, len="); Serial.print(newfb->len);
        //Serial.printf(", new fb %X\n", (long)newfb->buf);
        esp_camera_fb_return(newfb);
        delay(10);
      }
    }
   
    if ( text == "/photo" ) {    ////|| text == "/caption" ) {
 
         xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 1);
      //xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 0);  //v8.5

    if ( the_camera_loop_task == NULL ) {
      //vTaskDelete( xHandle );
        Serial.printf("do_the_steaming_task failed to start! %d\n", the_camera_loop_task);
      }
        //photo envoyer par picture ready de camera loop
        }
  
      if (text == "/caption") {
        Serial.println("\n>>>>> Sending with a caption, bytes=  " + String(fb_length));
      // record the video
      bot.longPoll =  0;

      xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 1);
      //xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 0);  //v8.5

      if ( the_camera_loop_task == NULL ) {
        //vTaskDelete( xHandle );
        Serial.printf("do_the_steaming_task failed to start! %d\n", the_camera_loop_task);
      }
 
      }
      

    if (text == "/vga" ) {
      fb = NULL;
      //sensor_t * s = esp_camera_sensor_get();
      //s->set_framesize(s, FRAMESIZE_VGA);

      Serial.println("\n\n\nSending VGA");

      // Take Picture with Camera
      fb = esp_camera_fb_get();
      if (!fb) {
        Serial.println("Camera capture failed");
        bot.sendMessage(chat_id, "Camera capture failed", "");
        return;
      }

      currentByte = 0;
      fb_length = fb->len;
      fb_buffer = fb->buf;

      Serial.println("\n>>>>> Sending as 512 byte blocks, with jzdelay of 0, bytes=  " + String(fb_length));

      bot.sendPhotoByBinary(chat_id, "image/jpeg", fb_length,
                            isMoreDataAvailable, getNextByte,
                            nullptr, nullptr);

      esp_camera_fb_return(fb);
    }

    if (text == "/clip") {
      // record the video
      bot.longPoll =  0;

      xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 1);
      //xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 0);  //v8.5

      if ( the_camera_loop_task == NULL ) {
        //vTaskDelete( xHandle );
        Serial.printf("do_the_steaming_task failed to start! %d\n", the_camera_loop_task);
      }
    }

if (text == "/f150"){
  max_frames=150;
  do_eprom_write();
  Serial.print(max_frames);
}

if (text == "/f200"){
  max_frames=200;
  do_eprom_write();
  Serial.print(max_frames);  
}

if (text == "/f250"){
  max_frames=250;
  do_eprom_write();
  Serial.print(max_frames);  
}

    if (text == "/start") {
      String welcome = "ESP32Cam Telegram BOT\n\n";
      welcome += "/photo: take a photo\n";
      welcome += "/flash: toggle flash LED\n";
      welcome += "/caption: photo with caption\n";
      welcome += "/clip: short video clip\n";
      welcome += "\n Configure the clip\n";
      welcome += "/enpir: enable pir\n";
      welcome += "/dispir: disable pir\n";
      welcome += "/enavi: enable avi\n";
      welcome += "/disavi: disable avi\n";
      welcome += "/enflash: enable flash\n"; 
      welcome += "/disflash: disable flash\n"; 
      welcome += "\n/entim: enable timed photo\n";
      welcome += "/distim: disable timed photo\n";
      welcome += "/10: 1..10..1440 minutes timed photos\n";
      welcome += "\n/fast: 25 fps - play .5x speed\n";
      welcome += "/med: 8  fps - play 1x speed\n";
      welcome += "/slow: 2  fps - play 5x speed\n";
      welcome += "/vslow: .5  fps - play 20x speed\n";
      welcome += "/f150..f200..f250 max frames\n\n";
      welcome += "/mirror: mirror image\n";
      welcome += "/flip: flip image\n";
      welcome += "\n/status: setting\n";
      welcome += "/reset: reset wifi params\n";
      welcome += "/reboot: reboot\n";
      bot.sendMessage(chat_id, welcome, "Markdown");
    }
 
  }
}             ///for
