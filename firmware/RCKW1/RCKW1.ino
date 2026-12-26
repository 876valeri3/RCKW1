const int segments[] = {PIN_PD0, PIN_PD1, PIN_PD2, PIN_PD3, PIN_PD4, PIN_PD5, PIN_PD6};
const int digits[] = {PIN_PC0, PIN_PC1, PIN_PC2, PIN_PC3};
int shown[] = {1, 2, 3, 4};


const byte numbers[10][7] = {
  {1, 1, 1, 1, 1, 1, 0},
  {0, 1, 1, 0, 0, 0, 0},
  {1, 1, 0, 1, 1, 0, 1},
  {1, 1, 1, 1, 0, 0, 1},
  {0, 1, 1, 0, 0, 1, 1},
  {1, 0, 1, 1, 0, 1, 1},
  {1, 0, 1, 1, 1, 1, 1},
  {1, 1, 1, 0, 0, 0, 0},
  {1, 1, 1, 1, 1, 1, 1},
  {1, 1, 1, 1, 0, 1, 1},
};

void showNumber(int n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segments[i], numbers[n][i]);
  }
}

int hours = 12;
int minutes = 34;

void updateShown() {
  shown[0] = hours / 10;
  shown[1] = hours % 10;
  shown[2] = minutes / 10;
  shown[3] = minutes % 10;

}
void setup() {
  for (int i = 0; i < 7; i++) {
   pinMode(segments[i], OUTPUT);
   digitalWrite(segments[i], HIGH);
  }

  for(int i = 0; i < 4; i++) {
    pinMode(digits[i], OUTPUT);
    digitalWrite(digits[i], LOW);
  }

updateShown();
}
void loop() {
  for(int d = 0; d < 4; d++) {
    showNumber(shown[d]);
    digitalWrite(digits[d], HIGH);
    delay(2);
    digitalWrite(digits[d], LOW);
  }

}