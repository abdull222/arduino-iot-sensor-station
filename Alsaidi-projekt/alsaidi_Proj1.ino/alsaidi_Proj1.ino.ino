//Abdallah Alsaidi - HIT21a -LF7
//Wetterstation 
#include <DHT.h>        //DHT Bibliothek einbinden 

//OLED-Display Bibliotheken einbinden
#include <SPI.h>        
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DHT_TYPE DHT22         //Sensor-Typ DH22 definieren  
#define DHT_PIN D5             //Daten-Pin an PIN GPIO14

DHT dht(DHT_PIN, DHT_TYPE);    //DHT-Sensor erstellen 

#define SCREEN_WIDTH 128      // OLED-Display Breite in Pixel
#define SCREEN_HEIGHT 64      // OLED-Display Höhe in Pixel

#define OLED_RESET  0        //Reset Pin

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
 // pinMode(DHT_POWER, OUTPUT);           //Spannungversorgung für DHT
 // digitalWrite(DHT_POWER, HIGH);        //DHT_POwer Pin als HIGH setzen 

  dht.begin();                          //Initialisierung des DHT22-Sensor  

  Serial.begin(112500);                 //Übertragungsgeschwingkeit von 112500 für serille Monitor 
  delay(500);                           //wartet 500 Millisekunde 
  
  Serial.println("Wetterstation");

if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
  Serial.println("OLED-Display Verbindung fehlgeschlagen.");
  while (true);
}
  else
  {
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);        //mit I2C-Adresse 0x3c installieren 
  }
}

void loop() {
  //DHT-Sensor liest die Messungen und speichert sie in float-Variablen
  float feucht = dht.readHumidity();         //Feuchtigkeit in Prozent 
  float tempC = dht.readTemperature();       //Temperatur in Celsius
  float tempF = dht.readTemperature(true);   //Temperatur in Fahrenheit 

  //gemessenen Daten auf serielle Monitor ausgeben
  Serial.println("Luftfeuchtigkeit: " +(String)feucht + " % ");
  Serial.println("Temperatur: " +(String)tempC +" C°");
  Serial.println("Temperatur: : " +(String)tempF +" F");
  Serial.println();            // Leerzeile senden

  display_WetterStation(tempC, tempF, feucht);       //Methode aufrufen 
  delay(1000);
}

//Methode mit 3 Parameteren um die Messungen auf dem OLED-Display anzuzeigen
void display_WetterStation(float tempC,float tempF, float feucht)
{
  display.clearDisplay();                     //Inhalt des OlED-Displays löschen 
  display.display();                          //zeigen das Inhalt auf dem OLED-Display nach der aktualisierung
  display.setTextSize(1.9);                    //Die Größe des Texts auf 1 Pixel setzen
  display.setTextColor(SSD1306_WHITE);        //Farbe als weiß setzen 
  display.setCursor(25, 5);                    //Position setzen  
  display.println("Wetterstation");
  display.setCursor(25, 35);                  
  display.println("Alsaidi-HI21a");
  display.display();   
  delay(1000);
  

   //Temperatur in Celsius 
   display.clearDisplay();                  
   display.display();                        
   display.setCursor(30, 0);
   display.setTextSize(1.9);
   display.print("Temperatur:");
   display.setCursor(25, 25);
   display.setTextSize(2);  
   display.print(tempC);
   display.println(" C");
   display.display();   
   delay(2000);

   //Temperatur in Fahrenheit 
   display.clearDisplay();                     
   display.display();                        
   display.setCursor(30, 0);
   display.setTextSize(1.9);
   display.print("Temperatur:");
   display.setCursor(25, 25);
   display.setTextSize(2);  
   display.print(tempF);
   display.println(" F");
   display.display();   
   delay(2000);

   //Temperatur in Fahrenheit
   display.clearDisplay();                   
   display.display();                        
   display.setCursor(30, 0);
   display.setTextSize(1.9);
   display.print("Feuchtigkeit:");
   display.setCursor(25, 25);
   display.setTextSize(2);  
   display.print(feucht);
   display.println(" %");
   display.display();   
   delay(2000);

   display.display();
}
