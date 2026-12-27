const int segments[] = { PIN_PD0, PIN_PD1, PIN_PD2, PIN_PD3, PIN_PD4, PIN_PD5, PIN_PD6 };
const int digits[] = { PIN_PC0, PIN_PC1, PIN_PC2, PIN_PC3 };
const int button1 = PIN_PA6;
const int button2 = PIN_PA7;
const int flashlight = PIN_PA1;

bool held1 = false;
bool held2 = false;
bool lightOn = false;

int shown[] = { 1, 2, 3, 4 };

const byte numbers[10][7] = {
  { 1, 1, 1, 1, 1, 1, 0 },
  { 0, 1, 1, 0, 0, 0, 0 },
  { 1, 1, 0, 1, 1, 0, 1 },
  { 1, 1, 1, 1, 0, 0, 1 },
  { 0, 1, 1, 0, 0, 1, 1 },
  { 1, 0, 1, 1, 0, 1, 1 },
  { 1, 0, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 0, 0, 0, 0 },
  { 1, 1, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 1, 0, 1, 1 },
};

void showNumber(int n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segments[i], numbers[n][i]);
  }
}

int hours = 12;
int minutes = 34;
int seconds = 0;

void updateShown() {
  shown[0] = hours / 10;
  shown[1] = hours % 10;
  shown[2] = minutes / 10;
  shown[3] = minutes % 10;
}

void addSecond() {
  seconds++;

  if (seconds == 60) {
    seconds = 0;
    minutes++;
  }

  if (minutes == 60) {
    minutes = 0;
    hours++;
  }

  if (hours == 24) {
    hours = 0;
  }

  updateShown();
}

volatile bool tick = false;

ISR(RTC_PIT_vect) {
  RTC.PITINTFLAGS = RTC_PI_bm;
  tick = true;
}

void startClock() {
  _PROTECTED_WRITE(CLKCTRL.XOSC32KCTRLA, CLKCTRL_ENABLE_bm);
  while (RTC.STATUS > 0) {}
  RTC.CLKSEL = RTC_CLKSEL_TOSC32K_gc;
  RTC.PITINTCTRL = RTC_PI_bm;
  while (RTC.PITSTATUS > 0) {}
  RTC.PITCTRLA = RTC_PERIOD_CYC32768_gc | RTC_PITEN_bm;
}

void buttonStatus() {
  bool down1 = digitalRead(button1) == LOW;
  bool down2 = digitalRead(button2) == LOW;

  if (down1) held1 = true;
  if (down2) held2 = true;

  if (!down1 && !down2) {
    if (held1 && held2) {
      lightOn = !lightOn;
      digitalWrite(flashlight, lightOn);
    } else if (held1) {
      hours = (hours + 1) % 24;
    } else if (held2) {
      minutes = (minutes + 1) % 60;
    }
    held1 = false;
    held2 = false;
    updateShown();
  }
}

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(segments[i], OUTPUT);
    digitalWrite(segments[i], HIGH);
  }

  for (int i = 0; i < 4; i++) {
    pinMode(digits[i], OUTPUT);
    digitalWrite(digits[i], LOW);
  }

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(flashlight, OUTPUT);

  pinMode(PIN_PA4, OUTPUT);
  digitalWrite(PIN_PA4, HIGH);

  updateShown();

  startClock();
}


void loop() {
  if (tick) {
    tick = false;
    addSecond();
  }

  for (int d = 0; d < 4; d++) {
    showNumber(shown[d]);
    digitalWrite(digits[d], HIGH);
    delay(2);
    digitalWrite(digits[d], LOW);
  }

  buttonStatus();
}