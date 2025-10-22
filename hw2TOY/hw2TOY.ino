// ===== Interactive Toy (for Arduino Nano) =====
// Pins: D2=Red, D3=Green, D4=Blue, D5=Button
// RGB LED モジュールは共通アノード想定（5V共有）

const int redPin = 2;
const int greenPin = 3;
const int bluePin = 4;
const int buttonPin = 5;

int happiness = 50;       // 0～100 の範囲
unsigned long lastDecay = 0;
unsigned long lastPress = 0;
const unsigned long decayInterval = 2000; // 5秒で悲しくなる
const int petIncrease = 10; // ボタン押しで増える量

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buttonPin,INPUT_PULLUP);

  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();

  // ボタンが押されたら
  if (digitalRead(buttonPin) == LOW) {
    if (now - lastPress > 300) {
      happiness += petIncrease;
      if (happiness > 100) happiness = 100;
      Serial.print("happiness=");
      Serial.println(happiness);
      lastPress = now;
    }
  }

  // 時間経過で悲しくなる
  if (now - lastDecay > decayInterval) {
    happiness -= 10;
    if (happiness < 0) happiness = 0;
    lastDecay = now;
    Serial.print("Decay -> Happiness: ");
    Serial.println(happiness);
  }

  setMoodColor(happiness);

  delay(20);
}

void setMoodColor(int h) {
  int r, g, b;
  if (h < 50) {
    // 青 -> 黄 (0〜50)
    float t = h / 50.0;
    r = (int)(255 * t);
    g = (int)(255 * t);
    b = (int)(255 * (1 - t));
  } else {
    // 黄 -> 緑 (50〜100)
    float t = (h - 50) / 50.0;
    r = (int)(255 * (1 - t));
    g = 255;
    b = 0;
  }

  // ★ 共通アノードLED用：出力を反転！
  analogWrite(redPin, 255 - r);
  analogWrite(greenPin, 255 - g);
  analogWrite(bluePin, 255 - b);
}
