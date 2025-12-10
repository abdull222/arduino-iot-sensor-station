//Abdallah Alsaidi - HIT21a - LF7 
//Steuerung von LEDs 

//Bibliotheken für die Verbindung mit einem Netzwerk 
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Der Name und Password des Wilans mit string Variablen setzen    rasp1234rasp   bbs1-raspberry
const char* ssid = "Abdull";
const char* password = "12345678";

// 3 LEDs konstanste mit Farben Rot, Gelb und Grün 
int Rote_LED = D8;
int Gelbe_LED = D7;
int Grune_LED = D6;

ESP8266WebServer server(80);              //NServer an Port 80 starten 

// HTML-code ausführen und in Variable namens webPage speichern 
const char webPage[ ] PROGMEM = R"====(
<!DOCTYPE html>
<meta charset="UTF-8">
<html>
  <head>
    <title>LEDs </title>
  <!---------------Start JavaScript-Code----------------------> 

    <script>

    // Funktion für den Zustand der roten LED 
      function roteLED() {
        var xhttp = new XMLHttpRequest();                         //var Varibale mit XMLHttpRequest setzen 
        xhttp.onreadystatechange = function() {                   //xhttp aufrufen
          if (this.readyState == 4 && this.status == 200) {       //prüft ob die Abfrage erfolgreich war und eine Antwort zurück 
            var status = document.getElementById("statusRot");    //ID Namens statusRot erstellen um sie im aktuellen HTML-Dokument zu verwenden 
            if (this.responseText == "on") {                      //prüft ob er "on" erhält 
              status.innerHTML = "Rote LED: An";                  //Text an die Webseite senden
            } else {
              status.innerHTML = "Rote LED: Aus";
            }
          }
        };
        xhttp.open("GET", "/roteLED", true);                    //für Aktualisierung 
        xhttp.send();                                           //Abfrage senden 
      }

    // Funktion für den Zustand der grünen LED 
       function gruneLED() {
        var xhttp = new XMLHttpRequest();
        xhttp.onreadystatechange = function() {
          if (this.readyState == 4 && this.status == 200) {
            var status = document.getElementById("statusGrun");
            if (this.responseText == "on") {
              status.innerHTML = "Gr&uuml;ne LED: An";
            } else {
              status.innerHTML = "Gr&uuml;ne LED: Aus";
            }
          }
        };
        xhttp.open("GET", "/gruneLED", true);
        xhttp.send();
      }
  
    // Funktion für den Zustand der gelben LED 
       function gelbeLED() {
        var xhttp = new XMLHttpRequest();
        xhttp.onreadystatechange = function() {
          if (this.readyState == 4 && this.status == 200) {
            var status = document.getElementById("statusGelb");
            if (this.responseText == "on") {
              status.innerHTML = "Gelbe LED: An";
            } else {
              status.innerHTML = "Gelnbe LED: Aus";
            }
          }
        };
        xhttp.open("GET", "/gelbeLED", true);
        xhttp.send();
      }

    </script>

     <!---------------Ende JavaScript-Code----------------------> 
    
    <!-----------------Anfang CSS Skript für viusellen Elemente------------------->
    <style>
    
        button {
        font-size: 25px;
        font-family:'Lucida Sans', 'Lucida Sans Regular', 'Lucida Grande', 'Lucida Sans Unicode', Geneva, Verdana, sans-serif; 
        display: block;
        width: 100%;
        max-width: 200px;
        margin: 20px auto;
        padding: 10px;
        color: white;
        text-align: center;
        text-decoration: none;
        border: none;
        border-radius: 5px;
        cursor: pointer;
      }
      body{
        background-color: antiquewhite;
      }
      .btn1{
        background-color: rgb(182, 30, 30);
      }
      .btn1:hover
      {
        background-color: rgb(132, 26, 26);
      }
      p{
          color: #04063a;
            font-size: 30px;
      }
      h1{
          color: #04063a;
      }
      .btn2{
          background-color: rgb(65, 187, 65);
      }
      .btn2:hover
      {
        background-color: rgb(27, 118, 15);
      }
      .btn3{
          background-color: rgba(202, 202, 0, 0.895);
          color: black;
      }
      .btn3:hover
      {
        background-color: rgb(246, 255, 0);
      }
      h1{
        color: rgb(22, 27, 27);
        font-family:monospace;
        font-size: 35px;
      }
    </style>

      <!-----------------Ende CSS Skript für viusellen Elemente------------------->

  </head>

  <body>
    <center>
    <h1>LEDs</h1>
      <img src="https://img.icons8.com/external-icongeek26-outline-gradient-icongeek26/64/null/external-led-electrical-devices-icongeek26-outline-gradient-icongeek26.png"/>
    <br><hr>
      
    <!-- 3 Buttton mit einige ID setzen-->

    <button class="btn1" onclick="roteLED()">Rot</button>
    <div id="statusRot">Rote LED: Aus</div>

    <br><hr><br>

    <button class="btn2" onclick="gruneLED()">Gr&uuml;n</button>
    <div id="statusGrun">Gr&uuml;ne LED: Aus</div>

    <br><hr><br>

    <button class="btn3" onclick="gelbeLED()">Gelb</button>
    <div id="statusGelb">Gelbe LED: Aus</div>

    <br><hr><br><br>

    Gemacht bei Abdallah Alsaidi<br>
    HIT21a <br>
    2022 - 2023

    </center>
  </body>

</html>
)====";   //Ende des HTML-Codes

void setup() {
  // Alle LEDs als Ausgang setzen 
  pinMode(Rote_LED, OUTPUT);
  pinMode(Grune_LED, OUTPUT);
  pinMode(Gelbe_LED, OUTPUT);

  Serial.begin(115200);
  delay(10);

//----------------------------------------------------------------------------
//ESP8266 als wiFi-Point erstellen 

  IPAddress ip(192, 163,3,2);
  IPAddress gateway(192,168,3,2);
  IPAddress subnet(255,255,255,0);
  WiFi.softAPConfig(ip, gateway, subnet);
  Serial.println("\nStarte WLAN-Client: " + (String)ssid); //ssid name 
  
  // Setze den ESP8266 in den Access Point Modus  
  WiFi.mode(WIFI_AP);      // Setze den Namen des Access Points   
  WiFi.softAP(ssid, password);      // Gib die IP-Adresse des Access Points aus  
  Serial.print("Access Point IP-Adresse: ");   
  Serial.println(WiFi.softAPIP());


//---------------------------------------------------------------------------------
//Verbdingung mit Wilan-Netzwerk
/*
  WiFi.begin(ssid, password);
  WiFi.setOutputPower(20.5);      //um die Reichwite des Wilans zu erhöhen 

  server.begin();
  Serial.print("Verbunden mit:  ");
  Serial.println(ssid);          //Name des Wilans ausgeben

  while (WiFi.status() != WL_CONNECTED)
  {   
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("Verbunden erfolgreich (:");
  Serial.print("IP-Addresse: ");
  Serial.println(WiFi.localIP());              //IP-Adresse ausgeben
*/
  //---------------------------------------------------------------------------------



  server.on("/", []() {                           //definiert eine Route für den HTTÜ-GET-Request 
    server.send_P(200, "text/html", webPage);     //sendet die HTTP-Antwort 
  });

  server.on("/roteLED", []() {
    digitalWrite(Rote_LED, !digitalRead(Rote_LED));
    if (digitalRead(Rote_LED)) {                  //Wenn LED an ist 
      server.send(200, "text/plain", "on");       //"On" an den Client senden 
    }
    else {
      server.send(200, "text/plain", "off");      //"of" an den Server senden 
    }
  });

server.on("/gruneLED", []() {
    digitalWrite(Grune_LED, !digitalRead(Grune_LED));
    if (digitalRead(Grune_LED)) {
      server.send(200, "text/plain", "on");
    }
     else {
      server.send(200, "text/plain", "off");
    }
  });

server.on("/gelbeLED", []() {
    digitalWrite(Gelbe_LED, !digitalRead(Gelbe_LED));
    if (digitalRead(Gelbe_LED)) {
      server.send(200, "text/plain", "on");
    }
     else {
      server.send(200, "text/plain", "off");
    }
  });

  server.begin();          //Webserver startetn
}

void loop() {
  server.handleClient();     //Abfragen auf dem Webserver verarebiten 
}
