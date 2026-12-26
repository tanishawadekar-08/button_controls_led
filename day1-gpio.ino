const int LED = 4; 
const int BUTTON_PIN = 12; 

void setup(){
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop(){
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  digitalWrite(LED, pressed);

  Serial.println(pressed ? "Pressed": "Released");
  delay(100);
}
