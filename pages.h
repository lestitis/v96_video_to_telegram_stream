/*
 server.on("/test", HTTP_GET, []() {
    server.send(200, "text/html", Help_page);
*/

const char Help_page[] PROGMEM = R"=====(
  <!DOCTYPE html>
  <html>
  <head>
 <h3>Hello from help_page</h3>"
</head>   
<body>
<p>ici on met le taxte desire<br> \
  entre pic200 ou pic250 ou pic 300pour le max frames<br> \ 
  3eme etc<br></p>
</body>
<h3>Hello from fin de help_page</h3>
</html>"
)=====";
/*
//page web pour webserver


void Help(){      // ou String Help() {
  help_page  = F("<!DOCTYPE html><html>");
  help_page += F("<head>");
  help_page += F("<h3>Hello from help_page</h3>");
  help_page += F("</head>");   
  help_page += F("<body>");
  help_page += F("<p>ici on met le taxte desire<br> \
  2 eme ligne<br> \ 
  3eme etc<br></p>");
  help_page += F("</body>");
  help_page += F("<h3>Hello from fin de help_page</h3>");
  help_page += F("</html>");
 // server.send(200, "text/html", help_page);
 //request->send_P(200, "text/html", help_page);
  help_page = ""; // Free memory before next call
 }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
