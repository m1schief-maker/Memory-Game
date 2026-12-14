#include <iostream>
#include <random>
#include <vector>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSerif9pt7b.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

using namespace std;

const int ledPins[] = {12,14,27,26};
const int num_leds = sizeof(ledPins)/sizeof(ledPins[0]);
const int buttonPins[] = {19,18,5,17};
const int num_buttons = num_leds;
bool memory_game_running = 0;
int iterations=1;
vector<int> memory_pattern;
int level=1;
bool recently_won=0;

Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HEIGHT,&Wire,-1);

int buttonState[num_buttons];
int currently_active_button;
int previously_active_button=-1;
vector<int> user_answer;

int button_press_detector(int arr[], const int len){
  int count=0;
  int index=-1;
  for(int i=0; i<len; i++){
    if(arr[i]!=0){
      index=i;
      count++;
    }
  }
  if(count==1 && index!=-1){
    return index;
  }
  else{
    return -1;
  }
}

bool human_button_press_detector(){
  currently_active_button = button_press_detector(buttonState,num_buttons);
  if(currently_active_button!=previously_active_button and previously_active_button==-1){
    return true;
  }
  else{
    return false;
  }
}

void setup() {
  Serial.begin(115200);
  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
    Serial.println("SSD 1306 allocation failed.");
    for(;;);
  }
  delay(2000);
  display.setFont(&FreeSerif9pt7b);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(18,30);
  display.println("MEMORY");
  display.setCursor(24,44);
  display.println("GAME");
  display.display();

  for(int i = 0; i<num_leds; i++){
    pinMode(ledPins[i],OUTPUT);
  }
  for(int i = 0; i<num_buttons; i++){
    pinMode(buttonPins[i],INPUT);
  }
}

void loop() {
  for(int i=0; i<num_buttons; i++){
    buttonState[i] = digitalRead(buttonPins[i]);
    digitalWrite(ledPins[i],buttonState[i]);
  }
  static int lastLogged = -2;
  int now = button_press_detector(buttonState, num_buttons);
  if (now != lastLogged) {
    Serial.printf("%lu ms: %d\n", millis(), now);
    lastLogged = now;
  }
  if ((!memory_game_running && buttonState[0] && buttonState[1] && buttonState[2] && buttonState[3]) || recently_won) {   //this conditional block displays the pattern for the level, provided you click 4 buttons at once. 
    //It initiates the entire process of beginning a new level. memory_game keeps track of the game - whether it is running or not.
    display.clearDisplay();
    display.setCursor(0,30);
    display.print("Starting level ");display.println(level);
    display.display();

    memory_game_running = 1;
    level++;
    recently_won=0;

    for(int i=0; i<num_buttons; i++){
      digitalWrite(ledPins[i],LOW);
    }

    display_pattern();
    display.clearDisplay();
    display.setCursor(18,30);
    display.println("Enter your");
    display.setCursor(24,45);
    display.println("answer");
    display.display();

  }
  if(memory_game_running && human_button_press_detector()){   //If a button is pressed while the game is running, it takes appropriate action. 
  //If the user has finished entering their answer, it verifies the answer of the user. 
    Serial.print("pressed: "); Serial.print(currently_active_button + 1);
    Serial.print("  answers so far: "); Serial.println(user_answer.size());
    user_answer.push_back(currently_active_button+1);
    if(user_answer.size()==iterations){
      bool answer=1;
      for(int i=0; i<iterations; i++){
        if(user_answer[i]!=memory_pattern[i])
          answer=0;
      }
      if(answer){
        display.clearDisplay();
        display.setCursor(18,30);
        display.println("You win!");
        display.display();
        delay(1000);
        recently_won=1;
        iterations++;
      }
      else{
        display.clearDisplay();
        display.setCursor(18,30);
        display.println("You lose!");
        display.display();
        iterations = 1;
        level = 1;
      }
      user_answer={};
      memory_game_running=0;
      memory_pattern={};
    }
  }
  previously_active_button = button_press_detector(buttonState,num_buttons);
}

void display_pattern(){
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<int> dist(1,4);
  memory_pattern.resize(iterations);
  for(int i=0; i<iterations; i++){
    memory_pattern[i]=dist(gen);
  }
  delay(1000);
 //lighting the LEDs now
  for(int i=0; i<iterations; i++){
    digitalWrite(ledPins[memory_pattern[i]-1],HIGH);
    delay(600);
    digitalWrite(ledPins[memory_pattern[i]-1],LOW);
    delay(300);
  }
}
