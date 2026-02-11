/*******************************************************************
Compilé avec arduino 234 esp 2.17
  M5-CAM-Video-Telegram
  M5Stack-timer-cam
  3MB no OTA
  This program records an mjpeg avi video in the psram of a ESP32-CAM, and sends a jpeg and a avi video to Telegram.

  https://github.com/jameszah/ESP32-CAM-Video-Telegram is licensed under the
    GNU General Public License v3.0

  by James Zahary  June 1, 2020
  jamzah.plc@gmail.com


  The is Arduino code, with standard setup for ESP32-CAM
    - Board ESP32 Wrover Module
    - Partition Scheme Huge APP (3MB No OTA)
    - or with AI Thinker ESP32-CAM

 
  Based on these two:

  https://github.com/jameszah/ESP32-CAM-Video-Recorder-junior
  https://github.com/jameszah/ESP32-CAM-Video-Recorder

  and using a modified old version of:
  https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot


*******************************************************************/


/*******************************************************************
  -  original opening from Brian Lough telegram bot demo

   A Telegram bot for taking a photo with an ESP32Cam

   Parts used:
   ESP32-CAM module* - http://s.click.aliexpress.com/e/bnXR1eYs

    = Affiliate Links

   Note:
   - Make sure that you have either selected ESP32 Wrover Module,
           or another board which has PSRAM enabled
   - Choose "Huge App" partion scheme

   Some of the camera code comes from Rui Santos:
   https://randomnerdtutorials.com/esp32-cam-take-photo-save-microsd-card/

   Written by Brian Lough
    YouTube: https://www.youtube.com/brianlough
    Tindie: https://www.tindie.com/stores/brianlough/
    Twitter: https://twitter.com/witnessmenow

    Aug 7, 2020 - jz
    Mods to library and example to demonstrate
     - bugfix with missing println statement
     - method to send big and small jpegs
     - sending a caption with a pictire

    Mar 26, 2021 - jz
    Mods for esp32 version 1.05
    See line 250 of UniversalTelegramBot.cpp in the current github software
    https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot/issues/235#issue-842397567
    See https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot/blob/65e6f826cbab242366d69f00cebc25cdd1e81305/src/UniversalTelegramBot.cpp#L250


*******************************************************************/

// ----------------------------
// Standard Libraries - Already Installed if you have ESP32 set up
// ----------------------------
#include <arduino.h>

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <WiFiManager.h>
WiFiManager wm;
#include "esp_camera.h"

 // ----------------------------
// Additional Libraries - each one of these will need to be installed.
// ----------------------------

//#include <UniversalTelegramBot.h>
#include "UniversalTelegramBot.h"  // use local library which is a modified copy of an old version
// Library for interacting with the Telegram API
// Search for "Telegegram" in the Library manager and install
// The universal Telegram library
// https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot

#include <ArduinoJson.h>
// Library used for parsing Json from the API responses
// Search for "Arduino Json" in the Arduino Library manager
// https://github.com/bblanchon/ArduinoJson
  #include <WiFiClient.h>
  #include <WebServer.h>

//#include <ESPAsyncWebServer.h>; //ajout pour /capture et / clip et ota
#include <ElegantOTA.h>

//AsyncWebServer server(80);      //ajout pour /capture et / clip et ota
WebServer server(80);


static const char vernum[] = "cam-teleg 9.6";
String devstr = "ESPCamv96";
int max_frames = 200;
framesize_t configframesize = FRAMESIZE_VGA;  // FRAMESIZE_ + QVGA|CIF|VGA|SVGA|XGA|SXGA|UXGA
int frame_interval = 0;                       // 0 = record at full speed, 100 = 100 ms delay between frames
float speed_up_factor = 0.5;                  // 1 = play at realtime, 0.5 = slow motion, 10 = speedup 10x
int framesize = FRAMESIZE_VGA;                //FRAMESIZE_HD;
int quality = 10;
int qualityconfig = 5;
char def_BOTtoken[50];
char def_timezone[50];
char def_chat_id[50];
char def_hdcam[4];

// Initialize Wifi connection to the router and Telegram BOT
/*
  char ssid[] = "yourssid";     // your network SSID (name)
  char password[] = "yourssidpassword"; // your network key
  // https://sites.google.com/a/usapiens.com/opnode/time-zones  -- find your timezone here
  String timezone = "GMT0BST,M3.5.0/01,M10.5.0/02";

  // you can enter your home chat_id, so the device can send you a reboot message, otherwise it responds to the chat_id talking to telegram

  String chat_id = "1234567890";
  #define BOTtoken "XXXXXXXXX:XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"  // your Bot Token (Get from Botfather)
*/
char ssid[] = "titi";          // your network SSID (name)
char password[] = "marcello";  // your network key
// https://sites.google.com/a/usapiens.com/opnode/time-zones  -- find your timezone here
String timezone = "CET-1CEST-2,M3.5.0/02,M10.5.0/03";  //"GMT0BST,M3.5.0/01,M10.5.0/02";

// you can enter your home chat_id, so the device can send you a reboot message, otherwise it responds to the chat_id talking to telegram

//String chat_id = "1234567890";
String chat_id;
//#define BOTtoken "XXXXXXXXX:XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"  // your Bot Token (Get from Botfather)
String BOTtoken;

int MagicNumber = 11;  //12;

// see here for information about getting free telegram credentials
// https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot
// https://randomnerdtutorials.com/telegram-esp32-motion-detection-arduino/

bool reboot_request = false;
bool reset_request = false;
int counter = 0;
bool flip = true;
bool mirror = false;

#define CAMERA_MODEL_AI_THINKER
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

/*
// defined(CAMERA_MODEL_M5Cam_PSRAM)
#define PWDN_GPIO_NUM -1
#define RESET_GPIO_NUM 15
#define XCLK_GPIO_NUM 27
#define SIOD_GPIO_NUM 22  //25
#define SIOC_GPIO_NUM 23
#define Y9_GPIO_NUM 19
#define Y8_GPIO_NUM 36
#define Y7_GPIO_NUM 18
#define Y6_GPIO_NUM 39
#define Y5_GPIO_NUM 5
#define Y4_GPIO_NUM 34
#define Y3_GPIO_NUM 35
#define Y2_GPIO_NUM 32
#define VSYNC_GPIO_NUM 25  //22
#define HREF_GPIO_NUM 26
#define PCLK_GPIO_NUM 21
*/
/*
///(CAMERA_MODEL_WROVER_KIT)
#define PWDN_GPIO_NUM    -1
#define RESET_GPIO_NUM   -1
#define XCLK_GPIO_NUM    21
#define SIOD_GPIO_NUM    26
#define SIOC_GPIO_NUM    27

#define Y9_GPIO_NUM      35
#define Y8_GPIO_NUM      34
#define Y7_GPIO_NUM      39
#define Y6_GPIO_NUM      36
#define Y5_GPIO_NUM      19
#define Y4_GPIO_NUM      18
#define Y3_GPIO_NUM       5
#define Y2_GPIO_NUM       4
#define VSYNC_GPIO_NUM   25
#define HREF_GPIO_NUM    23
#define PCLK_GPIO_NUM    22
*/
/*
//M5timer    M5Stack-Timer-CAM
#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM 15
#define XCLK_GPIO_NUM  27
#define SIOD_GPIO_NUM  25
#define SIOC_GPIO_NUM  23

#define Y9_GPIO_NUM    19
#define Y8_GPIO_NUM    36
#define Y7_GPIO_NUM    18
#define Y6_GPIO_NUM    39
#define Y5_GPIO_NUM    5
#define Y4_GPIO_NUM    34
#define Y3_GPIO_NUM    35
#define Y2_GPIO_NUM    32
#define VSYNC_GPIO_NUM 22
#define HREF_GPIO_NUM  26
#define PCLK_GPIO_NUM  21
*/

#include "esp_system.h"

bool setupCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  //init with high specs to pre-allocate larger buffers
  if (psramFound()) {
    config.frame_size = configframesize;
    config.jpeg_quality = qualityconfig;
    config.fb_count = 4;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  static char* memtmp = (char*)malloc(32 * 1024);
  static char* memtmp2 = (char*)malloc(32 * 1024);  //32767

  // camera init
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return false;
  }
  free(memtmp2);
  memtmp2 = NULL;
  free(memtmp);
  memtmp = NULL;
  
  sensor_t* s = esp_camera_sensor_get();
  s->set_vflip(s, flip);    // 1 flip it back   pour M5cam
  s->set_hmirror(s, mirror);  // 1 mirror   pour M5cam
  //  drop down frame size for higher initial frame rate

  s->set_framesize(s, (framesize_t)framesize);
  s->set_quality(s, quality);
  delay(200);
  return true;
}

#define FLASH_LED_PIN 4  //2   4 pour esp32-cam aithinker

///Secure client;     // si bot
///UniversalTelegramBot bot(BOTtoken, client);       //////////// si bot
WiFiClientSecure clientTCP;                     //client;    post
UniversalTelegramBot bot(BOTtoken, clientTCP);  //client);       //////////// post

int Bot_mtbs = 5000;      //mean time between scan messages
long Bot_lasttime;        //last time messages' scan has been done
long TimePhoto_lasttime;  // last time we sent a timed photo
int TimePhoto_Minutes;    // 2 minutes between photos

bool flashState = LOW;

camera_fb_t* fb = NULL;
camera_fb_t* vid_fb = NULL;

TaskHandle_t the_camera_loop_task;
void the_camera_loop(void* pvParameter);
static void IRAM_ATTR PIR_ISR(void* arg);

bool video_ready = false;
bool picture_ready = false;
bool active_interupt = false;
bool pir_enabled = false;
bool avi_enabled = false;
bool tim_enabled = false;
bool hdcam = true;
bool flash_enabled = false;

int avi_buf_size = 0;
int idx_buf_size = 0;

bool isMoreDataAvailable();

////////////////////////////////  send photo as 512 byte blocks or jzblocksize
int currentByte;
uint8_t* fb_buffer;
size_t fb_length;

bool isMoreDataAvailable() {
  return (fb_length - currentByte);
}

uint8_t getNextByte() {
  currentByte++;
  return (fb_buffer[currentByte - 1]);
}

////////////////////////////////  send avi as 512 byte blocks or jzblocksize
int avi_ptr;
uint8_t* avi_buf;
size_t avi_len;

bool avi_more() {
  return (avi_len - avi_ptr);
}

uint8_t avi_next() {
  avi_ptr++;
  return (avi_buf[avi_ptr - 1]);
}

bool dataAvailable = false;


///////////////////////////////
/// declaration pour avi.h
uint8_t * psram_avi_buf = NULL;
uint8_t * psram_idx_buf = NULL;
uint8_t * psram_avi_ptr = 0;
uint8_t * psram_idx_ptr = 0;
char strftime_buf[64];
void start_avi() ;
void the_camera_loop (void* pvParameter) ;
void another_save_avi(camera_fb_t * fb ) ;
void end_avi() ;
/////////////////////////////////////////
#include "eprom_funct.h"

#include "send.h"               /////
#include "handleNewMessages.h"  ///////
#include "save_Par.h"

#include "avi.h"

String help_page = "";
#include "pages.h"      //pour l'exemple avec page.h

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// setup some interupts during reboot
//  int read13 = digitalRead(13); -- pir for video
int PIRpin = 13;

static void setupinterrupts() {
  pinMode(PIRpin, INPUT_PULLDOWN);  //INPUT_PULLDOWN);
  Serial.print("Setup PIRpin = ");
  for (int i = 0; i < 5; i++) {
    Serial.print(digitalRead(PIRpin));
    Serial.print(", ");
  }
  Serial.println(" ");

  esp_err_t err = gpio_isr_handler_add((gpio_num_t)PIRpin, &PIR_ISR, NULL);

  if (err != ESP_OK) Serial.printf("gpio_isr_handler_add failed (%x)", err);
  gpio_set_intr_type((gpio_num_t)PIRpin, GPIO_INTR_POSEDGE);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//
//  PIR_ISR - interupt handler for PIR  - starts or extends a video
//
static void IRAM_ATTR PIR_ISR(void* arg) {

  int PIRstatus = digitalRead(PIRpin) + digitalRead(PIRpin) + digitalRead(PIRpin);
  if (PIRstatus == 3) {
    //Serial.print("PIR Interupt>> "); Serial.println(PIRstatus);
    if (!active_interupt && pir_enabled) {
      bot.longPoll = 0;
      ++counter;
      camera_fb_t* fb = NULL;
      camera_fb_t* vid_fb = NULL;
      active_interupt = true;

      fb = esp_camera_fb_get();
      if (!fb) {
        Serial.println("Camera capture failed");
        return;  // ESP_FAIL;
      }
      esp_camera_fb_return(fb);
      fb = esp_camera_fb_get();
      if (!fb) {
        Serial.println("Camera capture failed");
        return;  // ESP_FAIL;
      }
      esp_camera_fb_return(fb);

         //Serial.print("PIR Interupt ... start recording ... ");
      xTaskCreatePinnedToCore(the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 1);
      //xTaskCreatePinnedToCore( the_camera_loop, "the_camera_loop", 10000, NULL, 1, &the_camera_loop_task, 0);  //v8.5

      if (the_camera_loop_task == NULL) {
        Serial.printf("do_the_steaming_task failed to start! %d\n", the_camera_loop_task);
      }
    }
  }
}

// les lignes wifi ici
#include "esp_wifi.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <ESPmDNS.h>

#include "init_wifi.h"

//////////////////////////////////////////////////////////////////////////////////////

void setup() {
  Serial.begin(115200);
  Serial.println("---------------------------------");
  Serial.printf("ESP32-CAM Video-Telegram %s\n", vernum);
  Serial.println("---------------------------------");

  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, flashState);  //defaults to low

  pinMode(12, INPUT_PULLUP);  // pull this down to stop recording

  int avail_psram = ESP.getFreePsram();
  Serial.print("PSRAM size to store the video ");
  Serial.println(avail_psram);

  bool wifi_status = init_wifi();

  idx_buf_size = max_frames * 10 + 20;

  if (hdcam) {
    avi_buf_size = avail_psram - 900 * 1024;  //900 for hd, 500 for vga
    configframesize = FRAMESIZE_HD;           // FRAMESIZE_ + QVGA|CIF|VGA|SVGA|XGA|SXGA|UXGA
    framesize = FRAMESIZE_HD;                 //FRAMESIZE_HD;
    Serial.println("Camera to HD ");
  } else {
    configframesize = FRAMESIZE_VGA;          // FRAMESIZE_ + QVGA|CIF|VGA|SVGA|XGA|SXGA|UXGA
    framesize = FRAMESIZE_VGA;                //FRAMESIZE_HD;
    avi_buf_size = avail_psram - 500 * 1024;  //900 for hd, 500 for vga
    Serial.println("Camera to VGA ");
  }

  Serial.print("try to allocate ");
  Serial.println(avi_buf_size);

  psram_avi_buf = (uint8_t*)ps_malloc(avi_buf_size);
  if (psram_avi_buf == 0) Serial.printf("psram_avi allocation failed\n");
  psram_idx_buf = (uint8_t*)ps_malloc(idx_buf_size);  // save file in psram
  if (psram_idx_buf == 0) Serial.printf("psram_idx allocation failed\n");

  if (!setupCamera()) {
    Serial.println("Camera Setup Failed!");
    while (true) {
      delay(100);
    }
  }

  for (int j = 0; j < 7; j++) {
    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera Capture Failed");
    } else {
      Serial.print("Pic, len=");
      Serial.print(fb->len);
      Serial.printf(", new fb %X\n", (long)fb->buf);
      esp_camera_fb_return(fb);
      delay(50);
    }
  }

  // Make the bot wait for a new message for up to 60seconds
  //bot.longPoll = 60;
  bot.longPoll = 5;

  ///  client.setInsecure();     
  clientTCP.setInsecure();  
  setupinterrupts();

  Serial.print("Sending a message to: ");
  Serial.print(chat_id);
  Serial.print(" at ");
  Serial.println(BOTtoken);

  String stat = "Booted\nDevice: " + devstr +" at\n " + WiFi.localIP().toString()+ "\nVer: " + String(vernum) + "\n\nElegantOTA\n" + devstr + ".local/update \n\n /start";
  Serial.println(stat);

  if (bot.sendMessage(chat_id, stat, "")) {
    Serial.println("Initial send worked!");
  } else {
    Serial.println("Initial send failed, reseting WiFi Parameters");
    reset_request = true;
  }
 
    server.on("/help", HTTP_GET, []() {
    server.send(200, "text/html", Help_page);    // affichage d'une page PROGMEM voir page.h (test de syntax)
    });

   ElegantOTA.begin(&server);    // Start ElegantOTA

  server.begin();
}

int loopcount = 0;

/////////////////////////////////////////////////
void loop() {
  server.handleClient();
  ElegantOTA.loop();
  
  loopcount++;

  ///  client.setHandshakeTimeout(120000); // si bot   workaround for esp32-arduino 2.02 bug https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot/issues/270#issuecomment-1003795884
  clientTCP.setHandshakeTimeout(120000);  // post
  if (reboot_request) {
    String stat = "Rebooting on request\nDevice: " + devstr + "\nVer: " + String(vernum) + "\nRssi: " + String(WiFi.RSSI()) + "\nip: " + WiFi.localIP().toString();
    bot.sendMessage(chat_id, stat, "");
    delay(10000);
    ESP.restart();
  }

  if (reset_request) {
    wm.resetSettings();
    reset_request = false;
  }

  if (picture_ready) {
    picture_ready = false;
    send_the_picture();  //bot
      }

  if (video_ready) {
    video_ready = false;
    send_the_video();  //bot
      }

  if (millis() > Bot_lasttime + Bot_mtbs) {

    if (WiFi.status() != WL_CONNECTED) {      // test si connection wifi
      Serial.println("***** WiFi reconnect *****");
      WiFi.reconnect();
      delay(5000);
      if (WiFi.status() != WL_CONNECTED) {
        Serial.println("***** WiFi rerestart *****");
        init_wifi();
      }
    }

    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages) {
      //Serial.println("got response");
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    Bot_lasttime = millis();
  }

  if (millis() > (TimePhoto_lasttime + TimePhoto_Minutes * 60000)) {
    if (tim_enabled) {
      for (int j = 0; j < 4; j++) {
        camera_fb_t* newfb = esp_camera_fb_get();
        if (!newfb) {
          Serial.println("Camera Capture Failed");
        } else {
          //Serial.print("Pic, len="); Serial.print(newfb->len);
          //Serial.printf(", new fb %X\n", (long)newfb->buf);
          esp_camera_fb_return(newfb);
          delay(10);
        }
      }

      camera_fb_t* tfb = esp_camera_fb_get();
      if (!tfb) {
        Serial.println("Camera Capture Failed");
      } else {
        currentByte = 0;
        fb_length = tfb->len;
        fb_buffer = tfb->buf;

        Serial.println("\n>>>>> Sending timed photo, bytes=  " + String(fb_length));

        String sent = bot.sendMultipartFormDataToTelegramWithCaption("sendPhoto", "photo", "img.jpg",
                                                                     "image/jpeg", "Timed Photo", chat_id, fb_length,
                                                                     isMoreDataAvailable, getNextByte, nullptr, nullptr);

        Serial.println("done!");
      }
      esp_camera_fb_return(tfb);
      delay(10);
    }
    TimePhoto_lasttime = millis();
  }
}

