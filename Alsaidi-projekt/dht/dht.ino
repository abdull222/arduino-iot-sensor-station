//Abdallah Alsaidi - HIT21a -LF7
//Wetterstation und LEDs entsprechend anschalten - Lichtstärke Messen - Entfernung Messen 

//Bibliotheken für die Verbindung mit einem Netzwerk 
#include<ESP8266WebServer.h>
#include<ESP8266WiFi.h>

#include<DHT.h>           //DHT-Bibliothek einbinden 

#define DHT_TYPE DHT22        //Sensor-Typ DH22 definieren  
#define DHT_PIN D5            //Daten-Pin an PIN GPIO14
#define DHT_POEWER D0         //Spanunngsversrgung-Pin An Pin D0

DHT dht(DHT_PIN, DHT_TYPE);   //DHT-Sensor erstellen 

//Name und Password des Wilans mit string Variablen setzen  bbs1-raspberry    rasp1234rasp
const char*ssid = "Abdull";
const char*password = "12345678";

int SENSOR =0;     //LDR PIN setzen an PIN0

// Entfernung-Sensor Pins 
const int trigPin = D4; 
const int echoPin = D1; 
int pause;
int abstand;    //Messert des Entfernung-Sensors

// 3 LEDs konstanste mit Farben Rot, Gelb und Grün 
int Rote_LED = D8;
int Gelbe_LED = D7;
int Grune_LED = D6;

int licht;      //int variable für die Lichtstärke

//3 float Variablen für DHT22-Sensor erstellen 
float tempC;        
float  tempF;
float feucht;

ESP8266WebServer server(80);           //Server an Port 80 starten

// HTML-code ausführen und in Variable namens webPage speichern 
const char webPage[ ] PROGMEM = R"=====(
  <!DOCTYPE html>
<meta charset="UTF-8">

<html>
    <head>
        <title> Messungen der Sesnoren</title>

        <!---------------Start JavaScript-Code----------------------> 
        <script>

    //Funktion um Messungen zu aktualusieren
    function updateSensorValue()   
    {
      //für Messung des LDRs
      var xhr = new XMLHttpRequest();        //var Varibale mit XMLHttpRequest setzen 
      xhr.onreadystatechange = function()    //XHR aufrufen
      {
        if (this.readyState == 4 && this.status == 200)      //prüft ob die Abfrage erfolgreich war und eine Antwort zurück 
        {
          document.getElementById("sensorValue").innerHTML = this.responseText;         //ID Namens sensorValue erstellen um sie im aktuellen HTML-Dokument zu verwenden 
        }
      };
      xhr.open("Get", "/sensorValue", true);            //für Aktualisierung 
      xhr.send();                                        //Abfrage senden 
      //----------------------------------------------------------------------------------
       //für Messung der Temperatur 
      var temp = new XMLHttpRequest();  
      temp.onreadystatechange = function()   
      {
        if (this.readyState == 4 && this.status == 200) 
        {
          document.getElementById("Temp1C").innerHTML = this.responseText;
        }
      };
      temp.open("Get", "/Temp1C", true);
      temp.send();
      //---------------------------------------------------------------------------------
       //für Messung der Feuchtigkeit 
      var FK = new XMLHttpRequest();   
      FK.onreadystatechange = function()   
      {
        if (this.readyState == 4 && this.status == 200) 
        {
          document.getElementById("Feuch").innerHTML = this.responseText;
        }
      };
      FK.open("Get", "/Feuch", true);
      FK.send();
    //----------------------------------------------------------------------------------
       //für Status der  Entfernung
      var abstand = new XMLHttpRequest();   
      abstand.onreadystatechange = function()   
      {
        if (this.readyState == 4 && this.status == 200) 
        {
          document.getElementById("abstand").innerHTML = this.responseText;
        }
      };
      abstand.open("Get", "/abstand", true);
      abstand.send();
    }
    //------------------------------------------------------------------------------
   setInterval(updateSensorValue, 1000);        // Aktualisierung je Millisekunde 

   </script>

    <!---------------Ende JavaScript-Code----------------------> 
   </head>

     <!-----------------Anfang CSS Skript für viusellen Elemente------------------->
     
    <style>
        h1{
             color: #04063a;
        }
        p{
            color: #ffffff;
            font-size: 30px;
        }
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
      .btn1{
        background-color: rgb(182, 30, 30);
      }
      .btn1:hover
      {
        background-color: rgb(132, 26, 26);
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
      body{
            font-family: 'Gill Sans', 'Gill Sans MT', Calibri, 'Trebuchet MS', sans-serif;
            font-size: 25px;
            background-color: #272736;
        }
        .rand1{
            background-color: rgb(233, 225, 225);
            margin: 5%;
            max-width: 60%;
        }
        .rand2{
            background-color: rgb(233, 225, 225);
            margin: 5%;
            max-width: 60%;
        }
        .rand3{
            background-color: rgb(233, 225, 225);
            margin: 5%;
            max-width: 60%;
        }    
    </style>

     <!-----------------Ende CSS Skript für viusellen Elemente------------------->

     <body>    
        <center>

             <!--------------------Anfang DHT-Messungen---------------------------->
        <div class="rand2">
            <h2> Temperatur und Feuchtigkeit</h2><hr><br>

             Temperatur:  <span id="Temp1C"> </span> &#8451;              <!--Temperatur aufrufen-->
             <br><br><img src="https://img.icons8.com/external-kosonicon-lineal-color-kosonicon/64/null/external-temperatures-temperature-kosonicon-lineal-color-kosonicon.png"/>    

            <hr><br>
            Feuchtigkeit: <span id="Feuch"></span>%<br> <br>              <!--Feuchtigkeit aufrufen-->
            <img src="https://img.icons8.com/external-justicon-lineal-color-justicon/64/null/external-humidity-weather-justicon-lineal-color-justicon.png"/>
            <br><br><br>

        </div>
         <!--------------------Ende DHT-Messungen anzeige---------------------------->

         <!--------------------Anfang LDR-Messung ---------------------------->
        <div class="rand3">
            <h2>Lichtstärke </h2><hr><br>
            Messwert: <span id="sensorValue"></span><br>
            <img src="https://img.icons8.com/bubbles/100/null/illumination-brightness.png"/><br>
           <div style="Color:grey;"> Minimum: 0<br>
            Maximum: 1024<br><br>
            </div>

        </div>
        <!--------------------Ende LDR-Messung---------------------------->
          
          <!-----------------Anfang Entfernung-Sensor------------------------>
         <div class="rand3">
         <h2>Messung der Entfernung </h2><hr><br><br>
         Messwert: <span id="abstand"></span> cm<br><br>
         <img src="https://img.icons8.com/fluency/48/null/ruler.png"/>
         <br><br>
         </div>
           <!-----------------Ende Entfernung-Sensor------------------------>

            <br>
            <p> Gemacht bei Abdallah Aslaidi</p>
            <p>HIT21a</p>
            <p>2022-2023</p> 
        </center>
    </body>
</html>
)=====";   //Ende des HTML-Codes

void handle_Root()
{
  String webPage = String(webPage);                      //Die webseite in einem String-Variable speichern 
  webPage.replace("%SENSOR_VALUE%", String(licht));      //Lichtmessung auf der Webseite setzen
  webPage.replace("%Temp1C%", String(tempC));             //Temperatur in Celsius auf der Webseite setzen 
  webPage.replace("%Feuch%", String(feucht));             //Feuchtigkeitmessung auf der Webseite setzen 
  webPage.replace("%abstand%", String(abstand));          //Entfernug auf der Webseite setzen 
  server.send(200, "text/html", webPage);                 //die Webseite an den Client senden 
}

//Methoden für alle Sesnoren erstellen
void handle_SensorValue() {
  server.send(200, "text/plain", String(licht));
  }
  void handle_Temp()
  {
    server.send(200, "text/plain", String(tempC));
  }
  void handle_Feuch()
  {
    server.send(200, "text/plain", String(feucht));
  }
  void handle_Abstand()
  {
    server.send(200, "text/plain", String(abstand));
  }

void setup() {
 // Alle LEDs als Ausgang setzen 
  pinMode(Rote_LED, OUTPUT);
  pinMode(Grune_LED, OUTPUT);
  pinMode(Gelbe_LED, OUTPUT);

  //Pins des Entfernungssensors setzen
  pinMode(trigPin, OUTPUT);        //trigPin als Ausgang setzen
  pinMode(echoPin, INPUT);         //echoPin als Eingang setzen 
 
  Serial.begin(115200);
  delay(10);

  IPAddress ip(192, 163,3,2);
  IPAddress gateway(192,168,3,2);
  IPAddress subnet(255,255,255,0);
  WiFi.softAPConfig(ip, gateway, subnet);
  Serial.println("\nStarte WLAN-Client: " + (String)ssid); //ssid name 
  
  //Setze den ESP8266 in den Access Point Modus  
  WiFi.mode(WIFI_AP);      // Setze den Namen des Access Points   
  WiFi.softAP(ssid, password);      // Gib die IP-Adresse des Access Points aus  
  Serial.print("Access Point IP-Adresse: ");   
  Serial.println(WiFi.softAPIP());


 /* WiFi.begin(ssid, password);     
  WiFi.setOutputPower(20.5);      //um die Reichwite des Wilans zu erhöhen 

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
  Serial.println(WiFi.localIP());              //IP-Adresse ausgeben*/

  server.on("/", []() {                          //definiert eine Route für den HTTÜ-GET-Request 
  server.send_P(200, "text/html", webPage);      //sendet die HTTP-Antwort 
  });

 
//Methoden aufrufen und Antwort senden 
 server.on("/", handle_Root);         
 server.on("/Temp1C",  handle_Temp);
 server.on("/Feuch", handle_Feuch); 
 server.on("/sensorValue", handle_SensorValue);
 server.on("/abstand", handle_Abstand);

 server.begin();                     //Webserver starten 
  
  //Dht-Sensor installieren 
  pinMode(DHT_POEWER, OUTPUT);
  digitalWrite(DHT_POEWER, HIGH);
  dht.begin();
}

void loop() {
  server.handleClient();              //Abfragen auf dem Webserver verarebiten 
  
  //Messungen lesen 
  licht=  analogRead(SENSOR);            //Licht stärke durch lDR-Sensor
  tempC=  dht.readTemperature();         //Temperatur in Celsius
  feucht = dht.readHumidity();           //Feuchtigkeit in Prozent 
  delay(300);
  Serial.println("Tmperatur: " +String(tempC) +" C°");
  Serial.println("Lichtsträke: " +String(licht) +" (min. 0 - max. 1024)");
  Serial.println("Feuchtigkeit: " +String(feucht) +" %");

  //LEDs entsprechend der Temperatur anschalten 
  if(tempC > 40)
  {
    digitalWrite(Rote_LED, HIGH);
  }
  else if(tempC < 40 && tempC > 10)
  {
    digitalWrite(Grune_LED, HIGH);    
  }
  else 
  {
    digitalWrite(Gelbe_LED, HIGH);
  }

  // LOW und HIGH setzen um Ultraschallwellen zu senden und dann wieder zu empfangen 
  digitalWrite(trigPin, LOW);         
  digitalWrite(trigPin, HIGH);
  delay(1000);
  digitalWrite(trigPin, LOW);  

 //Die Dauer lesen 
  pause = pulseIn(echoPin, HIGH);
 
 //Formel für die Schallgeschwindigkeit
 abstand= pause*0.034/2;
 //Entfernung ausgeben
 Serial.print("Entfernung: ");
 Serial.print(abstand);
 Serial.print(" cm");
 Serial.println();
 Serial.println();
 delay(2000);
}