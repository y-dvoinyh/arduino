# Робот с Mecanum-колёсами — управление PS2 GamePad  
Полная документация

---

## 1. Краткое описание

Данный проект — это робот на механум‑колёсах, управляемый геймпадом PlayStation 2 через проводной или беспроводной приёмник.  
Робот поддерживает:

- Плавное аналоговое управление стиками  
- Дрифт передними или всеми колёсами  
- Диагональное движение  
- Повороты вокруг оси  
- Режим следования (Ultrasonic Follow)  
- Режим объезда препятствий (Ultrasonic Avoidance)  
- Автоматическую повторную инициализацию геймпада при потере связи  

---

## 2. Распиновка и подключение адаптера PS2

### Используемый адаптер  
Применяется стандартный 4‑проводный переходник PS2 → Arduino:

| Адаптер PS2 | Arduino |
|-------------|---------|
| **DAT**     | A0 |
| **CMD**     | A1 |
| **ATT / SEL** | A4 |
| **CLK**     | A5 |
| GND         | GND |
| VCC         | +5V |

### Подключение двигателя (как в оригинальном китайском драйвере)

| Название | Arduino | Назначение |
|----------|---------|------------|
| PWM2A | 11 | Motor 1 |
| PWM2B | 3  | Motor 2 |
| PWM0A | 6  | Motor 3 |
| PWM0B | 5  | Motor 4 |
| DIR_CLK | 4 | Clock shift‑регистра |
| DATA | 8 | Data shift‑регистра |
| DIR_LATCH | 12 | Латч направления |
| DIR_EN | 7 | Enable драйвера |

### Подключение ультразвукового датчика

| УЗ датчик | Arduino |
|----------|----------|
| Trig     | A3 |
| Echo     | A2 |

---

## 3. Управление геймпадом

### Левый стик  
- Вперёд / Назад — движение  
- Влево / Вправо — смещение робота  
- Комбинации — диагональное движение  
- Плавная регулировка скорости  

### Правый стик  
- Влево / Вправо — поворот робота  
- Вверх — дрифт влево (передние колёса)  
- Вниз — дрифт вправо (передние колёса)

### Кнопки  
| Кнопка | Функция |
|--------|----------|
| **Triangle** | Вперёд‑влево |
| **Circle** | Вперёд‑вправо |
| **Square** | Назад‑влево |
| **Cross** | Назад‑вправо |
| **L1** | Поворот влево |
| **R1** | Поворот вправо |
| **L2** | Дрифт левый |
| **R2** | Дрифт правый |
| **Select** | Вкл/выкл режима Follow |
| **Start** | Вкл/выкл режима Avoid |
| **Авто‑повторная инициализация** | При потере связи робот сам переподключает геймпад |

---

## 4. Полный итоговый скетч

```cpp
#include <PS2X_lib.h>   // библиотека PS2 геймпада

PS2X ps2x;

// Пины геймпада
#define PS2_DAT  A0   // DATA from pad → Arduino
#define PS2_CMD  A1   // CMD  Arduino → pad
#define PS2_SEL  A4   // ATT (CS)
#define PS2_CLK  A5   // CLK

volatile int Front_Distance;
volatile boolean Flag = true;

// УЗ-датчик
const int Trig = A3;
const int Echo = A2;

// Моторы
const int PWM2A = 11;      //M1 motor
const int PWM2B = 3;       //M2 motor  
const int PWM0A = 6;       //M3 motor 
const int PWM0B = 5;       //M4 motor
const int DIR_CLK   = 4;   // Data input clock line
const int DIR_EN    = 7;   //Enable
const int DATA      = 8;   //Shift register data
const int DIR_LATCH = 12;  // Output memory latch clock

// Коды направлений (из исходника)
const int Move_Forward      = 39;
const int Move_Backward     = 216;
const int Left_Move         = 116;
const int Right_Move        = 139;
const int Right_Rotate      = 149;
const int Left_Rotate       = 106;
const int Stop              = 0;
const int Upper_Left_Move   = 36;
const int Upper_Right_Move  = 3;
const int Lower_Left_Move   = 80;
const int Lower_Right_Move  = 136;
const int Drift_Left        = 20;
const int Drift_Right       = 10;

// Скорости
int Speed1 = 255;
int Speed2 = 255;
int Speed3 = 255;
int Speed4 = 255;

int error = 0;  // код ошибки PS2X

// Режимы
bool followMode = false;
bool avoidMode  = false;

// для отслеживания "нажатия" SELECT/START (edge)
bool prevSelect = false;
bool prevStart  = false;

// для периодического реинита при ошибке
unsigned long lastRetryTime = 0;

// ---------------- ФУНКЦИИ ДВИЖЕНИЯ ----------------

void Motor(int Dir, int s1, int s2, int s3, int s4)
{
  analogWrite(PWM2A, s1);
  analogWrite(PWM2B, s2);
  analogWrite(PWM0A, s3);
  analogWrite(PWM0B, s4);

  digitalWrite(DIR_LATCH, LOW);
  shiftOut(DATA, DIR_CLK, MSBFIRST, Dir);
  digitalWrite(DIR_LATCH, HIGH);
}

float checkdistance() {
  digitalWrite(Trig, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trig, LOW);
  float distance = pulseIn(Echo, HIGH) / 58.0;
  delay(10);
  return distance;
}

void Ultrasonic_Avoidance() 
{
  int Front_Distance = checkdistance();
  
  if (0 < Front_Distance && Front_Distance <= 45) {
    if (Front_Distance <= 20) {
      Flag = !Flag;
      Motor(Stop, 0,0,0,0);
      delay(250);
      Motor(Move_Backward, Speed1,Speed2,Speed3,Speed4);
      delay(200);
      Motor(Stop, 0,0,0,0);
      delay(250);
      if (Flag) {
        Motor(Left_Rotate, Speed1,Speed2,Speed3,Speed4);
      } else {
        Motor(Right_Rotate, Speed1,Speed2,Speed3,Speed4);
      }   
      delay(100);
      Motor(Stop, 0,0,0,0);
      delay(250);

    } else {
      Motor(Stop, 0,0,0,0);
      delay(250);
      if (Flag) {
        Motor(Left_Rotate, Speed1,Speed2,Speed3,Speed4);
      } else {
        Motor(Right_Rotate, Speed1,Speed2,Speed3,Speed4);
      }
      delay(100);
      Motor(Stop, 0,0,0,0);
      delay(250); 
    }

  } else {
    Motor(Move_Forward, 100,100,100,100);
  }
}

void Ultrasonic_Follow() 
{
  Front_Distance = checkdistance();
  if ((Front_Distance >= 0) && (Front_Distance <= 10)) {
    Motor(Move_Backward, Speed1,Speed2,Speed3,Speed4);
    delay(20);
  } else if ((Front_Distance > 10) && (Front_Distance <= 15)) {
    Motor(Stop, 0,0,0,0);
    delay(20);
  } else {
    Motor(Move_Forward, 170,170,170,170);
    delay(20);
  }
}

// ---- вспомогательная для стиков ----
int stickToSpeed(int value, int deadzone) {
  if (value < deadzone) return 0;
  if (value > 127) value = 127;

  const int MIN_SPEED = 60;   // мягкий старт
  const int MAX_SPEED = 200;  // не в полный газ, чтобы не дёргался

  long s = map(value, deadzone, 127, MIN_SPEED, MAX_SPEED);
  if (s < 0)   s = 0;
  if (s > 255) s = 255;
  return (int)s;
}

// ---------------- НАСТРОЙКА ----------------

void setup() {
  // пины моторов
  pinMode(DIR_CLK,   OUTPUT);
  pinMode(DATA,      OUTPUT);
  pinMode(DIR_EN,    OUTPUT);
  pinMode(DIR_LATCH, OUTPUT);
  pinMode(PWM0B,     OUTPUT);
  pinMode(PWM0A,     OUTPUT);
  pinMode(PWM2A,     OUTPUT);
  pinMode(PWM2B,     OUTPUT);

  // как в исходном BT-скетче: EN по умолчанию был LOW
  digitalWrite(DIR_EN, LOW);   // включаем драйвер так же, как было

  // УЗ-датчик
  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);

  // даём время приёмнику и геймпаду проснуться
  delay(1000);

  // инициализация геймпада — несколько попыток
  for (int i = 0; i < 5; i++) {
    error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT,
                                false, false);  // pressures, rumble
    if (error == 0) break;
    delay(300);
  }

  if (error == 0) {
    // Считываем состояние, чтобы не сработали режимы при старте
    ps2x.read_gamepad(false, 0);
    prevSelect = ps2x.Button(PSB_SELECT);
    prevStart  = ps2x.Button(PSB_START);
  }

  Motor(Stop, 0,0,0,0);
}

// ---------------- ГЛАВНЫЙ ЦИКЛ ----------------

void loop() {
  // если геймпад ещё не инициализирован – периодически пробуем снова
  if (error != 0) {
    unsigned long now = millis();
    if (now - lastRetryTime > 1000) {   // пробуем раз в секунду
      lastRetryTime = now;
      error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT,
                                  false, false);
      if (error == 0) {
        ps2x.read_gamepad(false, 0);
        prevSelect = ps2x.Button(PSB_SELECT);
        prevStart  = ps2x.Button(PSB_START);
      }
    }
    Motor(Stop, 0,0,0,0);
    delay(20);
    return;
  }

  ps2x.read_gamepad(false, 0);

  // --- TOGGLE режимов FOLLOW / AVOID по SELECT / START ---
  bool selNow = ps2x.Button(PSB_SELECT);
  bool stNow  = ps2x.Button(PSB_START);

  if (selNow && !prevSelect) {
    followMode = !followMode;
    avoidMode = false;
    Motor(Stop,0,0,0,0);
  }
  if (stNow && !prevStart) {
    avoidMode = !avoidMode;
    followMode = false;
    Motor(Stop,0,0,0,0);
  }
  prevSelect = selNow;
  prevStart  = stNow;

  // --- если включен один из режимов, отдаём им управление ---
  if (followMode) {
    Ultrasonic_Follow();
    return;
  }
  if (avoidMode) {
    Ultrasonic_Avoidance();
    return;
  }

  // ===== СТИКИ: плавное управление =====

  int lx = (int)ps2x.Analog(PSS_LX) - 128;   // -127..+127
  int ly = 128 - (int)ps2x.Analog(PSS_LY);   // вверх +, вниз -
  int rx = (int)ps2x.Analog(PSS_RX) - 128;   // поворот: вправо +, влево -
  int ry = 128 - (int)ps2x.Analog(PSS_RY);   // правый стик: вверх +, вниз -

  const int DEADZONE_MOVE  = 35;
  const int DEADZONE_ROT   = 35;
  const int DEADZONE_DRIFT = 35;

  int adx = abs(lx);
  int ady = abs(ly);
  int arx = abs(rx);
  int ary = abs(ry);

  // 1) Правый стик по X — поворот
  if (arx > DEADZONE_ROT) {
    int sp = stickToSpeed(arx, DEADZONE_ROT);
    if (rx > 0) {
      Motor(Right_Rotate, sp,sp,sp,sp);
    } else {
      Motor(Left_Rotate, sp,sp,sp,sp);
    }
    delay(20);
    return;
  }

  // 2) Правый стик по Y — дрифт передними колесами
  if (ary > DEADZONE_DRIFT) {
    int spF = stickToSpeed(ary, DEADZONE_DRIFT);
    if (ry > 0) {
      // стик вверх — дрифт влево (только передние)
      Motor(Drift_Left, spF, spF, 0, 0);
    } else {
      // стик вниз — дрифт вправо (только передние)
      Motor(Drift_Right, spF, spF, 0, 0);
    }
    delay(20);
    return;
  }

  // 3) Левый стик — движение
  if (adx > DEADZONE_MOVE || ady > DEADZONE_MOVE) {
    int mag = (adx > ady) ? adx : ady;
    int sp = stickToSpeed(mag, DEADZONE_MOVE);

    int dir;

    // почти вперёд/назад
    if (ady >= adx * 13 / 10) {
      if (ly > 0) {
        dir = Move_Forward;
      } else {
        dir = Move_Backward;
      }
    }
    // почти влево/вправо
    else if (adx >= ady * 13 / 10) {
      if (lx > 0) {
        dir = Right_Move;
      } else {
        dir = Left_Move;
      }
    }
    // диагонали
    else {
      if (ly > 0 && lx < 0)      dir = Upper_Left_Move;
      else if (ly > 0 && lx > 0) dir = Upper_Right_Move;
      else if (ly < 0 && lx < 0) dir = Lower_Left_Move;
      else                       dir = Lower_Right_Move;
    }

    Motor(dir, sp,sp,sp,sp);
    delay(20);
    return;
  }

  // ===== Если стики в центре — работаем по КНОПКАМ (как раньше) =====

  // Диагонали:
  if (ps2x.Button(PSB_TRIANGLE)) {
    Motor(Upper_Left_Move, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_CIRCLE)) {
    Motor(Upper_Right_Move, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_SQUARE)) {
    Motor(Lower_Left_Move, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_CROSS)) {
    Motor(Lower_Right_Move, Speed1,Speed2,Speed3,Speed4);
  }

  // Повороты:
  else if (ps2x.Button(PSB_L1)) {
    Motor(Left_Rotate, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_R1)) {
    Motor(Right_Rotate, Speed1,Speed2,Speed3,Speed4);
  }

  // Дрифт:
  else if (ps2x.Button(PSB_L2)) {
    Motor(Drift_Left, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_R2)) {
    Motor(Drift_Right, Speed1,Speed2,Speed3,Speed4);
  }

  // D-pad:
  else if (ps2x.Button(PSB_PAD_UP)) {
    Motor(Move_Forward, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_PAD_DOWN)) {
    Motor(Move_Backward, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_PAD_LEFT)) {
    Motor(Left_Move, Speed1,Speed2,Speed3,Speed4);
  }
  else if (ps2x.Button(PSB_PAD_RIGHT)) {
    Motor(Right_Move, Speed1,Speed2,Speed3,Speed4);
  }
  else {
    Motor(Stop, 0,0,0,0);
  }

  delay(20);
}

```

---

Документация завершена.
