#include <DHT.h>                
#include <Stepper.h>            
#include <Wire.h>
#include <LiquidCrystal_I2C.h>  

#define DHTPIN 2               
#define RELAY_INTAKE_FAN_PIN 3  // intake fan
#define RELAY_EXHAUST_FAN_PIN 4 // exhaust fan
#define TACT_DISPENSE 5         // dispensing
#define TACT_BACK 6             // back to normal position
#define DHTTYPE DHT22          

// Stepper motor configuration
#define STEPS_PER_REV 2048      // Number of steps per revolution for the 28BYJ-48 
#define STEPPER_PIN1 9          
#define STEPPER_PIN2 10        
#define STEPPER_PIN3 11        
#define STEPPER_PIN4 12        

DHT dht(DHTPIN, DHTTYPE);      
Stepper myStepper(STEPS_PER_REV, STEPPER_PIN1, STEPPER_PIN2, STEPPER_PIN3, STEPPER_PIN4);

LiquidCrystal_I2C lcd(0x27, 16, 2); 

int step_number = 0;
int stepsToMove = 2048; // Number of steps for 360 degrees: 360/360 x 2048 
int currentStep = 0;

void setup() {
  pinMode(RELAY_INTAKE_FAN_PIN, OUTPUT);
  pinMode(RELAY_EXHAUST_FAN_PIN, OUTPUT);
  pinMode(TACT_DISPENSE, INPUT_PULLUP);
  pinMode(TACT_BACK, INPUT_PULLUP);

  dht.begin();                 
  lcd.begin(16, 2);            
  lcd.backlight();             
  myStepper.setSpeed(15);      

  // Both fans turn ON when the system starts
  digitalWrite(RELAY_INTAKE_FAN_PIN, HIGH); 
  digitalWrite(RELAY_EXHAUST_FAN_PIN, HIGH); 

  lcd.setCursor(0, 0);
  lcd.print("Temp:   C");     
  lcd.setCursor(0, 1);
  lcd.print("Humidity:   %");  
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Control both fans based on temperature
  if (temperature <= 43.0) {
    digitalWrite(RELAY_INTAKE_FAN_PIN, HIGH);
    digitalWrite(RELAY_EXHAUST_FAN_PIN, HIGH);
  } else {
    digitalWrite(RELAY_INTAKE_FAN_PIN, LOW); 
    digitalWrite(RELAY_EXHAUST_FAN_PIN, LOW); 
  }

  if (humidity <= 14.0) { 
    lcd.clear(); 
    lcd.setCursor(1, 0);
    lcd.print("SYSTEM OFF");
    
    digitalWrite(RELAY_EXHAUST_FAN_PIN, LOW); 
    digitalWrite(RELAY_INTAKE_FAN_PIN, LOW);    
    return;
  } else {
    lcd.clear(); 
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature, 1); 
    lcd.print(" C");              
    
    lcd.setCursor(0, 1);
    lcd.print("Humidity: ");
    lcd.print(humidity, 1); 
    lcd.print(" %");              
  }

  if (digitalRead(TACT_DISPENSE) == LOW) {
    lcd.setCursor(0, 1);
    lcd.print("Dispensing...  ");
    digitalWrite(RELAY_INTAKE_FAN_PIN, LOW); 
    digitalWrite(RELAY_EXHAUST_FAN_PIN, LOW); // Turn off both fans

    currentStep = 0; 
    while (currentStep < stepsToMove) {
      OneStep(true); 
      delay(15);
      currentStep++;
    }
    delay(2000);  
  }

  if (digitalRead(TACT_BACK) == LOW) {
    lcd.setCursor(0, 1);
    lcd.print("Resetting...   ");
    currentStep = 0; 
    while (currentStep < stepsToMove) {
      OneStep(false); 
      delay(15);
      currentStep++;
    }
    delay(2000);  
  }

  delay(1000);
}

void OneStep(bool dir) {
  if (dir) {
    switch (step_number) {
      case 0:
        digitalWrite(STEPPER_PIN1, HIGH);
        digitalWrite(STEPPER_PIN2, LOW);
        digitalWrite(STEPPER_PIN3, LOW);
        digitalWrite(STEPPER_PIN4, LOW);
        break;
      case 1:
        digitalWrite(STEPPER_PIN1, LOW);
        digitalWrite(STEPPER_PIN2, HIGH);
        digitalWrite(STEPPER_PIN3, LOW);
        digitalWrite(STEPPER_PIN4, LOW);
        break;
      case 2:
        digitalWrite(STEPPER_PIN1, LOW);
        digitalWrite(STEPPER_PIN2, LOW);
        digitalWrite(STEPPER_PIN3, HIGH);
        digitalWrite(STEPPER_PIN4, LOW);
        break;
      case 3:
        digitalWrite(STEPPER_PIN1, LOW);
        digitalWrite(STEPPER_PIN2, LOW);
        digitalWrite(STEPPER_PIN3, LOW);
        digitalWrite(STEPPER_PIN4, HIGH);
        break;
    }
  } else {
    switch (step_number) {
      case 0:
        digitalWrite(STEPPER_PIN1, LOW);
        digitalWrite(STEPPER_PIN2, LOW);
        digitalWrite(STEPPER_PIN3, LOW);
        digitalWrite(STEPPER_PIN4, HIGH);
        break;
      case 1:
        digitalWrite(STEPPER_PIN1, LOW);
        digitalWrite(STEPPER_PIN2, LOW);
        digitalWrite(STEPPER_PIN3, HIGH);
        digitalWrite(STEPPER_PIN4, LOW);
        break;
      case 2:
        digitalWrite(STEPPER_PIN1, LOW);
        digitalWrite(STEPPER_PIN2, HIGH);
        digitalWrite(STEPPER_PIN3, LOW);
        digitalWrite(STEPPER_PIN4, LOW);
        break;
      case 3:
        digitalWrite(STEPPER_PIN1, HIGH);
        digitalWrite(STEPPER_PIN2, LOW);
        digitalWrite(STEPPER_PIN3, LOW);
        digitalWrite(STEPPER_PIN4, LOW);
        break;
    }
  }
  step_number++;
  if (step_number > 3) {
    step_number = 0;
  }
}
