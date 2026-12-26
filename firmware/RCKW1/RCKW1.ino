const int segments[] = {PIN_PD0, PIN_PD1, PIN_PD2, PIN_PD3, PIN_PD4, PIN_PD5, PIN_PD6};
const int digits[] = {PIN_PC0, PIN_PC1, PIN_PC2, PIN_PC3};

void setup() {
  for (int i = 0; i < 7; i++) {
   pinMode(segments[i], OUTPUT);
   digitalWrite(segments[i], HIGH);
  }

  for(int i = 0; i < 4; i++) {
    pinMode(digits[i], OUTPUT);
    digitalWrite(digits[i], LOW);
  }

  digitalWrite(digits[0], HIGH);

}
void loop() {

}