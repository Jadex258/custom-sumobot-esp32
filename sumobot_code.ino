#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// Standard UUIDs for the BLE Service and Characteristic
#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E" 
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"

// Motor Pins
int IN1 = 14;  // Left Motor Forward
int IN2 = 27;  // Left Motor Backward
int ENA = 13;  // Left Motor Speed

int IN3 = 4;   // Right Motor Forward
int IN4 = 16;  // Right Motor Backward  
int ENB = 17;  // Right Motor Speed

bool isUnlocked = false; 
String secretPassword = "P-ERD"; 

int currentSpeed = 150; // Default startup speed
String activeMacro = ""; // Stores pending macros (Dance, Ram, Spin)

// Helper function to control pins
void My_Motor(bool a, bool b, bool c, bool d){
    digitalWrite(IN1, a);
    digitalWrite(IN2, b);
    digitalWrite(IN3, c);
    digitalWrite(IN4, d);
}

// --- MOVEMENT LOGIC ---
void motorForward()  { My_Motor(1, 0, 1, 0); } 
void motorBackward() { My_Motor(0, 1, 0, 1); } 
void motorStop()     { My_Motor(0, 0, 0, 0); } 
void motorLeft()     { My_Motor(0, 1, 1, 0); } // Spin left
void motorRight()    { My_Motor(1, 0, 0, 1); } // Spin right

// --- DIAGONAL MOVEMENT (Differential Drive) ---
void motorForwardLeft()  { My_Motor(0, 0, 1, 0); } // L stop, R forward
void motorForwardRight() { My_Motor(1, 0, 0, 0); } // L forward, R stop
void motorBackLeft()     { My_Motor(0, 0, 0, 1); } // L stop, R backward
void motorBackRight()    { My_Motor(0, 1, 0, 0); } // L backward, R stop

// Function to update PWM speed
void updateSpeed(int speedValue) {
    currentSpeed = speedValue;
    analogWrite(ENA, currentSpeed);
    analogWrite(ENB, currentSpeed);
    Serial.print("Speed Updated to: ");
    Serial.println(currentSpeed);
}

// --- SERVER CALLBACKS ---
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      Serial.println("Phone connected! Awaiting password...");
    };

    void onDisconnect(BLEServer* pServer) {
      Serial.println("Phone disconnected. Locking robot...");
      isUnlocked = false; 
      motorStop();  
      
      delay(500); 
      pServer->startAdvertising(); 
      Serial.println("Advertising restarted. Ready for reconnect.");
    }
};

// --- BLE CALLBACK CLASS ---
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      String receivedString = pCharacteristic->getValue().c_str(); 

      if (receivedString.length() > 0) {
        if (!isUnlocked) {
          if (receivedString == secretPassword) {
            isUnlocked = true;
            Serial.println("ACCESS GRANTED. Robot Unlocked!");
          } else {
            Serial.println("ACCESS DENIED.");
          }
          return; 
        }

        if (receivedString.charAt(0) == 'V') {
          int newSpeed = receivedString.substring(1).toInt();
          updateSpeed(newSpeed);
          return;
        }

        Serial.print("Command: ");
        Serial.println(receivedString);
  
        if (receivedString == "F") motorForward();
        else if (receivedString == "B") motorBackward();
        else if (receivedString == "L") motorLeft();
        else if (receivedString == "R") motorRight();
        else if (receivedString == "FL") motorForwardLeft();
        else if (receivedString == "FR") motorForwardRight();
        else if (receivedString == "BL") motorBackLeft();
        else if (receivedString == "BR") motorBackRight();
        else if (receivedString == "S") motorStop();
        
        else if (receivedString == "X" || receivedString == "1" || receivedString == "C" || receivedString == "D") {
          activeMacro = receivedString; 
        }
      }
    }
};

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(ENA, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(ENB, OUTPUT);

  updateSpeed(currentSpeed);

  BLEDevice::init("P-ERD_SumoBot"); 
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService *pService = pServer->createService(SERVICE_UUID);

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
                         CHARACTERISTIC_UUID_RX,
                         BLECharacteristic::PROPERTY_WRITE
                       );

  pRxCharacteristic->setCallbacks(new MyCallbacks());
  pService->start();
  pServer->getAdvertising()->start();
  
  Serial.println("Waiting for a client connection to notify...");
}

void loop() {
  if (activeMacro != "") {
    
    if (activeMacro == "1") {
      Serial.println("Executing 180 Spin...");
      motorLeft();
      delay(680); 
      motorStop();
    } 
    
    else if (activeMacro == "X") {
      Serial.println("Executing Ramming Speed!");
      motorBackward(); 
      delay(200); 
      int previousSpeed = currentSpeed; 
      updateSpeed(255); 
      motorForward();
      delay(800); 
      motorStop();
      updateSpeed(previousSpeed); 
    } 

    else if (activeMacro == "D") {
      Serial.println("Executing Matador Sidestep!");
      int previousSpeed = currentSpeed; 
      updateSpeed(255); 
      
      motorLeft(); 
      delay(300); 
      
      motorBackward();
      delay(250);
      
      motorStop();
      updateSpeed(previousSpeed); 
    }
    
    else if (activeMacro == "C") {
      Serial.println("Executing Victory Shimmy...");
      
      for(int i = 0; i < 4; i++) {
        motorLeft();
        delay(100);
        motorRight();
        delay(100);
      }
      
      motorForward();
      delay(200);
      motorBackward();
      delay(200);
      
      motorLeft();
      delay(300);
      
      motorStop();
    }

    activeMacro = ""; 
    motorStop(); 
  }

  delay(10); 
}