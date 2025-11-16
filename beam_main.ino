#define PIN_OUT 4
#define MAX_LEN 100
unsigned long previousMillis = 0;
const long interval = 5;
unsigned long currentMillis = 0;
unsigned long startMillis = millis();
char charArray[MAX_LEN];  // global array to hold characters
int length = 0;           // number of characters entered

// Reads input from Serial and fills charArray
void getInput() {
  while (!Serial.available());            // wait for input
  String input = Serial.readStringUntil('\n');
  
  length = input.length();
  if (length > MAX_LEN) length = MAX_LEN; // prevent overflow

  for (int i = 0; i < length; i++) {
    charArray[i] = input.charAt(i);
  }
}
void waitInterval(unsigned long dur) {
  unsigned long start = millis();
  while (millis() - start < dur) {
    // spin
  }
}
// Loops through each character and flashes its bits
// [1 start bit][8 bits][2 stops]
void flashBinary() {

  for (int j = 0; j < length; j++) {
    char c = charArray[j];
    
    //1 start bit
    digitalWrite(PIN_OUT, HIGH);
    waitInterval(interval);
    for (int i = 7; i >= 0; i--) {
      
      
      if (c & (1 << i)) {        // check if bit i is 1
        digitalWrite(PIN_OUT, HIGH);
        Serial.print("1");
      } else {
        digitalWrite(PIN_OUT, LOW);
        Serial.print("0");
      }
      waitInterval(interval);
    }
    Serial.println(); // new line after each character
  
  //2 stop bits
  digitalWrite(PIN_OUT, HIGH);
  
  waitInterval(2 * interval);

}
}


void setup() {
  Serial.begin(9600);
  pinMode(PIN_OUT, OUTPUT);
  
  digitalWrite(PIN_OUT, LOW);
  Serial.println("Type a sentence and press enter:");
  
  getInput();
  startup();
  
  flashBinary();
  
}

void startup(){
digitalWrite(PIN_OUT, HIGH);
waitInterval(15000);
digitalWrite(PIN_OUT, LOW);
waitInterval(500);

}
void loop() {
  // nothing here
}