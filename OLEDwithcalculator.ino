#include <U8g2lib.h>
#include <WiFi.h>
#include <WebServer.h>
#include "time.h"

// Flux Garage Eye Libraries
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <FluxGarage_RoboEyes.h>
//#include "SpaceTrashCore.h"
//#include "SpaceTrash.h"
// Display declaration
//U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
//
// ====================
// OLED for Menu
// ====================
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

// Flux Garage Eye OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SH1106G fluxDisplay(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RoboEyes<Adafruit_SH1106G> roboEyes(fluxDisplay);

// ====================
// Buttons
// ====================
#define BTN_UP     32
#define BTN_DOWN   33
#define BTN_SELECT 14
#define BTN_BACK   27
#define BTN_LEFT   13
#define BTN_RIGHT  12

// Buzzer & LED
#define BUZZER_PIN 25
#define LED_PIN    2

// ====================
// Menu Items
// ====================
const char* menuItems[] = {
  "WiFi Scan",
  "WiFi Connect",
  "Clock",
  "About",
  "Sound Test",
  "Game",
  "Web Input",
  "LED Toggle",
  "Flux Eye",
  "Calculator"

  
};
int menuSize = sizeof(menuItems)/sizeof(menuItems[0]);
int selected = 0;
int topItem = 0;
const int visibleItems = 4;

// ====================
// WiFi
// ====================
const char* ssid = "Farhan";
const char* password = "farhan2106";

// ====================
// NTP
// ====================
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 21600;
const int daylightOffset_sec = 0;

// ====================
// Web Server
// ====================
WebServer server(80);
String inputText = "";
bool inWebInput = false;
bool ledState = false;

// ====================
// Global
// ====================
bool screenActive = false; // menu LEFT/RIGHT only when no screen active

// ====================
// Helper: Beep
// ====================
void beep(int t=100){
  tone(BUZZER_PIN,1000,t);
}

// ====================
// Draw Menu
// ====================
void drawMenu() {
  display.clearBuffer();
  display.setFont(u8g2_font_ncenB08_tr);
  for(int i=0;i<visibleItems;i++){
    int idx = topItem + i;
    if(idx>=menuSize) break;
    if(idx==selected){
      display.setDrawColor(1);
      display.drawBox(0,i*16,128,16);
      display.setDrawColor(0);
    } else display.setDrawColor(1);
    display.drawStr(2,i*16+12,menuItems[idx]);
  }
  display.sendBuffer();
}

// ====================
// Centered Screen
// ====================
void showScreen(const String &txt, int ms=1000){
  display.clearBuffer();
  display.setFont(u8g2_font_ncenB08_tr);
  int16_t w = display.getStrWidth(txt.c_str());
  display.drawStr((128-w)/2,32,txt.c_str());
  display.sendBuffer();
  delay(ms);
}

// ====================
// WiFi Scan
// ====================
void wifiScanScreen(){
  int networks = WiFi.scanNetworks();
  if(networks==0){
    showScreen("No WiFi Found",2000);
    return;
  }
  int topNet = 0;
  int selNet = 0;
  while(true){
    display.clearBuffer();
    display.setFont(u8g2_font_ncenB08_tr);
    for(int i=0;i<visibleItems;i++){
      int idx = topNet + i;
      if(idx>=networks) break;
      if(idx==selNet){
        display.setDrawColor(1);
        display.drawBox(0,i*16,128,16);
        display.setDrawColor(0);
      } else display.setDrawColor(1);
      display.drawStr(2,i*16+12,WiFi.SSID(idx).c_str());
    }
    display.sendBuffer();

    if(!digitalRead(BTN_UP)){ selNet--; if(selNet<0) selNet=0; if(selNet<topNet) topNet=selNet; beep(50); delay(200);}
    if(!digitalRead(BTN_DOWN)){ selNet++; if(selNet>=networks) selNet=networks-1; if(selNet>=topNet+visibleItems) topNet=selNet-visibleItems+1; beep(50); delay(200);}
    if(!digitalRead(BTN_BACK)) break;
    delay(50);
  }
}

// ====================
// WiFi Connect
// ====================
bool wifiConnectScreen(){
  showScreen("Connecting WiFi...",1000);
  WiFi.begin(ssid,password);
  int count=0;
  while(WiFi.status()!=WL_CONNECTED && count<20){
    delay(500); count++;
    String msg="Connecting"; for(int i=0;i<count%4;i++) msg+=".";
    showScreen(msg,200);
  }
  if(WiFi.status()==WL_CONNECTED){
    String ip = WiFi.localIP().toString();
    showScreen("WiFi Connected!",1000);
    showScreen("IP: "+ip,2000);
    return true;
  } else {
    showScreen("Connect Failed",2000);
    return false;
  }
}

// ====================
// Clock
// ====================
void clockScreen(){
  if(WiFi.status()!=WL_CONNECTED){
    showScreen("WiFi not connected",2000);
    return;
  }
  screenActive = true;
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  struct tm timeinfo;
  for(int i=0;i<10;i++){
    if(!getLocalTime(&timeinfo)){
      showScreen("Time Error",1000); screenActive=false; return;
    }
    char t[20]; sprintf(t,"%02d:%02d:%02d",timeinfo.tm_hour,timeinfo.tm_min,timeinfo.tm_sec);
    display.clearBuffer();
    display.setDrawColor(0); display.drawBox(0,0,128,64);
    display.setDrawColor(1);
    display.setFont(u8g2_font_ncenB08_tr);
    int16_t w = display.getStrWidth(t);
    display.drawStr((128-w)/2,32,t);
    display.setFont(u8g2_font_5x7_tr); display.drawStr(2,63,"B");
    display.sendBuffer();
    if(!digitalRead(BTN_BACK)) break;
    delay(1000);
  }
  screenActive = false;
}

// ====================
// Sound Test
// ====================
void soundTest(){
  showScreen("Sound Test",1000);
  tone(BUZZER_PIN,1000,500);
  delay(1000);
}
void startupLoadingWithTone() {
  // লোডিং বার বা স্ট্যাটাস
  const char* loadingSteps[] = {"Starting.", "Starting..", "Starting..."};
  int numSteps = 3;

  // মেলোডি ফ্রিকোয়েন্সি (Hz)
  int melody[] = {440, 550, 660, 880}; // A4, C#5, E5, A5
  int notes = sizeof(melody) / sizeof(melody[0]);

  for(int i=0;i<5;i++){ // 5 বার পুনরাবৃত্তি
    // স্ক্রিনে দেখানো
    for(int j=0;j<numSteps;j++){
      display.clearBuffer();
      display.setFont(u8g2_font_ncenB08_tr);
      int16_t w = display.getStrWidth(loadingSteps[j]);
      display.drawStr((128-w)/2,32,loadingSteps[j]);
      display.sendBuffer();

      // সাউন্ড বাজানো
      tone(BUZZER_PIN, melody[j%notes], 200); // 200 ms বাজানো
      delay(250); // সাউন্ড এবং ডিপ্লে মিলিয়ে
    }
  }

  // শেষের বার দেখানো
  display.clearBuffer();
  display.setFont(u8g2_font_ncenB08_tr);
  const char* doneText = "Ready!";
  int16_t w = display.getStrWidth(doneText);
  display.drawStr((128-w)/2,32,doneText);
  display.sendBuffer();
  tone(BUZZER_PIN, 1000, 400); // শেষ টোন
  delay(400);
}

// ====================
// Game
// ====================
void gameScreen(){
  int score=0;
  unsigned long start=millis();
  screenActive = true;
  while(millis()-start<5000){
    display.clearBuffer();
    display.setDrawColor(0); display.drawBox(0,0,128,64);
    display.setDrawColor(1);
    display.setFont(u8g2_font_ncenB08_tr);
    display.drawStr(10,32,"Press SELECT!");
    display.setFont(u8g2_font_5x7_tr); display.drawStr(2,63,"B");
    display.sendBuffer();
    if(!digitalRead(BTN_SELECT)){ score++; beep(50); delay(200);}
    if(!digitalRead(BTN_BACK)) break;
  }
  display.clearBuffer(); display.setDrawColor(0); display.drawBox(0,0,128,64);
  display.setDrawColor(1); display.setFont(u8g2_font_ncenB08_tr);
  String sc = "Score: " + String(score);
  int16_t w = display.getStrWidth(sc.c_str());
  display.drawStr((128-w)/2,32,sc.c_str());
  display.sendBuffer(); delay(2000);
  screenActive = false;
}

// ====================
// LED Toggle
// ====================
void ledToggleScreen(){
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState);
  showScreen(ledState?"LED ON":"LED OFF",1000);
}

// ====================
// Web Input
// ====================
void webInputScreen(){
  if(WiFi.status()!=WL_CONNECTED){
    showScreen("WiFi not connected",2000);
    return;
  }
  screenActive = true;
  inputText = "";
  inWebInput = true;

  server.on("/", [](){
    String html = "<html><body>"
                  "<h3>Type Text:</h3>"
                  "<input type='text' id='txt' onkeyup='fetch(`/update?txt=${encodeURIComponent(this.value)}`)'>"
                  "</body></html>";
    server.send(200,"text/html",html);
  });

  server.on("/update", [](){
    if(server.hasArg("txt")){
      inputText = server.arg("txt");
    }
    server.send(200,"text/plain","OK");
  });

  server.begin();
  String ip = WiFi.localIP().toString();
  showScreen("Open Browser",2000);
  showScreen("IP: "+ip,2000);

  unsigned long lastUpdate = 0;
  while(inWebInput){
    server.handleClient();

    if(!digitalRead(BTN_BACK)){  // Back pressed
      inWebInput = false;
      break;
    }

    if(millis() - lastUpdate > 100){
      lastUpdate = millis();
      display.clearBuffer();
      display.setDrawColor(0); // black background
      display.drawBox(0,0,128,64);
      display.setDrawColor(1); 
      display.setFont(u8g2_font_ncenB08_tr); // menu font

      String txt = inputText;
      if(txt.length() > 16) txt = txt.substring(txt.length()-16);

      int16_t w = display.getStrWidth(txt.c_str());
      display.drawStr((128-w)/2,32,txt.c_str());

      // Back indicator
      display.setFont(u8g2_font_5x7_tr);
      display.drawStr(2,63,"B");

      display.sendBuffer();
    }
    delay(10);
  }

  server.stop();
  screenActive = false;
}

// ====================
// Flux Garage Eye Screen
// ====================
void fluxEyeScreen(){
  showScreen("Flux Eye Active",1000);

  // Initialize Flux Eye if first time
  static bool fluxInitialized = false;
  if(!fluxInitialized){
    fluxDisplay.begin(0x3C, true);
    roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 60);
    roboEyes.setAutoblinker(ON,3,2);
    roboEyes.setIdleMode(ON,2,2);
    fluxInitialized = true;
  }

  screenActive = true;
  bool inFlux = true;
  while(inFlux){
    roboEyes.update();

    if(!digitalRead(BTN_UP)){
    roboEyes.setMood(ANGRY);
    beep(50); delay(300);
    }
    if(!digitalRead(BTN_DOWN)){
    roboEyes.setMood(TIRED);
    beep(50); delay(300);
    }
    if(!digitalRead(BTN_SELECT)){
      roboEyes.setMood(DEFAULT);
      beep(100); delay(300);
    }
    if(!digitalRead(BTN_BACK)){
      inFlux = false; // exit to menu
      beep(50); delay(300);
      break;
    }
    
  }
  screenActive = false;
}

// ====================
// Calculator Option for Main Menu
// ====================
const char* calcItems[] = {
  "0","1","2","3","4",
  "5","6","7","8","9",
  ".","+","-","*","/",
  "DEL","OK"
};
const int calcSize = sizeof(calcItems)/sizeof(calcItems[0]);

int cursorPos = 0;
String calcInput = "";

// Draw calculator
void drawCalculatorScreen() {
  display.clearBuffer();

  // Draw input line
  display.setFont(u8g2_font_5x7_tr);
  display.setDrawColor(1);
  display.drawBox(0,0,128,12); // input background
  display.setDrawColor(0);
  String txt = calcInput;
  if(txt.length()>16) txt = txt.substring(txt.length()-16); // last 16 chars
  display.drawStr(2,10,txt.c_str());

  // Draw buttons 5 items per row
  display.setFont(u8g2_font_ncenB08_tr);
  const int cols = 5;
  const int btnWidth = 24;
  const int btnHeight = 10;
  const int spacingX = 1;
  const int spacingY = 2;
  const int inputHeight = 12;

  int rows = (calcSize + cols - 1) / cols;

  for(int i=0;i<calcSize;i++){
    int col = i % cols;
    int row = i / cols;
    int x = col * (btnWidth + spacingX);
    int y = inputHeight + row * (btnHeight + spacingY);

    // Draw cursor
    if(i==cursorPos){
      display.setDrawColor(1);
      display.drawBox(x,y,btnWidth,btnHeight);
      display.setDrawColor(0);
    } else display.setDrawColor(1);

    // Draw text centered in button
    int16_t w = display.getStrWidth(calcItems[i]);
    int16_t charX = x + (btnWidth - w)/2;
    int16_t charY = y + btnHeight - 1;
    display.drawStr(charX,charY,calcItems[i]);
  }

  display.sendBuffer();
}

// Simple calculation
// Simple calculation using String expression (left-to-right) with decimals
float calculate(String expr){
  float res = 0;
  char op = 0;
  String num = "";
  for(int i=0;i<expr.length();i++){
    char c = expr[i];
    if((c>='0' && c<='9') || c=='.'){  // Allow decimal point
      num += c;
    } else if(c=='+' || c=='-' || c=='*' || c=='/'){
      if(num!=""){
        if(op==0) res = num.toFloat();
        else{
          float n = num.toFloat();
          if(op=='+') res += n;
          else if(op=='-') res -= n;
          else if(op=='*') res *= n;
          else if(op=='/') res /= n;
        }
      }
      op = c;
      num="";
    }
  }
  // Process last number
  if(num!=""){
    float n = num.toFloat();
    if(op==0) res = n;
    else if(op=='+') res += n;
    else if(op=='-') res -= n;
    else if(op=='*') res *= n;
    else if(op=='/') res /= n;
  }
  return res;
}

// Calculator screen
void calculatorScreen(){
  screenActive = true;
  bool inCalc = true;
  drawCalculatorScreen();

  const int cols = 5;
  unsigned long lastPressUp=0, lastPressDown=0, lastPressLeft=0, lastPressRight=0;
  unsigned long lastPressSelect=0, lastPressBack=0;
  const int debounce = 200;

  while(inCalc){
    unsigned long now = millis();

    // UP
    if(!digitalRead(BTN_UP) && now - lastPressUp > debounce){
      if(cursorPos >= cols) cursorPos -= cols;
      drawCalculatorScreen(); beep(50);
      lastPressUp = now;
    }

    // DOWN
    if(!digitalRead(BTN_DOWN) && now - lastPressDown > debounce){
      if(cursorPos + cols < calcSize) cursorPos += cols;
      drawCalculatorScreen(); beep(50);
      lastPressDown = now;
    }

    // LEFT
    if(!digitalRead(BTN_LEFT) && now - lastPressLeft > debounce){
      if(cursorPos % cols != 0) cursorPos -=1;
      drawCalculatorScreen(); beep(50);
      lastPressLeft = now;
    }

    // RIGHT
    if(!digitalRead(BTN_RIGHT) && now - lastPressRight > debounce){
      if(cursorPos % cols != cols-1 && cursorPos < calcSize-1) cursorPos +=1;
      drawCalculatorScreen(); beep(50);
      lastPressRight = now;
    }

    // SELECT
    if(!digitalRead(BTN_SELECT) && now - lastPressSelect > debounce){
      String sel = calcItems[cursorPos];
      if(sel=="DEL" && calcInput.length()>0){
        calcInput.remove(calcInput.length()-1);
      } else if(sel=="OK"){
        float res = calculate(calcInput);
        calcInput = String(res);
      } else {
        calcInput += sel;
      }
      drawCalculatorScreen(); beep(50);
      lastPressSelect = now;
    }

    // BACK
    if(!digitalRead(BTN_BACK) && now - lastPressBack > debounce){
      inCalc = false; beep(50); 
      lastPressBack = now;
    }

    delay(10);
  }
  screenActive = false;
}

// ====================
// Handle Selection
// ====================
void handleSelection(){
  screenActive = true;
  switch(selected){
    case 0: wifiScanScreen(); break;
    case 1: wifiConnectScreen(); break;
    case 2: clockScreen(); break;
    case 3: showScreen("Created by Farhan",2000); break;
    case 4: soundTest(); break;
    case 5: gameScreen(); break;
    case 6: webInputScreen(); break;
    case 7: ledToggleScreen(); break;
    case 8: fluxEyeScreen(); break;
    case 9: calculatorScreen(); break;
    //case 10: runSpaceTrash(display); break; 
    //case 10: // Space Trash
      //runSpaceTrash(display); // wrapper function call
    //        break;
    //case 10: runSpaceTrash(); break;  // Space Trash game

  }
  screenActive = false;
  drawMenu();
}

// ====================
// Setup
// ====================
void setup(){
  Serial.begin(115200);
  pinMode(BTN_UP,INPUT_PULLUP);
  pinMode(BTN_DOWN,INPUT_PULLUP);
  pinMode(BTN_SELECT,INPUT_PULLUP);
  pinMode(BTN_BACK,INPUT_PULLUP);
  pinMode(BTN_LEFT,INPUT_PULLUP);
  pinMode(BTN_RIGHT,INPUT_PULLUP);
  pinMode(BUZZER_PIN,OUTPUT);
  pinMode(LED_PIN,OUTPUT);
  display.begin();
  startupLoadingWithTone();
  drawMenu();
}

// ====================
// Loop
// ====================
void loop(){
  
  unsigned long now = millis();
  static unsigned long lastLeft=0, lastRight=0, lastUp=0, lastDown=0, lastSelect=0;
  const int debounce = 180;

  if(!screenActive){
    // UP
    if(!digitalRead(BTN_UP) && now - lastUp > debounce){
      selected--; if(selected<0) selected=0;
      if(selected<topItem) topItem=selected;
      drawMenu(); beep(50);
      lastUp = now;
    }

    // DOWN
    if(!digitalRead(BTN_DOWN) && now - lastDown > debounce){
      selected++; if(selected>=menuSize) selected=menuSize-1;
      if(selected>=topItem+visibleItems) topItem=selected-visibleItems+1;
      drawMenu(); beep(50);
      lastDown = now;
    }

    // SELECT
    if(!digitalRead(BTN_SELECT) && now - lastSelect > debounce){
      handleSelection();
      lastSelect = now;
    }
  }

  delay(10);
}
