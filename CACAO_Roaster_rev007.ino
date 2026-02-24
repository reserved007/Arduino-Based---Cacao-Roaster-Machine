#include "max6675.h"
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 20 chars and 4 line display

const int SetSW = A0;
const int NextSw = A1;
const int UpSw = A2;
const int DownSw = A3;


int thermoDO = 3;
int thermoCS = 4;
int thermoCLK = 5;
int SSR1 = 12;
int relay1 = A8;

int YelLED = 10;
int BluLED = 11;
int RedLED = 8;
int GrnLED = 9;



MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);


int buttonState1;                     // the current reading from the input pin
int lastButtonState1 = LOW;           // the previous reading from the input pin
int buttonState2;                     // the current reading from the input pin
int lastButtonState2 = LOW;           // the previous reading from the input pin
int buttonState3;                     // the current reading from the input pin
int lastButtonState3 = LOW;           // the previous reading from the input pin
int buttonState4;                     // the current reading from the input pin
int lastButtonState4 = LOW;           // the previous reading from the input pin


// milliseconds, will quickly become a bigger number than can be stored in an int.
unsigned long lastDebounceTime1 = 0;  // the last time the output pin was toggled
unsigned long debounceDelay1 = 50;    // the debounce time; increase if the output flickers
unsigned long lastDebounceTime2 = 0;  // the last time the output pin was toggled
unsigned long debounceDelay2 = 50;    // the debounce time; increase if the output flickers
unsigned long lastDebounceTime3 = 0;  // the last time the output pin was toggled
unsigned long debounceDelay3 = 50;    // the debounce time; increase if the output flickers
unsigned long lastDebounceTime4 = 0;  // the last time the output pin was toggled
unsigned long debounceDelay4 = 50;    // the debounce time; increase if the output flickers



float tim; //
int i;
int n1,n2,n3,n4,n5;
extern volatile unsigned long timer0_millis;
bool debug = false;

bool schedule_start = false;
bool week_set = false;
bool day_set = false;
bool hour_set = false;
bool min_set = false;
bool sec_set = false;

bool start = false;
bool   set = false; 
/* Memory storage */
int addr1 = 0;
int addr2 = 2;
int addr3 = 4;
int addr4 = 6;
int addr5 = 8;
int addr6 = 10;

bool cooling = false;
bool roasting1 = false;
bool roasting2 = false;
bool roasting3 = false;

bool init_start =false;
bool emg = false;
int temp1 = 240;
int temp2 = 190;
int time1 = 15;
int time2 = 45;
void setup() {
  // put your setup code here, to run once:
  pinMode(SetSW,INPUT_PULLUP);
  pinMode(NextSw,INPUT_PULLUP);
  pinMode(UpSw,INPUT_PULLUP);
  pinMode(DownSw,INPUT_PULLUP);
  pinMode(YelLED,OUTPUT);
  pinMode(BluLED,OUTPUT);
  pinMode(RedLED,OUTPUT);
  pinMode(GrnLED,OUTPUT);
  pinMode(SSR1,OUTPUT);
  pinMode(relay1,OUTPUT);
  //digitalWrite(YelLED,HIGH);
  //digitalWrite(BluLED,HIGH);
  //digitalWrite(RedLED,HIGH);
  //digitalWrite(GrnLED,HIGH);
  //digitalWrite(relay1,HIGH);
  //digitalWrite(SSR1,HIGH);
  digitalWrite(YelLED,HIGH);
  digitalWrite(RedLED,HIGH);
  digitalWrite(GrnLED,HIGH);
  digitalWrite(relay1,LOW);
  digitalWrite(SSR1,LOW);  
  Serial.begin(9600);
  lcd.init();                      // initialize the lcd 
  lcd.backlight();
  lcd.clear();    
  delay(2000);
  lcd.setCursor(0, 0);
  lcd.print("CACAO ROASTING");
  lcd.setCursor(0, 1);
  lcd.print("MACHINE");
  delay(2000);
  lcd.clear();    
  init_start = true;
  digitalWrite(BluLED,LOW);




}

void loop() {
  // put your main code here, to run repeatedly:
  //  if(start & !schedule_start){
    if(init_start){
        lcd.setCursor(0, 0);
        lcd.print("TEMP:");
        lcd.print(thermocouple.readCelsius());
        lcd.print((char)223);
        lcd.print("C");
        digitalWrite(BluLED,LOW);
        digitalWrite(relay1,LOW);
        digitalWrite(YelLED,HIGH);
    }
    
    
    
    if(!emg & start & roasting1 | roasting2 | roasting3){
/*
  Serial.print("C = "); 
  Serial.print(thermocouple.readCelsius());
  Serial.print(" F = ");
  Serial.println(thermocouple.readFahrenheit());
*/
      
        
        int Seconds = ( millis()/1000 );
        int Minutes = ( millis()/1000 ) / 60;
        int Hours = ( ( millis()/1000 ) / 60 ) / 60;

        
        lcd.setCursor(0, 0);
        lcd.print("TEMP:");
        lcd.print(thermocouple.readCelsius());
        lcd.print((char)223);
        lcd.print("C");

        if(roasting1){
         if(thermocouple.readCelsius()>temp1){
            digitalWrite(SSR1,LOW); // oFF 
          
         }else if(thermocouple.readCelsius()<temp1){
            digitalWrite(SSR1,HIGH); // oFF         
         }

        if(Minutes >= time1){
          digitalWrite(relay1,LOW); //motor OFF only
          delay(500);
          digitalWrite(SSR1,LOW); // oFF         
          delay(500);
          digitalWrite(GrnLED,LOW);
          digitalWrite(YelLED,HIGH);
          digitalWrite(BluLED,HIGH);
 

            lcd.setCursor(0, 1);
            lcd.print("ROAST TIME:");
            lcd.print("END!!");

//            init_start=true;
            roasting1 = false;
            roasting2 = false;
            roasting3 = false;
            cooling = false;
            emg = false;
            
         }else{
          digitalWrite(relay1,HIGH); //motor ON only
          digitalWrite(BluLED,HIGH);
          digitalWrite(GrnLED,HIGH);
          lcd.setCursor(0, 1);
          lcd.print("ROAST(");
          lcd.print(time1);
          lcd.print(")");
          lcd.print(":");
          lcd.print(Minutes);
          lcd.print(" min");
          digitalWrite(YelLED,LOW);
        }
     
        
        }else if(roasting2){
             if(thermocouple.readCelsius()>temp2){
                digitalWrite(SSR1,LOW); // oFF 
              
             }else if(thermocouple.readCelsius()<temp2){
                digitalWrite(SSR1,HIGH); // oFF         
             }
    
            if(Minutes >= time2){
              if(!roasting3){
                digitalWrite(relay1,LOW); //motor OFF only
                delay(500);
                digitalWrite(SSR1,LOW); // oFF         
                delay(500);
                digitalWrite(GrnLED,LOW);
                digitalWrite(YelLED,HIGH);
                digitalWrite(BluLED,HIGH);
                lcd.setCursor(0, 1);
                lcd.print("ROAST TIME:");
                lcd.print("END!!");
              }
    //            init_start=true;
                roasting1 = false;
                if(roasting3){
                  roasting1 = true;
                  roasting2 = false;            
                }
                roasting2 = false;
                cooling = false;
                emg = false;
             }
            else{
              digitalWrite(relay1,HIGH); //motor ON only
              digitalWrite(BluLED,HIGH);
              digitalWrite(GrnLED,HIGH);
              lcd.setCursor(0, 1);
              lcd.print("ROAST(");
              lcd.print(time2);
              lcd.print(")");
              lcd.print(":");
              lcd.print(Minutes);
              lcd.print(" min");
              digitalWrite(YelLED,LOW);
            }
              
        }
        
 
 /*       
        lcd.setCursor(0, 1);           
        lcd.print("SetTime:");
        //lcd.setCursor(9, 1);
        lcd.print(n1);
        //lcd.setCursor(11, 1);
        lcd.print(":");
        //lcd.setCursor(12, 1);
        lcd.print(n2);
        //lcd.setCursor(14, 1);
        lcd.print(":");
        //lcd.setCursor(15, 1);
        lcd.print(n3);
*/

        
        
    }

    if(!emg & start & cooling){

  
        lcd.setCursor(0, 0);
        lcd.print("TEMP:");
        lcd.print(thermocouple.readCelsius());
        lcd.print((char)223);
        lcd.print("C");

        int Seconds = ( millis()/1000 );
        int Minutes = ( millis()/1000 ) / 60;
        int Hours = ( ( millis()/1000 ) / 60 ) / 60;

        if(Seconds >= 15){
            digitalWrite(BluLED,HIGH);
            digitalWrite(YelLED,HIGH);
            digitalWrite(GrnLED,LOW);
            digitalWrite(relay1,LOW);
            lcd.setCursor(0, 1);
            lcd.print("COOLING:");
            lcd.print("END!! ");
            roasting1 = false;
            roasting2 = false;
            roasting3 = false;
            cooling =false;  
        }else{
            digitalWrite(relay1,HIGH);
            digitalWrite(BluLED,HIGH);
            lcd.setCursor(0, 1);
            lcd.print("COOLING:");
            lcd.print(Seconds);
            lcd.print(" Sec");
            digitalWrite(YelLED,LOW);

        }

      
    }
    
    if(!start & emg){
        digitalWrite(relay1,LOW);
        digitalWrite(SSR1,LOW);
        digitalWrite(RedLED,LOW);
        delay(500);
        digitalWrite(GrnLED,HIGH);
        digitalWrite(YelLED,HIGH);
        digitalWrite(BluLED,HIGH);
        lcd.setCursor(0, 1);
        lcd.print("EMG STOP!!!!");
        
    }

  int reading1 = digitalRead(SetSW);
  int reading2 = digitalRead(NextSw);
  int reading3 = digitalRead(UpSw);
  int reading4 = digitalRead(DownSw); 

  if (reading1 != lastButtonState1) {
    lastDebounceTime1 = millis();

  }

/*SAVED Button*/

  if ((millis() - lastDebounceTime1) > debounceDelay1) {
    if (reading1 != buttonState1) {
      buttonState1 = reading1;

        if (buttonState1 == LOW) {
          i++;
          if(3<i)i=1;
          if(i==1){
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Roasting-1");
            lcd.print(":240");
            lcd.print((char)223);
            lcd.print("C");
            lcd.setCursor(0, 1);
            lcd.print("Time: 15 min");
            digitalWrite(SSR1,LOW); // oFF 
            digitalWrite(relay1,LOW); // oFF 
            init_start=false;
            roasting1 = false;
            roasting2 = false;
            roasting3 = false;
            cooling = false;
            emg = false;
        }else if(i==2){
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Roasting-2");
            lcd.print(":190");
            lcd.print((char)223);
            lcd.print("C");
            lcd.setCursor(0, 1);
            lcd.print("Time: 45 min");
            digitalWrite(SSR1,LOW); // oFF 
            digitalWrite(relay1,LOW); // oFF 
            init_start=false;
            roasting1 = false;
            roasting2 = false;
            roasting3 = false;
            cooling = false;
            emg = false;
          }else if(i==3){
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Full Cycle");
            lcd.print(":190");
            lcd.print((char)223);
            lcd.print("C");
            lcd.setCursor(0, 1);
            lcd.print("Time: 60 min");
            digitalWrite(SSR1,LOW); // oFF 
            digitalWrite(relay1,LOW); // oFF 
            init_start=false;
            roasting1 = false;
            roasting2 = false;
            roasting3 = false;
            cooling = false;
            emg = false;
          }
        }
    }
  }

/*NEXT Button*/
  if (reading2 != lastButtonState2) {
    lastDebounceTime2 = millis();

  }

    if ((millis() - lastDebounceTime2) > debounceDelay2) {
    if (reading2 != buttonState2) {
      buttonState2 = reading2;

      if (buttonState2 == LOW) {
    
        i=4;
        if(i ==4 ){    
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Cooling");
          digitalWrite(SSR1,LOW); // oFF 
          digitalWrite(relay1,LOW); // oFF 
          init_start=false;
          roasting1 = false;
          roasting2 = false;
          cooling = false;
          emg = false;

        }
      }
    }
  }

  /*(+) Button*/
  if (reading3 != lastButtonState3) {
    // reset the debouncing timer
    lastDebounceTime3 = millis();

  }

  if ((millis() - lastDebounceTime3) > debounceDelay3) {
    if (reading3 != buttonState3) {
      buttonState3 = reading3;

      if (buttonState3 == LOW) {
        if(i ==1 ){
          start = true;    
          roasting1 = true;
          temp1 = 240;
          time1 =15;
          emg = false;
          Serial.println("Roasting1");
          lcd.clear();
          timer0_millis=0;
        }else if(i==2){
          start = true;    
          roasting2 = true;
          temp1 = 190;
          time1 =45;
          emg = false;
          Serial.println("Roasting2");
          lcd.clear();
          timer0_millis=0;          
        }else if(i==3){
          start = true;    
          roasting3 = true;
          roasting2 = true;
          temp1 = 240;
          temp2 = 190;
          time1 = 15;
          time2 = 45;
          emg = false;
          Serial.println("FullCycle");
          lcd.clear();
          timer0_millis=0;         
        }else if( i==4){
          start = true;
          cooling = true;
          emg = false;
          Serial.println("Cooling");
          lcd.clear();
          timer0_millis=0;
        }else{
          start = false;
          roasting1 = false;
          roasting2 = false;
          roasting3 = false;
          cooling = false;
          emg = false;
          lcd.clear();
          timer0_millis=0;
         // init_start =true;
        }
      }
    }
  }

  /*(-) Button*/

  if (reading4 != lastButtonState4) {
    // reset the debouncing timer
    lastDebounceTime4 = millis();

  }

  if ((millis() - lastDebounceTime4) > debounceDelay4) {
    if (reading4 != buttonState4) {
      buttonState4 = reading4;

        if (buttonState4 == LOW) {
          /*EMG SW*/
          lcd.clear();
          emg = true;
          start = false;
          roasting1 = false;
          roasting2 = false;
          roasting3 = false;
          cooling = false;
          init_start =false;
        }           

      }
    }


  lastButtonState1 = reading1;
  lastButtonState2 = reading2;
  lastButtonState3 = reading3;
  lastButtonState4 = reading4;

    delay(250);

}
