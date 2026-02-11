
// les lignes wifi ici
#include "esp_wifi.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <ESPmDNS.h>




bool init_wifi() {
  uint32_t brown_reg_temp = READ_PERI_REG(RTC_CNTL_BROWN_OUT_REG);
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  do_eprom_read();

  devstr.toCharArray(devname, 12);    //devstr.length() + 1);        // name of your camera for mDNS, Router, and filenames
  BOTtoken.toCharArray(def_BOTtoken, BOTtoken.length() + 1);
  chat_id.toCharArray(def_chat_id, chat_id.length() + 1);
  timezone.toCharArray(def_timezone, timezone.length() + 1);
  String x = "yes";
  x.toCharArray(def_hdcam,x.length()+1);
  
  WiFiManagerParameter dev("DevName", "Name of Device", devname, 12);
  wm.addParameter(&dev);

  WiFiManagerParameter id("chat_id", "Telegram ID", def_chat_id, 15);
  wm.addParameter(&id);
  WiFiManagerParameter pass ("BOTtoken", "Telegram Pass", def_BOTtoken, 50);
  wm.addParameter(&pass);

  WiFiManagerParameter timzon ("timzon", "Time Zone", def_timezone, 50);
  wm.addParameter(&timzon);
  WiFiManagerParameter hdcam_check("phdcam", "<p>HD? (or VGA)", def_hdcam, 3, "type=\"checkbox\"" );
  wm.addParameter(&hdcam_check);
    
  wm.setSaveParamsCallback(saveParamCallback);

  std::vector<const char *> menu = {"wifi", "info", "sep", "restart", "exit"};
  wm.setMenu(menu);

  // set dark theme
  wm.setClass("invert");

  bool res;
  //wm.resetSettings();  // for debugging

  wm.setConnectTimeout(60 * 5); // how long to try to connect for before continuing
  wm.setConfigPortalTimeout(60 * 5); // auto close configportal after n seconds

  // res = wm.autoConnect(); // auto generated AP name from chipid

  res = wm.autoConnect(devname); // use the devname defined above, with no password
  //res = wm.autoConnect("AutoConnectAP","password"); // password protected ap

  if (res) {
    Serial.println("Succesful Connection using WiFiManager");
     do_eprom_write();
  } else {

    //InternetFailed = true;
    Serial.println("Internet failed using WiFiManager - not starting Web services");
  }


  wifi_ps_type_t the_type;

  //esp_err_t get_ps = esp_wifi_get_ps(&the_type);
  esp_err_t set_ps = esp_wifi_set_ps(WIFI_PS_NONE);

  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, brown_reg_temp);

  configTime(0, 0, "pool.ntp.org");
  char tzchar[80];
  timezone.toCharArray(tzchar, timezone.length());          // name of your camera for mDNS, Router, and filenames
  setenv("TZ", tzchar, 1);  // mountain time zone from #define at top
  tzset();

  if (!MDNS.begin(devname)) {
    Serial.println("Error setting up MDNS responder!");
    return false;
  } else {
    Serial.printf("mDNS responder started '%s'\n", devname);
  }
  time(&now);

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  return true;
}
