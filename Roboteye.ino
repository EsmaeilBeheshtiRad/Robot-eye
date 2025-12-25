#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- OLED ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------- Eye size (مربعی) ----------
// 👇 اگر میخوای اندازه چشم بزرگ‌تر یا کوچکتر بشه، این متغیر رو تغییر بده
int eyeSize = 32;  // اندازه ضلع مربع چشم
int eyeY    = 1;   // موقعیت عمودی چشم روی صفحه

// موقعیت افقی پایه چشم‌ها
// 👇 اگر خواستی چشم‌ها فاصله‌شون بیشتر یا کمتر بشه، اینا رو تغییر بده
int leftEyeX_base  = 10;
int rightEyeX_base = 84;

// ---------- SETUP ----------
void setup() {
  Wire.begin(21, 22); // SDA, SCL ESP32
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();
}

// ---------- LOOP ----------
void loop() {
  lookAround();   // حرکت نرم چپ و راست
  blink();        // پلک زدن
}

// ---------- FUNCTIONS ----------

// رسم چشم‌ها با آفست حرکت
void drawEyes(int offset) {
  display.clearDisplay();

  int leftX  = leftEyeX_base + offset;
  int rightX = rightEyeX_base + offset;

  // 👇 بدنه چشم (مربع با گوشه نرم)
  display.fillRoundRect(leftX,  eyeY, eyeSize, eyeSize, 5, SSD1306_WHITE);
  display.fillRoundRect(rightX, eyeY, eyeSize, eyeSize, 5, SSD1306_WHITE);

  // 👇 مردمک متحرک
  int pupilOffset = offset / 2;

  display.fillRect(leftX + eyeSize / 2 - 4 + pupilOffset,
                   eyeY + eyeSize / 2 - 4,
                   8, 8, SSD1306_BLACK);

  display.fillRect(rightX + eyeSize / 2 - 4 + pupilOffset,
                   eyeY + eyeSize / 2 - 4,
                   8, 8, SSD1306_BLACK);

  display.display();
}

// حرکت نرم چشم‌ها چپ و راست
void lookAround() {
  // 👇 اگر میخوای حرکت چشم بیشتر یا کمتر باشه، مقادیر -X و +X رو تغییر بده
  for (int i = -8; i <= 8; i++) {
    drawEyes(i);
    delay(35); // 👈 سرعت حرکت چشم‌ها (کمتر = سریع‌تر)
  }
  delay(250);

  for (int i = 8; i >= -8; i--) {
    drawEyes(i);
    delay(35);
  }
  delay(400);
}

// پلک زدن چشم‌ها
void blink() {
  display.clearDisplay();

  display.fillRect(leftEyeX_base,
                   eyeY + eyeSize / 2,
                   eyeSize, 3,  // 👈 ارتفاع پلک (عدد 3) را می‌توان تغییر داد
                   SSD1306_WHITE);

  display.fillRect(rightEyeX_base,
                   eyeY + eyeSize / 2,
                   eyeSize, 3,
                   SSD1306_WHITE);

  display.display();
  delay(120); // 👈 مدت زمان بسته بودن چشم

  drawEyes(0); // 👈 باز کردن چشم
  delay(900);  // 👈 مدت زمان باز بودن چشم قبل از پلک بعدی
}
