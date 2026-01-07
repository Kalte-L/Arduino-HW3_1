// === 腳位設定 ===
const int PIN_R = 3;
const int PIN_G = 5;
const int PIN_B = 6;
const int PIN_BTN = 11;

// === 變數設定 ===
int mode = 0;              // 目前的模式 (0=關閉)
bool lastBtnState = HIGH;  // 紀錄上一次按鈕狀態 (用於偵測按下瞬間)
unsigned long lastDebounceTime = 0;
const int debounceDelay = 50; // 防彈跳延遲

// 用於呼吸燈與彩虹效果的計時器
float hue = 0.0; 

void setup() {
  // 設定輸出
  pinMode(PIN_R, OUTPUT);
  pinMode(PIN_G, OUTPUT);
  pinMode(PIN_B, OUTPUT);
  
  // 設定輸入 (使用內建上拉電阻，沒按是 HIGH，按下去是 LOW)
  pinMode(PIN_BTN, INPUT_PULLUP);
  
  Serial.begin(9600);
  Serial.println("加油棒已啟動！請按按鈕切換顏色。");
  setColor(0, 0, 0); // 一開始先關燈
}

void loop() {
  // === 1. 讀取按鈕 (偵測按下的一瞬間) ===
  bool currentBtnState = digitalRead(PIN_BTN);
  
  // 如果現在是 LOW (按下) 且 上次是 HIGH (沒按) -> 代表「剛按下去」
  if (currentBtnState == LOW && lastBtnState == HIGH) {
    if (millis() - lastDebounceTime > debounceDelay) {
      mode++; // 切換到下一個模式
      if (mode > 8) mode = 0; // 超過模式 8 就回到 0 (關閉)
      
      Serial.print("切換模式: ");
      Serial.println(mode);
      lastDebounceTime = millis();
    }
  }
  lastBtnState = currentBtnState;

  // === 2. 根據模式顯示顏色 ===
  switch (mode) {
    case 0: setColor(0, 0, 0); break;       // 關閉
    case 1: setColor(255, 0, 0); break;     // 紅
    case 2: setColor(0, 255, 0); break;     // 綠
    case 3: setColor(0, 0, 255); break;     // 藍
    case 4: setColor(255, 255, 0); break;   // 黃 (紅+綠)
    case 5: setColor(255, 0, 255); break;   // 紫 (紅+藍)
    case 6: setColor(0, 255, 255); break;   // 青 (綠+藍)
    
    case 7: // === 七彩呼吸燈模式 ===
      runRainbowEffect();
      break;

    case 8: // === 警示爆閃模式 (Strobe) ===
      runStrobeEffect();
      break;
  }
}

// === 輔助函式：設定顏色 ===
// 這裡預設是「共陰極」(Common Cathode, 高電位亮)
// 如果你是「共陽極」(Common Anode)，請把 analogWrite 裡的數值改成 (255 - r), (255 - g)...
void setColor(int r, int g, int b) {
  analogWrite(PIN_R, r);
  analogWrite(PIN_G, g);
  analogWrite(PIN_B, b);
}

// === 特效：七彩流動 ===
void runRainbowEffect() {
  hue += 0.5; // 顏色變化的速度
  if (hue >= 360) hue = 0;
  
  // 簡單的 HSL 轉 RGB 算法 (只為了產生彩虹色)
  // 這裡我們簡單模擬，用相位差來做呼吸
  int r = (sin(hue * 0.05) + 1) * 127;
  int g = (sin(hue * 0.05 + 2) + 1) * 127;
  int b = (sin(hue * 0.05 + 4) + 1) * 127;
  
  setColor(r, g, b);
  delay(10); // 讓變化稍微慢一點
}

// === 特效：爆閃 ===
void runStrobeEffect() {
  // 快速閃爍白光
  setColor(255, 255, 255);
  delay(50);
  setColor(0, 0, 0);
  delay(50);
}