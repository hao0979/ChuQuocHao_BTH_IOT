// Cac chan pin da khop voi so do Proteus
#define BUTTON_PIN 2
#define LED_PIN 13

bool configMode = false;      // Trang thai che do cau hinh
bool lastButtonState = HIGH;  // Trang thai nut nhan o lan kiem tra truoc
unsigned long pressStart = 0; // Thoi diem bat dau nhan nut
int baudOption = 0;           // Lua chon baudrate (0 = 9600, 1 = 115200)

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("He thong dang chay o che do BINH THUONG!");
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  // Phat hien thoi diem bat dau nhan (khi nut chuyen tu HIGH sang LOW)
  if (buttonState == LOW && lastButtonState == HIGH)
    pressStart = millis();

  // Kiem tra neu nut duoc GIU (hon 3 giay)
  if (buttonState == LOW && (millis() - pressStart > 3000)) {
    configMode = !configMode; // Dao trang thai (Vao hoac Thoat Config)

    // Nhay LED de bao hieu thay doi che do
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);

    if (configMode) {
      // ---- VAO CHE DO CAU HINH ----
      Serial.println("`` Vao che do CAU HINH ``");
      Serial.println("UART mac dinh: 9600 bps");
      
      // Nhay LED nhanh de bao hieu dang o che do Config
      unsigned long startBlink = millis();
      while (millis() - startBlink < 3000) { 
        digitalWrite(LED_PIN, HIGH);
        delay(150);
        digitalWrite(LED_PIN, LOW);
        delay(150);
      }
    } else {
      // ---- THOAT CHE DO CAU HINH ----
      int baud = (baudOption == 0) ? 9600 : 115200;
      Serial.begin(baud); // Ap dung baudrate moi
      Serial.println("He thong tro lai che do BINH THUONG!");
      
      // Hien thi baudrate da duoc set theo yeu cau
      Serial.print("Baudrate da set: ");
      Serial.println(baud);
    }

    // Doi cho den khi nguoi dung nha nut ra
    while (digitalRead(BUTTON_PIN) == LOW);
    delay(300); // Chong doi sau khi nha nut
  }

  // === LOGIC XU LY TRONG TUNG CHE DO ===

  if (configMode) {
    // --- Dang o che do CAU HINH ---
    // Kiem tra nut nhan NHANH (Short press)
    if (buttonState == LOW && lastButtonState == HIGH) {
      baudOption = !baudOption; // Chuyen doi giua 0 va 1
      
      // Nhay LED 1 lan
      digitalWrite(LED_PIN, HIGH); delay(100);
      digitalWrite(LED_PIN, LOW);  delay(100);

      // Thong bao lua chon moi
      if (baudOption == 0) {
        Serial.begin(9600);
        Serial.println("Da chon 9600 bps.");
      } else {
        Serial.begin(115200);
        Serial.println("Da chon 115200 bps.");
      }
      delay(300); // Chong doi
    }
  }
  else {
    // --- Dang o che do BINH THUONG ---
    Serial.println("He thong dang hoat dong...");
    delay(500);
  }

  lastButtonState = buttonState; // Luu lai trang thai nut
}