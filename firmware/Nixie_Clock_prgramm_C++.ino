//INIT 

#include <Wire.h> //kommunikation
#include "RTClib.h" //Library
RTC_DS3231 rtc;


//interne Variablen zur bestimmung des Shuffeleffektes
bool Seffekt = false;
bool Seffektende = false;







//Zehnerstundenlampe
int L11 = 9;
int L12 = 46;
int L13 = 7;
int L14 = 45;
int L15 = 47;
int L16 = 40;
int L17 = 6;
int L18 = 10;
int L19 = 11;
int L10 = 8;

//Einerstundenlampe
int L21 = 15;
int L22 = 41;
int L23 = 13;
int L24 = 44;
int L25 = 42;
int L26 = 43;
int L27 = 12;
int L28 = 16;
int L29 = 17;
int L20 = 14;


//Linkerdoppelpunkt

int LL = 2;


//Zehnerminuten
int L31 = 23;
int L32 = 37;
int L33 = 19;
int L34 = 38;
int L35 = 39;
int L36 = 36;
int L37 = 18;
int L38 = 24;
int L39 = 25;
int L30 = 22;

//Einerminuten
int L41 = 29;
int L42 = 33;
int L43 = 27;
int L44 = 34;
int L45 = 35;
int L46 = 32;
int L47 = 26;
int L48 = 52;
int L49 = 30;
int L40 = 31;


//Rechterdoppelpunkt

int LR = 53;


//Zehnersekunden
int L51 = 48;
int L52 = A13;
int L53 = 50;
int L54 = A14;
int L55 = A15;
int L56 = A12;
int L57 = 51;
int L58 = A3;
int L59 = A1;
int L50 = 49;

//Einersekunden
int L61 = A5;
int L62 = A9;
int L63 = A0;
int L64 = A10;
int L65 = A11;
int L66 = A8;
int L67 = 56; // insg pin 56 ODER A2
int L68 = A6;
int L69 = A7;
int L60 = A4;


//Buttons 
const int Button_links = 4;  // Besätitger knopf und zusatztaste
const int Button_rechts = 5; //Hochzähler knopf


int dTa = 25;  //delay time
int dtb = 50;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------


void setup() {

  Serial.begin(9600);
   delay(2000);
  Serial.println ("Initialisierung Abgeschlossen");
 if(!rtc.begin()){
  Serial.println ("RTC Spinnt");
  while (1);
  }

if(rtc.lostPower()){
  Serial.println ("Power Problem");
 }
//rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));//raus kommentieren wenn zeit übertragen wurde

Serial.println ("RTC funktioniert"); 

  
  delay (1000);


// Zehnerstundenlampe
pinMode (L11, OUTPUT);
pinMode (L12, OUTPUT);
pinMode (L13, OUTPUT);
pinMode (L14, OUTPUT);
pinMode (L15, OUTPUT);
pinMode (L16, OUTPUT);
pinMode (L17, OUTPUT);
pinMode (L18, OUTPUT);
pinMode (L19, OUTPUT);
pinMode (L10, OUTPUT);
 
 
 delay (1000);

 
//Einerstundenlampen
pinMode (L21, OUTPUT);
pinMode (L22, OUTPUT);
pinMode (L23, OUTPUT);
pinMode (L24, OUTPUT);
pinMode (L25, OUTPUT);
pinMode (L26, OUTPUT);
pinMode (L27, OUTPUT);
pinMode (L28, OUTPUT);
pinMode (L29, OUTPUT);
pinMode (L20, OUTPUT);

 delay (500);
 
pinMode (LL, OUTPUT);  //Linkerdoppelpunkt

 delay (500);

pinMode (L31, OUTPUT);
pinMode (L32, OUTPUT);
pinMode (L33, OUTPUT);
pinMode (L34, OUTPUT);
pinMode (L35, OUTPUT);
pinMode (L36, OUTPUT);
pinMode (L37, OUTPUT);
pinMode (L38, OUTPUT);
pinMode (L39, OUTPUT);
pinMode (L30, OUTPUT);

 delay (1000);

pinMode (L41, OUTPUT);
pinMode (L42, OUTPUT);
pinMode (L43, OUTPUT);
pinMode (L44, OUTPUT);
pinMode (L45, OUTPUT);
pinMode (L46, OUTPUT);
pinMode (L47, OUTPUT);
pinMode (L48, OUTPUT);
pinMode (L49, OUTPUT);
pinMode (L40, OUTPUT);

  delay (500);

pinMode (LR, OUTPUT);  //Rechterdoppelpunkt

 delay (500);

pinMode (L51, OUTPUT);
pinMode (L52, OUTPUT);
pinMode (L53, OUTPUT);
pinMode (L54, OUTPUT);
pinMode (L55, OUTPUT);
pinMode (L56, OUTPUT);
pinMode (L57, OUTPUT);
pinMode (L58, OUTPUT);
pinMode (L59, OUTPUT);
pinMode (L50, OUTPUT);

 delay (1000);

pinMode (L61, OUTPUT);
pinMode (L62, OUTPUT);
pinMode (L63, OUTPUT);
pinMode (L64, OUTPUT);
pinMode (L65, OUTPUT);
pinMode (L66, OUTPUT);
pinMode (L67, OUTPUT);
pinMode (L68, OUTPUT);
pinMode (L69, OUTPUT);
pinMode (L60, OUTPUT);
 
 delay (1000);

pinMode(Button_links, INPUT_PULLUP);
pinMode(Button_rechts, INPUT_PULLUP);

//Beginn Shuffeleffekt

Seffekt = true; //Bedarf Seffekt
Slotshuffel();
Seffektende = false; 
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
























void loop() {

DateTime now = rtc.now();                            //Zeit abfrage der RTC
int h = now.hour();
int m= now.minute();
int s = now.second();

int hZ = h/10;                                      // Zeit zerteiler
int hE = h%10;
int mZ = m/10;
int mE = m%10;
int sZ = s/10;
int sE = s%10;


//----Blinkfrequens------------
if (now.second()%2 == 0){
  digitalWrite(LL, HIGH);
 }
 else {digitalWrite(LL, LOW);
 }

if (now.second()%2 == 0){
  digitalWrite(LR, LOW);
 }
 else {digitalWrite(LR, HIGH);
 }
//----------------------------- 
if(hZ==0 && hE==3 && mZ==0 && mE==0 && sZ==0 && sE==0){Abbrennshuffel();}

if (m%5 == 0&& s== 0){delay(200);
    now=rtc.now();
    m=now.minute();
    s=now.second();
    
    if (m%5 == 0&& s== 0){delay(200);Slotshuffel();} 
    else{Serial.println("I2C BUS Proble");}
    }

if(digitalRead(Button_links) == LOW){Zeiteinstellung();}
  
else{displayZeit(hZ,hE,mZ,mE,sZ,sE);}

//Serial.print(hZ);Serial.print(hE);Serial.print(".");Serial.print(mZ);Serial.print(mE);Serial.print(".");Serial.print(sZ);Serial.println(sE);


  
}

//------------------------------------------------------------------------------------------------------------------------------









































void displayZeit(int hZ,int hE,int mZ,int mE,int sZ,int sE){

//alle Nixies ausschalten-------------------------------------------------------------------------------------------------------
//0
digitalWrite (L10, LOW); 
digitalWrite (L20, LOW); 
digitalWrite (L30, LOW);
digitalWrite (L40, LOW);
digitalWrite (L50, LOW);
digitalWrite (L60, LOW);
//1
digitalWrite (L11, LOW);
digitalWrite (L21, LOW);
digitalWrite (L31, LOW);
digitalWrite (L41, LOW);
digitalWrite (L51, LOW);
digitalWrite (L61, LOW);
//2
digitalWrite (L12, LOW);
digitalWrite (L22, LOW);
digitalWrite (L32, LOW);
digitalWrite (L42, LOW);
digitalWrite (L52, LOW);
digitalWrite (L62, LOW);
//3
digitalWrite (L13, LOW);
digitalWrite (L23, LOW);
digitalWrite (L33, LOW);
digitalWrite (L43, LOW);
digitalWrite (L53, LOW);
digitalWrite (L63, LOW);
//4
digitalWrite (L14, LOW);
digitalWrite (L24, LOW);
digitalWrite (L34, LOW);
digitalWrite (L44, LOW);
digitalWrite (L54, LOW);
digitalWrite (L64, LOW);
//5
digitalWrite (L15, LOW);
digitalWrite (L25, LOW);
digitalWrite (L35, LOW);
digitalWrite (L45, LOW);
digitalWrite (L55, LOW);
digitalWrite (L65, LOW);
//6
digitalWrite (L16, LOW);
digitalWrite (L26, LOW);
digitalWrite (L36, LOW);
digitalWrite (L46, LOW);
digitalWrite (L56, LOW);
digitalWrite (L66, LOW);
//7
digitalWrite (L17, LOW);
digitalWrite (L27, LOW);
digitalWrite (L37, LOW);
digitalWrite (L47, LOW);
digitalWrite (L57, LOW);
digitalWrite (L67, LOW);
//8
digitalWrite (L18, LOW);
digitalWrite (L28, LOW);
digitalWrite (L38, LOW);
digitalWrite (L48, LOW);
digitalWrite (L58, LOW);
digitalWrite (L68, LOW);
//9
digitalWrite (L19, LOW);
digitalWrite (L29, LOW);
digitalWrite (L39, LOW);
digitalWrite (L49, LOW);
digitalWrite (L59, LOW);
digitalWrite (L69, LOW);


//Alle Nixies auf aus gesetzt--------------------------------------


//Nixie Zehnerstunden Zahlen geber--------------

if(hZ == 0){                       
 digitalWrite (L10, HIGH);        //Zahl0
 }
if(hZ == 1){
 digitalWrite (L11, HIGH);         //Zahl1
 }
if(hZ == 2){
 digitalWrite (L12, HIGH);         //Zahl2
 }


//Nixie Einerstunden Zahlen geber------------

if(hE == 0){                       
 digitalWrite (L20, HIGH);        //Zahl0
 }
if(hE == 1){
 digitalWrite (L21, HIGH);         //Zahl1
 }
if(hE == 2){
 digitalWrite (L22, HIGH);         //Zahl2
 }
if(hE == 3){
 digitalWrite (L23, HIGH);         //Zahl3
 }
if(hE == 4){
 digitalWrite (L24, HIGH);         //Zahl4
 }
 if(hE == 5){
 digitalWrite (L25, HIGH);         //Zahl5
 }
 if(hE == 6){
 digitalWrite (L26, HIGH);         //Zahl6
 }
 if(hE == 7){
 digitalWrite (L27, HIGH);         //Zahl7
 }
 if(hE == 8){
 digitalWrite (L28, HIGH);         //Zahl8
 }
 if(hE == 9){
 digitalWrite (L29, HIGH);         //Zahl9
 }

//Nixie Zehnerminuten Zahlen geber------------

if(mZ == 0){                       
 digitalWrite (L30, HIGH);        //Zahl0
 }
if(mZ == 1){
 digitalWrite (L31, HIGH);         //Zahl1
 }
if(mZ == 2){
 digitalWrite (L32, HIGH);         //Zahl2
 }
if(mZ == 3){
 digitalWrite (L33, HIGH);         //Zahl3
 }
if(mZ == 4){
 digitalWrite (L34, HIGH);         //Zahl4
 }
 if(mZ == 5){
 digitalWrite (L35, HIGH);         //Zahl5
 }

//Nixie Einerminute Zahlen geber------------

if(mE == 0){                       
 digitalWrite (L40, HIGH);        //Zahl0
 }
if(mE == 1){
 digitalWrite (L41, HIGH);         //Zahl1
 }
if(mE == 2){
 digitalWrite (L42, HIGH);         //Zahl2
 }
if(mE == 3){
 digitalWrite (L43, HIGH);         //Zahl3
 }
if(mE == 4){
 digitalWrite (L44, HIGH);         //Zahl4
 }
 if(mE == 5){
 digitalWrite (L45, HIGH);         //Zahl5
 }
 if(mE == 6){
 digitalWrite (L46, HIGH);         //Zahl6
 }
 if(mE == 7){
 digitalWrite (L47, HIGH);         //Zahl7
 }
 if(mE == 8){
 digitalWrite (L48, HIGH);         //Zahl8
 }
 if(mE == 9){
 digitalWrite (L49, HIGH);         //Zahl9
 }


//Nixie Zehnersekunden Zahlen geber------------

if(sZ == 0){                       
 digitalWrite (L50, HIGH);        //Zahl0
 }
if(sZ == 1){
 digitalWrite (L51, HIGH);         //Zahl1
 }
if(sZ == 2){
 digitalWrite (L52, HIGH);         //Zahl2
 }
if(sZ == 3){
 digitalWrite (L53, HIGH);         //Zahl3
 }
if(sZ == 4){
 digitalWrite (L54, HIGH);         //Zahl4
 }
 if(sZ == 5){
 digitalWrite (L55, HIGH);         //Zahl5
 }

//Nixie Einersekunden Zahlen geber------------


if(sE == 0){                       
 digitalWrite (L60, HIGH);        //Zahl0
 }
if(sE == 1){
 digitalWrite (L61, HIGH);         //Zahl1
 }
if(sE == 2){
 digitalWrite (L62, HIGH);         //Zahl2
 }
if(sE == 3){
 digitalWrite (L63, HIGH);         //Zahl3
 }
if(sE == 4){
 digitalWrite (L64, HIGH);         //Zahl4
 }
 if(sE == 5){
 digitalWrite (L65, HIGH);         //Zahl5
 }
 if(sE == 6){
 digitalWrite (L66, HIGH);         //Zahl6
 }
 if(sE == 7){
 digitalWrite (L67, HIGH);         //Zahl7
 }
 if(sE == 8){
 digitalWrite (L68, HIGH);         //Zahl8
 }
 if(sE == 9){
 digitalWrite (L69, HIGH);         //Zahl9
 }
//Serial.println ("Zeige Zeit an"); 
//Serial.print (hZ);Serial.print (hE); Serial.print (".");Serial.print (mZ);Serial.print (mE);Serial.print (".");Serial.print (sZ);Serial.println (sE);
//delay(500); 
} 
//Zahlengeber void ende----------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------------------------

void Slotshuffel(){

//Shuffeleffekt von Links nach rechts------------------------------------------------------------------------------------------------------------

//S1

//alle bei IN 1 auf LOW

digitalWrite (L10, LOW);digitalWrite (L11, LOW);digitalWrite (L12, LOW);digitalWrite (L13, LOW);digitalWrite (L14, LOW);digitalWrite (L15, LOW);digitalWrite (L16, LOW);digitalWrite (L17, LOW);digitalWrite (L18, LOW);digitalWrite (L19, LOW);

//S2
//HIGHLSITE
digitalWrite (L10, HIGH);
delay(50);

//S3
//alle in IN2 auf LOW
digitalWrite (L20, LOW);digitalWrite (L21, LOW);digitalWrite (L22, LOW);digitalWrite (L23, LOW);digitalWrite (L24, LOW);digitalWrite (L25, LOW);digitalWrite (L26, LOW);digitalWrite (L27, LOW);digitalWrite (L28, LOW);digitalWrite (L29, LOW);
//LOW LISTE  
digitalWrite (L10, LOW);
//HIGHLSITE
digitalWrite (L11, HIGH);digitalWrite (L20, HIGH);
delay(50);

//S4
//alle in IN3 auf LOW
digitalWrite (L30, LOW);digitalWrite (L31, LOW);digitalWrite (L32, LOW);digitalWrite (L33, LOW);digitalWrite (L34, LOW);digitalWrite (L35, LOW);digitalWrite (L36, LOW);digitalWrite (L37, LOW);digitalWrite (L38, LOW);digitalWrite (L39, LOW);
//LOW LISTE
digitalWrite (L11, LOW);digitalWrite (L20, LOW);
//HIGHLSITE
digitalWrite (L12, HIGH);digitalWrite (L21, HIGH);digitalWrite (L30, HIGH);
delay(50);

//S5
//alle in IN4 auf LOW
digitalWrite (L40, LOW);digitalWrite (L41, LOW);digitalWrite (L42, LOW);digitalWrite (L43, LOW);digitalWrite (L44, LOW);digitalWrite (L45, LOW);digitalWrite (L46, LOW);digitalWrite (L47, LOW);digitalWrite (L48, LOW);digitalWrite (L49, LOW);
//LOW LISTE
digitalWrite (L12, LOW);digitalWrite (L21, LOW);digitalWrite (L30, LOW);
//HIGHLSITE
digitalWrite (L13, HIGH);digitalWrite (L22, HIGH);digitalWrite (L31, HIGH);digitalWrite (L40, HIGH);
delay(50);

//S6
//alle in IN5 auf LOW
digitalWrite (L50, LOW);digitalWrite (L51, LOW);digitalWrite (L52, LOW);digitalWrite (L53, LOW);digitalWrite (L54, LOW);digitalWrite (L55, LOW);digitalWrite (L56, LOW);digitalWrite (L57, LOW);digitalWrite (L58, LOW);digitalWrite (L59, LOW);
//LOW LISTE
digitalWrite (L13, LOW);digitalWrite (L22, LOW);digitalWrite (L31, LOW);digitalWrite (L40, LOW);
//HIGHLSITE
digitalWrite (L14, HIGH);digitalWrite (L23, HIGH);digitalWrite (L32, HIGH);digitalWrite (L41, HIGH);digitalWrite (L50, HIGH);
delay(50);

//S6
//alle in IN6 auf LOW
digitalWrite (L60, LOW);digitalWrite (L61, LOW);digitalWrite (L62, LOW);digitalWrite (L63, LOW);digitalWrite (L64, LOW);digitalWrite (L65, LOW);digitalWrite (L66, LOW);digitalWrite (L67, LOW);digitalWrite (L68, LOW);digitalWrite (L69, LOW);
//LOW LISTE
digitalWrite (L14, LOW);digitalWrite (L23, LOW);digitalWrite (L32, LOW);digitalWrite (L41, LOW);digitalWrite (L50, LOW);
//HIGHLSITE
digitalWrite (L15, HIGH);digitalWrite (L24, HIGH);digitalWrite (L33, HIGH);digitalWrite (L42, HIGH);digitalWrite (L51, HIGH);digitalWrite (L60, HIGH);
delay(50);

//S7
//LOW LISTE
digitalWrite (L15, LOW);digitalWrite (L24, LOW);digitalWrite (L33, LOW);digitalWrite (L42, LOW);digitalWrite (L51, LOW);digitalWrite (L60, LOW);
//HIGHLSITE
digitalWrite (L16, HIGH);digitalWrite (L25, HIGH);digitalWrite (L34, HIGH);digitalWrite (L43, HIGH);digitalWrite (L52, HIGH);digitalWrite (L61, HIGH);
delay(50);

//S8
//LOW LISTE
digitalWrite (L16, LOW);digitalWrite (L25, LOW);digitalWrite (L34, LOW);digitalWrite (L43, LOW);digitalWrite (L52, LOW);digitalWrite (L61, LOW);
//HIGHLSITE
digitalWrite (L17, HIGH);digitalWrite (L26, HIGH);digitalWrite (L35, HIGH);digitalWrite (L44, HIGH);digitalWrite (L53, HIGH);digitalWrite (L62, HIGH);
delay(50);

//S9
//LOW LISTE
digitalWrite (L17, LOW);digitalWrite (L26, LOW);digitalWrite (L35, LOW);digitalWrite (L44, LOW);digitalWrite (L53, LOW);digitalWrite (L62, LOW);
//HIGHLSITE
digitalWrite (L18, HIGH);digitalWrite (L27, HIGH);digitalWrite (L36, HIGH);digitalWrite (L45, HIGH);digitalWrite (L54, HIGH);digitalWrite (L63, HIGH);
delay(50);

//S10
//LOW LISTE
digitalWrite (L18, LOW);digitalWrite (L27, LOW);digitalWrite (L36, LOW);digitalWrite (L45, LOW);digitalWrite (L54, LOW);digitalWrite (L63, LOW);
//HIGHLSITE
digitalWrite (L19, HIGH);digitalWrite (L28, HIGH);digitalWrite (L37, HIGH);digitalWrite (L46, HIGH);digitalWrite (L55, HIGH);digitalWrite (L64, HIGH);
delay(50);


//S11
//LOW LISTE
digitalWrite (L19, LOW);digitalWrite (L28, LOW);digitalWrite (L37, LOW);digitalWrite (L46, LOW);digitalWrite (L55, LOW);digitalWrite (L64, LOW); //IN1 Bleibt nun aus
//HIGHLSITE
digitalWrite (L29, HIGH);digitalWrite (L38, HIGH);digitalWrite (L47, HIGH);digitalWrite (L56, HIGH);digitalWrite (L65, HIGH);
delay(50);


//S12
//LOW LISTE
digitalWrite (L29, LOW);digitalWrite (L38, LOW);digitalWrite (L47, LOW);digitalWrite (L56, LOW);digitalWrite (L65, LOW); //IN2 Bleibt nun aus
//HIGHLSITE
digitalWrite (L39, HIGH);digitalWrite (L48, HIGH);digitalWrite (L57, HIGH);digitalWrite (L66, HIGH);
delay(50);

//S12
//LOW LISTE
digitalWrite (L39, LOW);digitalWrite (L48, LOW);digitalWrite (L57, LOW);digitalWrite (L66, LOW); //IN3 Bleibt nun aus
//HIGHLSITE
digitalWrite (L49, HIGH);digitalWrite (L58, HIGH);digitalWrite (L67, HIGH);
delay(50);

//S13
//LOW LISTE
digitalWrite (L49, LOW);digitalWrite (L58, LOW);digitalWrite (L67, LOW); //IN4 Bleibt nun aus
//HIGHLSITE
digitalWrite (L59, HIGH);digitalWrite (L68, HIGH);
delay(50);

//S14
//LOW LISTE
digitalWrite (L59, LOW);digitalWrite (L68, LOW); //IN5 Bleibt nun aus
//HIGHLSITE
digitalWrite (L69, HIGH);
delay(50);

//S14
//LOW LISTE
digitalWrite (L69, LOW); //IN6 Bleibt nun aus
Serial.println ("Shuffel von Links nach rechts  fertig"); 
//SHuffel von Links nach rechts nun Fertig------------------------------------------------------------------



delay(250);



//neue Zeitabfrage für den Punktlandungseffekt--------------------------------------------------------------


  // Die alte Zeit merken
  DateTime neu = rtc.now();
  int neu1 = neu.hour() / 10;
  int neu2 = neu.hour() % 10;
  int neu3 = neu.minute() / 10;
  int neu4 = neu.minute() % 10;
  int neu5 = neu.second() / 10;
  int neu6 = neu.second() % 10;

  int n1 = 10;
  int n2 = 10;
  int n3 = 10;
  int n4 = 10;
  int n5 = 10;
  int n6 = 10;
  
  

//Punktlandungseffekt---------------------------------------------------------------------------------------


//Einersekundenpunktlandung

while(n6!=neu6){ //Wiederhole mit angezeigte Zahl mit RTC wert übereinstimmt und fahre  mit nächster Nixie weiter :)

//erst alle Zahlen auf LOW  

digitalWrite (L60, LOW);digitalWrite (L61, LOW);digitalWrite (L62, LOW);digitalWrite (L63, LOW);digitalWrite (L64, LOW);digitalWrite (L65, LOW);digitalWrite (L66, LOW);digitalWrite (L67, LOW);digitalWrite (L68, LOW);digitalWrite (L69, LOW);

  if(n6!=neu6){n6--;} //Wert minus anzahl der Wiederholungen
  
     if(n6==9){digitalWrite (L69, HIGH);Serial.println("9");}
     if(n6==8){digitalWrite (L68, HIGH);Serial.println("8");}
     if(n6==7){digitalWrite (L67, HIGH);Serial.println("7");}
     if(n6==6){digitalWrite (L66, HIGH);Serial.println("6");}
     if(n6==5){digitalWrite (L65, HIGH);Serial.println("5");}
     if(n6==4){digitalWrite (L64, HIGH);Serial.println("4");}
     if(n6==3){digitalWrite (L63, HIGH);Serial.println("3");}
     if(n6==2){digitalWrite (L62, HIGH);Serial.println("2");}
     if(n6==1){digitalWrite (L61, HIGH);Serial.println("1");}
     if(n6==0){digitalWrite (L60, HIGH);Serial.println("0");}
     
 
  delay(dTa);
}
Serial.println ("Einersekunden Nixie Slot fertig"); 


//Zehnersekundenpunktlandung


while(n6==neu6 && n5!=neu5){ //Wiederhole mit angezeigte Zahl mit RTC wert übereinstimmt und fahre  mit nächster Nixie weiter :)

//erst alle Zahlen auf LOW  

digitalWrite (L50, LOW);digitalWrite (L51, LOW);digitalWrite (L52, LOW);digitalWrite (L53, LOW);digitalWrite (L54, LOW);digitalWrite (L55, LOW);digitalWrite (L56, LOW);digitalWrite (L57, LOW);digitalWrite (L58, LOW);digitalWrite (L59, LOW);

if(n5!=neu5){n5--;} //Wert minus anzahl der Wiederholungen

     if(n5==9){digitalWrite (L59, HIGH);Serial.println("9");}
     if(n5==8){digitalWrite (L58, HIGH);Serial.println("8");}
     if(n5==7){digitalWrite (L57, HIGH);Serial.println("7");}
     if(n5==6){digitalWrite (L56, HIGH);Serial.println("6");}
     if(n5==5){digitalWrite (L55, HIGH);Serial.println("5");}
     if(n5==4){digitalWrite (L54, HIGH);Serial.println("4");}
     if(n5==3){digitalWrite (L53, HIGH);Serial.println("3");}
     if(n5==2){digitalWrite (L52, HIGH);Serial.println("2");}
     if(n5==1){digitalWrite (L51, HIGH);Serial.println("1");}
     if(n5==0){digitalWrite (L50, HIGH);Serial.println("0");}
     

 
  delay(dTa);
}
Serial.println ("Zehnersekunden Nixie Slot fertig"); 

//Einerminutenpunktlandung

while(n6==neu6 && n5==neu5 && n4!=neu4){ //Wiederhole mit angezeigte Zahl mit RTC wert übereinstimmt und fahre  mit nächster Nixie weiter :)

//erst alle Zahlen auf LOW  

digitalWrite (L40, LOW);digitalWrite (L41, LOW);digitalWrite (L42, LOW);digitalWrite (L43, LOW);digitalWrite (L44, LOW);digitalWrite (L45, LOW);digitalWrite (L46, LOW);digitalWrite (L47, LOW);digitalWrite (L48, LOW);digitalWrite (L49, LOW);

 if(n4!=neu4){n4--;} //Wert minus anzahl der Wiederholungen
     if(n4==9){digitalWrite (L49, HIGH);Serial.println("9");}
     if(n4==8){digitalWrite (L48, HIGH);Serial.println("8");}
     if(n4==7){digitalWrite (L47, HIGH);Serial.println("7");}
     if(n4==6){digitalWrite (L46, HIGH);Serial.println("6");}
     if(n4==5){digitalWrite (L45, HIGH);Serial.println("5");}
     if(n4==4){digitalWrite (L44, HIGH);Serial.println("4");}
     if(n4==3){digitalWrite (L43, HIGH);Serial.println("3");}
     if(n4==2){digitalWrite (L42, HIGH);Serial.println("2");}
     if(n4==1){digitalWrite (L41, HIGH);Serial.println("1");}
     if(n4==0){digitalWrite (L40, HIGH);Serial.println("0");}
     
  delay(dTa);
}
Serial.println ("Einerminuten Nixie Slot fertig");

//Zehnerminutenpunktlandung

while(n6==neu6 && n5==neu5 && n4==neu4 && n3!=neu3){ //Wiederhole mit angezeigte Zahl mit RTC wert übereinstimmt und fahre  mit nächster Nixie weiter :)

//erst alle Zahlen auf LOW  

digitalWrite (L30, LOW);digitalWrite (L31, LOW);digitalWrite (L32, LOW);digitalWrite (L33, LOW);digitalWrite (L34, LOW);digitalWrite (L35, LOW);digitalWrite (L36, LOW);digitalWrite (L37, LOW);digitalWrite (L38, LOW);digitalWrite (L39, LOW);

if(n3!=neu3){n3--;} //Wert minus anzahl der Wiederholungen

     if(n3==9){digitalWrite (L39, HIGH);Serial.println("9");}
     if(n3==8){digitalWrite (L38, HIGH);Serial.println("8");}
     if(n3==7){digitalWrite (L37, HIGH);Serial.println("7");}
     if(n3==6){digitalWrite (L36, HIGH);Serial.println("6");}
     if(n3==5){digitalWrite (L35, HIGH);Serial.println("5");}
     if(n3==4){digitalWrite (L34, HIGH);Serial.println("4");}
     if(n3==3){digitalWrite (L33, HIGH);Serial.println("3");}
     if(n3==2){digitalWrite (L32, HIGH);Serial.println("2");}
     if(n3==1){digitalWrite (L31, HIGH);Serial.println("1");}
     if(n3==0){digitalWrite (L30, HIGH);Serial.println("0");}
     
  delay(dTa);
}
Serial.println ("Zehnerminuten Nixie Slot fertig"); 

//Einerstundenpunktlandung

while(n6==neu6 && n5==neu5 && n4==neu4 && n3==neu3 && n2!=neu2){ //Wiederhole mit angezeigte Zahl mit RTC wert übereinstimmt und fahre  mit nächster Nixie weiter :)

//erst alle Zahlen auf LOW  

digitalWrite (L20, LOW);digitalWrite (L21, LOW);digitalWrite (L22, LOW);digitalWrite (L23, LOW);digitalWrite (L24, LOW);digitalWrite (L25, LOW);digitalWrite (L26, LOW);digitalWrite (L27, LOW);digitalWrite (L28, LOW);digitalWrite (L29, LOW);

if(n2!=neu2){n2--;} //Wert minus anzahl der Wiederholungen

     if(n2==9){digitalWrite (L29, HIGH);Serial.println("9");}
     if(n2==8){digitalWrite (L28, HIGH);Serial.println("8");}
     if(n2==7){digitalWrite (L27, HIGH);Serial.println("7");}
     if(n2==6){digitalWrite (L26, HIGH);Serial.println("6");}
     if(n2==5){digitalWrite (L25, HIGH);Serial.println("5");}
     if(n2==4){digitalWrite (L24, HIGH);Serial.println("4");}
     if(n2==3){digitalWrite (L23, HIGH);Serial.println("3");}
     if(n2==2){digitalWrite (L22, HIGH);Serial.println("2");}
     if(n2==1){digitalWrite (L21, HIGH);Serial.println("1");}
     if(n2==0){digitalWrite (L20, HIGH);Serial.println("0");}
     
  delay(dTa);
}
Serial.println ("Einerstunden Nixie Slot fertig");

//Zehnerstundenpunktlandung

while(n6==neu6 && n5==neu5 && n4==neu4 && n3==neu3 && n2==neu2 && n1!=neu1){ //Wiederhole mit angezeigte Zahl mit RTC wert übereinstimmt und fahre  mit nächster Nixie weiter :)

//erst alle Zahlen auf LOW  

digitalWrite (L10, LOW);digitalWrite (L11, LOW);digitalWrite (L12, LOW);digitalWrite (L13, LOW);digitalWrite (L14, LOW);digitalWrite (L15, LOW);digitalWrite (L16, LOW);digitalWrite (L17, LOW);digitalWrite (L18, LOW);digitalWrite (L19, LOW);

if(n1!=neu1){n1--;} //Wert minus anzahl der Wiederholungen

     if(n1==9){digitalWrite (L19, HIGH);Serial.println("9");}
     if(n1==8){digitalWrite (L18, HIGH);Serial.println("8");}
     if(n1==7){digitalWrite (L17, HIGH);Serial.println("7");}
     if(n1==6){digitalWrite (L16, HIGH);Serial.println("6");}
     if(n1==5){digitalWrite (L15, HIGH);Serial.println("5");}
     if(n1==4){digitalWrite (L14, HIGH);Serial.println("4");}
     if(n1==3){digitalWrite (L13, HIGH);Serial.println("3");}
     if(n1==2){digitalWrite (L12, HIGH);Serial.println("2");}
     if(n1==1){digitalWrite (L11, HIGH);Serial.println("1");}
     if(n1==0){digitalWrite (L10, HIGH);Serial.println("0");}
     
  delay(dTa);
}
Serial.println ("Zehnerstunden Nixie Slot fertig"); 
Serial.print (n1);Serial.print (n2);Serial.print (".");Serial.print (n3);Serial.print (n4);Serial.print (".");Serial.print (n5);Serial.println (n6);
Serial.print ("Slotzeit");

}

//---------------------------------------------------------------------------------------------------------------------------------------------------------



void Zeiteinstellung(){

  // Die alte Zeit merken
  DateTime Einst= rtc.now();
  int E1 = Einst.hour() / 10;
  int E2 = Einst.hour() % 10;
  int E3 = Einst.minute() / 10;
  int E4 = Einst.minute() % 10;

//bestätiguns Variablen
int Z1 = 0; //B1 ursprünglich aber ist im in Binarie.h schon diffiniert
int Z2 = 0;
int Z3 = 0;
int Z4 = 0;
//Initialzeitstellung
int L4 = E4;
int L3 = E3;
int L2 = E2;
int L1 = E1;



//------------------------------------------------------------------------------------------------------------------------------
digitalWrite (L60, LOW);digitalWrite (L61, LOW);digitalWrite (L62, LOW);digitalWrite (L63, LOW);digitalWrite (L64, LOW);digitalWrite (L65, LOW);digitalWrite (L66, LOW);digitalWrite (L67, LOW);digitalWrite (L68, LOW);digitalWrite (L69, LOW);
digitalWrite (L50, LOW);digitalWrite (L51, LOW);digitalWrite (L52, LOW);digitalWrite (L53, LOW);digitalWrite (L54, LOW);digitalWrite (L55, LOW);digitalWrite (L56, LOW);digitalWrite (L57, LOW);digitalWrite (L58, LOW);digitalWrite (L59, LOW);

digitalWrite (L60, HIGH);digitalWrite (L50, HIGH); //SEKUNDEN NULL dauer Aktiv beim Einstellen

digitalWrite(LR, LOW);digitalWrite(LL, LOW); //Blink unterbrechung
   
                          
                          // Einerminuten Einstellung
delay(300);
                           while(!Z4==1){      
if(L4 > 9){L4 = 0;} //Zahlen Loop
                             digitalWrite (L40, LOW);digitalWrite (L41, LOW);digitalWrite (L42, LOW);digitalWrite (L43, LOW);digitalWrite (L44, LOW);digitalWrite (L45, LOW);digitalWrite (L46, LOW);digitalWrite (L47, LOW);digitalWrite (L48, LOW);digitalWrite (L49, LOW);
                              delay(250);
                              
                              //Zeit anzeige
                              if(L4 == 0){                       
                                digitalWrite (L40, HIGH);}
                              if(L4 == 1){
                                digitalWrite (L41, HIGH);}
                              if(L4 == 2){
                                digitalWrite (L42, HIGH);}
                              if(L4 == 3){
                                digitalWrite (L43, HIGH);}
                              if(L4 == 4){
                                digitalWrite (L44, HIGH);}
                              if(L4 == 5){
                                digitalWrite (L45, HIGH);}
                              if(L4 == 6){
                                digitalWrite (L46, HIGH);}
                              if(L4 == 7){
                                digitalWrite (L47, HIGH);}
                              if(L4 == 8){
                                digitalWrite (L48, HIGH);}
                              if(L4 == 9){
                                digitalWrite (L49, HIGH);}

                             //Zeit einstellungs bedingungen
if(L4 > 9){L4 = 0;} //Zahlen Loop

                             if((digitalRead(Button_rechts)==LOW)){delay(50);L4++;Serial.println("N4 erhöht");}   //Zeiteinstellung
                             else if((digitalRead(Button_links)==LOW)){Z4=1; delay(50);}

                              delay(250);
                            
                           } //Ende While Einerminuten Einstellung

Serial.println("Einerminute eingestellt");
//----------------------------------------------------------------------------------------------------------------------
                           // Zehnerminuten Einstellung
delay(300);
                           while(!Z3==1){      
if(L3 > 5){L3 = 0;} //Zahlen Loop                             
                          digitalWrite (L30, LOW);digitalWrite (L31, LOW);digitalWrite (L32, LOW);digitalWrite (L33, LOW);digitalWrite (L34, LOW);digitalWrite (L35, LOW);digitalWrite (L36, LOW);digitalWrite (L37, LOW);digitalWrite (L38, LOW);digitalWrite (L39, LOW);
                              delay(250);
                              //Zeit anzeige
                              if(L3 == 0){                       
                                digitalWrite (L30, HIGH);}
                              if(L3 == 1){
                                digitalWrite (L31, HIGH);}
                              if(L3 == 2){
                                digitalWrite (L32, HIGH);}
                              if(L3 == 3){
                                digitalWrite (L33, HIGH);}
                              if(L3 == 4){
                                digitalWrite (L34, HIGH);}
                              if(L3 == 5){
                                digitalWrite (L35, HIGH);}
                            

                             //Zeit einstellungs bedingungen
if(L3 > 5){L3 = 0;} //Zahlen Loop

                             if((digitalRead(Button_rechts)==LOW)){delay(50);L3++;Serial.println("N3 erhöht");}   //Zeiteinstellung
                             else if((digitalRead(Button_links)==LOW)){Z3=1; delay(50);}
                             delay(250);
                           
                           } //Ende While Zehnerminuten Einstellung         
Serial.println("Zehnerminuten eingestellt");
//----------------------------------------------------------------------------------------------------------------------

                           // Einerstunden Einstellung
delay(300);
                           while(!Z2==1){      
if(L2 > 9){L2 = 0;} //Zahlen Loop                             
                        digitalWrite (L20, LOW);digitalWrite (L21, LOW);digitalWrite (L22, LOW);digitalWrite (L23, LOW);digitalWrite (L24, LOW);digitalWrite (L25, LOW);digitalWrite (L26, LOW);digitalWrite (L27, LOW);digitalWrite (L28, LOW);digitalWrite (L29, LOW);
                              delay(250);
                              //Zeit anzeige
                              if(L2 == 0){                       
                                digitalWrite (L20, HIGH);}
                              if(L2 == 1){
                                digitalWrite (L21, HIGH);}
                              if(L2 == 2){
                                digitalWrite (L22, HIGH);}
                              if(L2 == 3){
                                digitalWrite (L23, HIGH);}
                              if(L2 == 4){
                                digitalWrite (L24, HIGH);}
                              if(L2 == 5){
                                digitalWrite (L25, HIGH);}
                              if(L2 == 6){
                                digitalWrite (L26, HIGH);}
                              if(L2 == 7){
                                digitalWrite (L27, HIGH);}
                              if(L2 == 8){
                                digitalWrite (L28, HIGH);}
                              if(L2 == 9){
                                digitalWrite (L29, HIGH);}

                             //Zeit einstellungs bedingungen
if(L2 > 9){L2 = 0;} //Zahlen Loop

                             if((digitalRead(Button_rechts)==LOW)){delay(50);L2++;Serial.println("N2 erhöht");}   //Zeiteinstellung
                             else if((digitalRead(Button_links)==LOW)){Z2=1; delay(50);}
                             delay(250);
                          
                           } //Ende While Einerstunden Einstellung         
Serial.println("Einerstunden eingestellt");
//----------------------------------------------------------------------------------------------------------------------


                           // Zehnerstunden Einstellung
delay(300);
                           while(!Z1==1){      
if(L1 > 2){L1 = 0;}
if(L2>4 && L1>1){L1=0; Z1=0;}                              
                           digitalWrite (L10, LOW);digitalWrite (L11, LOW);digitalWrite (L12, LOW);digitalWrite (L13, LOW);digitalWrite (L14, LOW);digitalWrite (L15, LOW);digitalWrite (L16, LOW);digitalWrite (L17, LOW);digitalWrite (L18, LOW);digitalWrite (L19, LOW);
                           delay(250);
                              //Zeit anzeige
                              if(L1 == 0){                       
                                digitalWrite (L10, HIGH);}
                              if(L1 == 1){
                                digitalWrite (L11, HIGH);}
                              if(L1 == 2){
                                digitalWrite (L12, HIGH);}
                              

                             //Zeit einstellungs bedingungen
if(L1 > 2){L1 = 0;} //Zahlen Loop
if(L2>4 && L1>1){L1=0; Z1=0;} 


                             if(digitalRead(Button_rechts)== LOW){delay(50);L1++;Serial.println("N1 erhöht");}   //Zeiteinstellung
                             else if(digitalRead(Button_links)== LOW){Z1=1; delay(50);}
                             delay(250);
                            
                           } //Ende While Zehnerstunden Einstellung         


if(L2>4 && L1>1){L1==0; while(!Z1==1);}   //verhindern von ungültigen zahlen



Serial.println("Zehnerstunden eingestellt");




//----------------------------------------------------------------------------------------------------------------------
//Einstellung wurde beendet--------------------------------------------------------------------------

//eingestellte zeit

Serial.print(L1);Serial.print(L2);Serial.print(".");Serial.print(L3);Serial.println(L4);


//Überschreiber der RTC Zeit mit dem gewünschten Wert-------------------------------------------------
int finaleminute = (L1*10)+L2;
int finalestunde = (L3*10)+L4;
rtc.adjust(DateTime(2024,1,1,finaleminute,finalestunde,0));
Serial.print("Zeit eingestellt");


delay(500);
Slotshuffel();
  
}

//-----------------------------------------------------------------------------------------------------------------


void Abbrennshuffel() {

digitalWrite (L10, LOW);digitalWrite (L11, LOW);digitalWrite (L12, LOW);digitalWrite (L13, LOW);digitalWrite (L14, LOW);digitalWrite (L15, LOW);digitalWrite (L16, LOW);digitalWrite (L17, LOW);digitalWrite (L18, LOW);digitalWrite (L19, LOW);
digitalWrite (L20, LOW);digitalWrite (L21, LOW);digitalWrite (L22, LOW);digitalWrite (L23, LOW);digitalWrite (L24, LOW);digitalWrite (L25, LOW);digitalWrite (L26, LOW);digitalWrite (L27, LOW);digitalWrite (L28, LOW);digitalWrite (L29, LOW);
digitalWrite (L30, LOW);digitalWrite (L31, LOW);digitalWrite (L32, LOW);digitalWrite (L33, LOW);digitalWrite (L34, LOW);digitalWrite (L35, LOW);digitalWrite (L36, LOW);digitalWrite (L37, LOW);digitalWrite (L38, LOW);digitalWrite (L39, LOW);
digitalWrite (L40, LOW);digitalWrite (L41, LOW);digitalWrite (L42, LOW);digitalWrite (L43, LOW);digitalWrite (L44, LOW);digitalWrite (L45, LOW);digitalWrite (L46, LOW);digitalWrite (L47, LOW);digitalWrite (L48, LOW);digitalWrite (L49, LOW);
digitalWrite (L50, LOW);digitalWrite (L51, LOW);digitalWrite (L52, LOW);digitalWrite (L53, LOW);digitalWrite (L54, LOW);digitalWrite (L55, LOW);digitalWrite (L56, LOW);digitalWrite (L57, LOW);digitalWrite (L58, LOW);digitalWrite (L59, LOW);
digitalWrite (L60, LOW);digitalWrite (L61, LOW);digitalWrite (L62, LOW);digitalWrite (L63, LOW);digitalWrite (L64, LOW);digitalWrite (L65, LOW);digitalWrite (L66, LOW);digitalWrite (L67, LOW);digitalWrite (L68, LOW);digitalWrite (L69, LOW);

delay(250);
                                                                                                        


digitalWrite (LL, HIGH);
digitalWrite (LR, HIGH);

digitalWrite (L10, HIGH);
digitalWrite (L20, HIGH);
digitalWrite (L30, HIGH);
digitalWrite (L40, HIGH);
digitalWrite (L50, HIGH);
digitalWrite (L60, HIGH);

delay (1900);

digitalWrite (L10, LOW);
digitalWrite (L20, LOW);
digitalWrite (L30, LOW);
digitalWrite (L40, LOW);
digitalWrite (L50, LOW);
digitalWrite (L60, LOW);


delay (100);


digitalWrite (L11, HIGH);
digitalWrite (L21, HIGH);
digitalWrite (L31, HIGH);
digitalWrite (L41, HIGH);
digitalWrite (L51, HIGH);
digitalWrite (L61, HIGH);

delay (1900);

digitalWrite (L11, LOW);
digitalWrite (L21, LOW);
digitalWrite (L31, LOW);
digitalWrite (L41, LOW);
digitalWrite (L51, LOW);
digitalWrite (L61, LOW);

delay (100);

digitalWrite (L12, HIGH);
digitalWrite (L22, HIGH);
digitalWrite (L32, HIGH);
digitalWrite (L42, HIGH);
digitalWrite (L52, HIGH);
digitalWrite (L62, HIGH);

delay (1900);

digitalWrite (L12, LOW);
digitalWrite (L22, LOW);
digitalWrite (L32, LOW);
digitalWrite (L42, LOW);
digitalWrite (L52, LOW);
digitalWrite (L62, LOW);


delay (100);

digitalWrite (L13, HIGH);
digitalWrite (L23, HIGH);
digitalWrite (L33, HIGH);
digitalWrite (L43, HIGH);
digitalWrite (L53, HIGH);
digitalWrite (L63, HIGH);

delay (1900);

digitalWrite (L13, LOW);
digitalWrite (L23, LOW);
digitalWrite (L33, LOW);
digitalWrite (L43, LOW);
digitalWrite (L53, LOW);
digitalWrite (L63, LOW);

delay (100);

digitalWrite (L14, HIGH);
digitalWrite (L24, HIGH);
digitalWrite (L34, HIGH);
digitalWrite (L44, HIGH);
digitalWrite (L54, HIGH);
digitalWrite (L64, HIGH);



delay (1900);

digitalWrite (L14, LOW);
digitalWrite (L24, LOW);
digitalWrite (L34, LOW);
digitalWrite (L44, LOW);
digitalWrite (L54, LOW);
digitalWrite (L64, LOW);

delay (100);

digitalWrite (L15, HIGH);
digitalWrite (L25, HIGH);
digitalWrite (L35, HIGH);
digitalWrite (L45, HIGH);
digitalWrite (L55, HIGH);
digitalWrite (L65, HIGH);

delay (1900);

digitalWrite (L15, LOW);
digitalWrite (L25, LOW);
digitalWrite (L35, LOW);
digitalWrite (L45, LOW);
digitalWrite (L55, LOW);
digitalWrite (L65, LOW);

delay (100);

digitalWrite (L16, HIGH);
digitalWrite (L26, HIGH);
digitalWrite (L36, HIGH);
digitalWrite (L46, HIGH);
digitalWrite (L56, HIGH);
digitalWrite (L66, HIGH);

delay (1900);

digitalWrite (L16, LOW);
digitalWrite (L26, LOW);
digitalWrite (L36, LOW);
digitalWrite (L46, LOW);
digitalWrite (L56, LOW);
digitalWrite (L66, LOW);

delay (100);

digitalWrite (L17, HIGH);
digitalWrite (L27, HIGH);
digitalWrite (L37, HIGH);
digitalWrite (L47, HIGH);
digitalWrite (L57, HIGH);
digitalWrite (L67, HIGH);

delay (1900);

digitalWrite (L17, LOW);
digitalWrite (L27, LOW);
digitalWrite (L37, LOW);
digitalWrite (L47, LOW);
digitalWrite (L57, LOW);
digitalWrite (L67, LOW);

delay (100);

digitalWrite (L18, HIGH);
digitalWrite (L28, HIGH);
digitalWrite (L38, HIGH);
digitalWrite (L48, HIGH);
digitalWrite (L58, HIGH);
digitalWrite (L68, HIGH);

delay (1900);

digitalWrite (L18, LOW);
digitalWrite (L28, LOW);
digitalWrite (L38, LOW);
digitalWrite (L48, LOW);
digitalWrite (L58, LOW);
digitalWrite (L68, LOW);


delay (100);

digitalWrite (L19, HIGH);
digitalWrite (L29, HIGH);
digitalWrite (L39, HIGH);
digitalWrite (L49, HIGH);
digitalWrite (L59, HIGH);
digitalWrite (L69, HIGH);

delay (1900);

digitalWrite (L19, LOW);
digitalWrite (L29, LOW);
digitalWrite (L39, LOW);
digitalWrite (L49, LOW);
digitalWrite (L59, LOW);
digitalWrite (L69, LOW);

digitalWrite (LL, LOW);
digitalWrite (LR, LOW);

delay (100);

}
