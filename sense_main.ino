float Vout = 0;
const long interval = 5;
const long startupinterval = 500;

int yummybite[11];

void setup() {
  Serial.begin(9600);
  startup();
  buildbite();
}
void waitInterval(unsigned long dur) {
  unsigned long start = millis();
  while (millis() - start < dur) {
  }
}

bool on(){
if((analogRead(A0)*5)/1023.0 > .2){

return true;
}
else{
  return false;
}

}
void startup(){
while(on()){
}
waitInterval(startupinterval+(interval/2));
Serial.println();
}

void buildbite(){
int i = 0;
while(true){
if(i>10){
i = 0;
Serial.println();
//
Serial.print(binaryToAscii(1));
Serial.println();
//
}

if(on()){
yummybite[i] = 1;
Serial.print("1");
}
else{
yummybite[i] = 0;
Serial.print("0");

}

i++;
waitInterval(interval);

}

}


char binaryToAscii(int startIndex) {
  byte value = 0;
  for (int i = 0; i < 8; i++) {
    value = (value << 1) | (yummybite[startIndex + i] & 1);
  }
  return (char)value;
}


void loop() {

    

}