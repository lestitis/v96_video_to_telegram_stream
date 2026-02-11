//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//
//  eprom functions
//
///// devname;         /////
#include <EEPROM.h>

struct eprom_data {
  bool checkpir;
  bool checkavi;
  bool checktim;
  bool hdcam; // hd=1,vga=0
  int  max_frames ;
  int  frame_interval ;
  float speed_up_factor ;
  int timmin;
  char devname[16];
  char chat_id[16];
  char BOTtoken[52];
  char timzon[52];
  bool checkflip;
  bool checkmirror;
  int eprom_good;
};

/////////////////////////////////////////////
void do_eprom_write() {

  eprom_data ed;
  ed.eprom_good = MagicNumber;

  devstr.toCharArray(ed.devname, 12); //devstr.length() + 1);
  BOTtoken.toCharArray(ed.BOTtoken, 50); //BOTtoken.length() + 1);
  chat_id.toCharArray(ed.chat_id, 12); //chat_id.length() + 1);
  timezone.toCharArray(ed.timzon, 50); //timezone.length() + 1);

  ed.checkpir =  pir_enabled  ;
  ed.checkavi = avi_enabled  ;
  ed.checktim = tim_enabled  ;
  ed.hdcam = hdcam;
  ed.timmin = TimePhoto_Minutes;
  ed.max_frames = max_frames;
  ed.frame_interval = frame_interval ;
  ed.speed_up_factor = speed_up_factor;
  ed.checkflip = flip;
  ed.checkmirror = mirror;
  Serial.println("Writing to EPROM ...");

  
//    Serial.println(ed.devname);
//    Serial.println(ed.BOTtoken);
//    Serial.println(ed.chat_id);
//    Serial.println(ed.timzon);
//    Serial.println(ed.timmin);
  

  EEPROM.begin(200);
  EEPROM.put(0, ed);
  EEPROM.commit();
  EEPROM.end();
}

////////////////////////////////////////////////////////
void do_eprom_read() {

  eprom_data ed;

  EEPROM.begin(200);
  EEPROM.get(0, ed);

  if (ed.eprom_good == MagicNumber) {
    Serial.println("Good settings in the EPROM ");

//   
      Serial.println(ed.devname);
//      Serial.println(ed.BOTtoken);
//      Serial.println(ed.chat_id);
//      Serial.println(ed.timzon);
//      Serial.println(ed.timmin);
//    

    devstr = ed.devname;
    devstr.toCharArray(ed.devname, 12); //devstr.length() + 1);         ///devstr.toCharArray(devname, 12); //devstr.length() + 1);
    BOTtoken = ed.BOTtoken;
    bot.updateToken(BOTtoken);
    chat_id = ed.chat_id;
    timezone = ed.timzon;
    hdcam = ed.hdcam;
    pir_enabled = ed.checkpir;
    avi_enabled = ed.checkavi;
    tim_enabled = ed.checktim;
    TimePhoto_Minutes = ed.timmin;
    max_frames = ed.max_frames;
    frame_interval = ed.frame_interval ;
    speed_up_factor = ed.speed_up_factor ; 
    flip = ed.checkflip ;
    mirror = ed.checkmirror ;

    
      Serial.println(devstr);
      Serial.println(BOTtoken);
      Serial.println(chat_id);
      Serial.println(timezone);
      Serial.println(TimePhoto_Minutes);
      Serial.println(hdcam);
    

  } else {
    Serial.println("No settings in EPROM ");
    /* au premier boot ou apres wmreseting on charge l'eprom avec les donnees ci-dessous
    qui apparaitont a la demande de wmmanager dans le browser
    */
    chat_id = "1234567890";
    BOTtoken = "123456789:12345678901234567890123456789012345";
    timezone = "GMT";
    devstr = "deskpir";

    pir_enabled = 1;
    avi_enabled = 1;
    tim_enabled = 1;
    TimePhoto_Minutes = 30 ;
    max_frames = 300 ;
    frame_interval = 125;
    speed_up_factor = 1;
    hdcam = false;
    flip = false;
    mirror = false;
    do_eprom_write();
    wm.resetSettings();
  }
}
