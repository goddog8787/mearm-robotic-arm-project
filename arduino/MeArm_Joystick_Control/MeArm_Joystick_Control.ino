/*
* MeArm 機械手臂專題 — 雙軸搖桿四軸控制程式（整理版）
*
* 硬體：Arduino Uno R3、雙軸搖桿擴充模組、MG996 x1（底座）、SG90 x3
* 機構：四連桿 MeArm，PLA 3D 列印殼體與連桿
*
* 本程式整理自原始實作 30620.ino，保留相同的歸位角度、軟體限位與
* 方向設定。整理內容：
* 1. attach() 由 loop() 移至 setup()，只執行一次。
* 2. 每軸的腳位、歸位角度、限位與死區集中為常數，校準時只改這裡。
* 3. 序列埠只在角度改變時輸出，方便對照實測。
*
*
* 鎖伺服馬達搖臂螺絲之前，必須先讓馬達轉到該軸的歸位角度（HOME），
* 再對準連桿的歸位姿態鎖定。否則歸位位置會偏移，某一方向的可動
* 角度會被提前用完。軟體限位（MIN / MAX）必須設定在機械限位之內，
* 兩端各保留約 5–10 度的安全餘裕。完整步驟見
* docs/assembly-and-calibration.md。
*/

#include <Servo.h>

// ---------- 腳位 ----------
const int PIN_M1 = 6; // 底座旋轉
const int PIN_M2 = 7; // 大臂
const int PIN_M3 = 5; // 小臂
const int PIN_M4 = 9; // 夾爪

const int JOY_M1 = A0;
const int JOY_M2 = A1;
const int JOY_M3 = A2;
const int JOY_M4 = A3;

// ---------- 每軸設定（校準後修改這裡） ----------
// 歸位角度：開機時手臂的起始姿態，鎖搖臂前先轉到這個角度。
const int HOME_M1 = 67;
const int HOME_M2 = 110;
const int HOME_M3 = 90;
const int HOME_M4 = 90;

// 軟體限位：必須小於實測機械限位，兩端保留安全餘裕。
const int MIN_M1 = 5, MAX_M1 = 175;
const int MIN_M2 = 20, MAX_M2 = 165;
const int MIN_M3 = 20, MAX_M3 = 165;
const int MIN_M4 = 75, MAX_M4 = 145;

// 搖桿死區：讀值介於 LOW 與 HIGH 之間視為中立，不動作。
// M3 目前為 500 / 700（中立點偏高），待重新校準後改回對稱值。
const int DEAD_LOW = 400;
const int DEAD_HIGH = 600;
const int DEAD_LOW_M3 = 500;
const int DEAD_HIGH_M3 = 700;

const int STEP = 2; // 每次迴圈角度增減量
const int LOOP_DELAY = 20; // 迴圈間隔（ms），控制轉動速度

// ---------- 狀態 ----------
Servo servoM1, servoM2, servoM3, servoM4;
int valM1 = HOME_M1;
int valM2 = HOME_M2;
int valM3 = HOME_M3;
int valM4 = HOME_M4;

// 依搖桿讀值更新單軸角度，回傳是否改變。
// invert 為 true 時，搖桿方向與角度增減相反（馬達安裝方向顛倒時使用）。
bool updateAxis(int joyValue, int &angle, int minAngle, int maxAngle,
int deadLow, int deadHigh, bool invert) {
int before = angle;
if (joyValue > deadHigh && angle < maxAngle) {
angle += invert? -STEP: STEP;
} else if (joyValue < deadLow && angle > minAngle) {
angle += invert? STEP: -STEP;
}
angle = constrain(angle, minAngle, maxAngle);
return angle!= before;
}

void setup() {
Serial.begin(9600);

// 先寫入歸位角度再 attach，避免開機瞬間馬達亂轉。
servoM1.write(180 - valM1); // M1 輸出反轉，與原始程式一致
servoM2.write(valM2);
servoM3.write(valM3);
servoM4.write(valM4);

servoM1.attach(PIN_M1);
servoM2.attach(PIN_M2);
servoM3.attach(PIN_M3);
servoM4.attach(PIN_M4);

Serial.println("MeArm ready. Home position applied.");
}

void loop() {
bool changed = false;

// M1 底座：搖桿方向正常，輸出端以 180 - val 反轉。
changed |= updateAxis(analogRead(JOY_M1), valM1, MIN_M1, MAX_M1,
DEAD_LOW, DEAD_HIGH, false);
servoM1.write(180 - valM1);

// M2 大臂：馬達安裝方向顛倒，原始程式以實測方向為準。
changed |= updateAxis(analogRead(JOY_M2), valM2, MIN_M2, MAX_M2,
DEAD_LOW, DEAD_HIGH, false);
servoM2.write(valM2);

// M3 小臂：死區使用校準前的 500 / 700。
changed |= updateAxis(analogRead(JOY_M3), valM3, MIN_M3, MAX_M3,
DEAD_LOW_M3, DEAD_HIGH_M3, false);
servoM3.write(valM3);

// M4 夾爪：限位 75–145，避免夾爪機構干涉。
changed |= updateAxis(analogRead(JOY_M4), valM4, MIN_M4, MAX_M4,
DEAD_LOW, DEAD_HIGH, false);
servoM4.write(valM4);

if (changed) {
Serial.print("M1:");
Serial.print(180 - valM1);
Serial.print(" M2:");
Serial.print(valM2);
Serial.print(" M3:");
Serial.print(valM3);
Serial.print(" M4:");
Serial.println(valM4);
}

delay(LOOP_DELAY);
}
