#include <LiquidCrystal.h>
//#include <Wire.h>
LiquidCrystal lcd(12,11,5,4,3,2);

#define BUTTON_PIN 7  // Push button on D2
//int dinoPosition = 0;  // 0 = ground, 1 = jumping

int dinopos = 3;
int cactuspos = 15;
bool gameover = 0;
bool jumping = 0;
int jumpcount = 0;
int gamescore = 0;

//#define BUTTON_PIN 2  // Push button on D2

byte dino[8] = {
  B00111,
  B00111,
  B00111,
  B10110,
  B11111,
  B11110,
  B01010,
  B01010,
};

byte cactus[8] = {
  B00100,
  B01110,
  B01111,
  B01111,
  B11110,
  B11110,
  B01110,
  B01110,
};

void setup() {
  lcd.begin(16,2);
  Serial.begin(9600);
  lcd.createChar(0,dino);
  lcd.createChar(1,cactus);

    pinMode(BUTTON_PIN, INPUT); // Button input with pull-down resistor
}

void loop() {
  
  if (cactuspos == dinopos && !jumping) {
    lcd.clear();
    lcd.setCursor(3,0);
    lcd.print("GAME OVER");
    lcd.setCursor(2,1);
    lcd.print("Game Score ");
    lcd.print(gamescore);
    gameover = 1;
  }

  if (gameover) {
    while (true) {
    
        if (digitalRead(BUTTON_PIN) == HIGH) {
          gameover = 0;
          cactuspos = 15;
          lcd.clear();
          break;
        
      }
    }
  }


          if (digitalRead(BUTTON_PIN) == HIGH) {
            jumping = true;
            jumpcount = 3; // Jump
            lcd.setCursor(0,0);
            lcd.print("ON");
        }

  if (jumping) {
    if (jumpcount > 0) {
      lcd.setCursor(dinopos, 0);  
      lcd.write(byte(0));
      jumpcount--;
    } else {
      jumping = false;
      if(cactuspos >13){
        gamescore++;
      }
      delay(100);
    }
  } else {
    lcd.setCursor(dinopos, 1);  
    lcd.write(byte(0));
  }

  lcd.setCursor(5,0);
  lcd.print(jumpcount);

  lcd.setCursor(cactuspos, 1);
  lcd.write(byte(1));
  cactuspos--;
  if (cactuspos < 0) cactuspos = 15;



  lcd.setCursor(10,0);
  lcd.print("G.S=");
  lcd.print(gamescore);
  delay(400);  
  lcd.clear();

            if (dinopos == 1) {
            delay(500);
            dinopos = 0;
             
        }
}

