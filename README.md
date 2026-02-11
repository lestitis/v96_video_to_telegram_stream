inspired from 
https://github.com/jameszah/ESP32-CAM-Video-Telegram

Compiled with arduino 234 esp 3.30

  esp32CAM-Video-Telegram (work with other cam)
  
  1,9MB OTA min spiffs    /OTA in src repository
  
  use of avi.h from v11
  
  add streaming
  
  
  This program records an mjpeg avi video in the psram of a ESP32-CAM, and sends a jpeg and a avi video to Telegram.

  The is Arduino code, with standard setup for ESP32-CAM
  
    - Board ESP32 AI-thinker, freenoveCam (m5timerCam from esp32)
    
    - Partition Scheme Huge APP (1,9MB OTA min spiffs)
      
  and using a modified old version of:
  https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot
  
  for OTA in async modified line in src/ElegantOTA.h
  
  #define ELEGANTOTA_USE_ASYNC_WEBSERVER 0   to
  
  #define ELEGANTOTA_USE_ASYNC_WEBSERVER 1   //  1 for asyncwebserver

*******************************************************************/

   
