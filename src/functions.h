#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <Adafruit_NeoPixel.h>

extern Adafruit_NeoPixel strip;
extern const int NUM_LEDS;


// ===== палитра из 7 цветов =====
uint32_t palette[7] = {
  strip.Color(255,0,0),     // красный
  strip.Color(255,127,0),   // оранжевый
  strip.Color(255,255,0),   // желтый
  strip.Color(0,255,0),     // зеленый
  strip.Color(0,255,255),   // голубой
  strip.Color(0,0,255),     // синий
  strip.Color(180,0,255)    // фиолетовый
};


// ===== случайный цвет =====
uint32_t randomColor() {
  return palette[random(7)];
}


// ===== очистка ленты =====
void clearStrip() {
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, 0);
  }
  strip.show();
}


// ===== эффект: начало -> конец =====
void effectStartToEnd() {

  Serial.println("effectStartToEnd");

  uint32_t color = randomColor();

  for (int i = 0; i < NUM_LEDS; i++) {

    clearStrip();

    strip.setPixelColor(i, color);

    strip.show();
    delay(40);
  }
}


// ===== эффект: конец -> начало =====
void effectEndToStart() {

  Serial.println("effectEndToStart");

  uint32_t color = randomColor();

  for (int i = NUM_LEDS - 1; i >= 0; i--) {

    clearStrip();

    strip.setPixelColor(i, color);

    strip.show();
    delay(40);
  }
}


// ===== эффект: огоньки навстречу =====
void effectMeetInCenter() {

  Serial.println("effectMeetInCenter");

  uint32_t color1 = randomColor();
  uint32_t color2 = randomColor();

  int left = 0;
  int right = NUM_LEDS - 1;

  while (left <= right) {

    clearStrip();

    strip.setPixelColor(left, color1);
    strip.setPixelColor(right, color2);

    strip.show();
    delay(40);

    left++;
    right--;
  }
}


// ===== эффект: из центра к краям =====
void effectCenterToEdges() {

  Serial.println("effectCenterToEdges");

  uint32_t color = randomColor();

  int center = NUM_LEDS / 2;

  for (int offset = 0; offset <= center; offset++) {

    clearStrip();

    int left = center - offset;
    int right = center + offset;

    if (left >= 0)
      strip.setPixelColor(left, color);

    if (right < NUM_LEDS)
      strip.setPixelColor(right, color);

    strip.show();
    delay(40);
  }
}


// ===== эффект: накопление блоков в центре =====
void effectCenterAccumulation() {

  Serial.println("effectCenterAccumulation");

  int packet = 3;
  int center = NUM_LEDS / 2;

  // буфер состояния ленты
  uint32_t buffer[NUM_LEDS];

  for(int i=0;i<NUM_LEDS;i++)
    buffer[i] = 0;

  int leftTarget = center - 1;
  int rightTarget = center;

  while(leftTarget >= 0 && rightTarget < NUM_LEDS) {

    uint32_t color = randomColor();

    int left = 0;
    int right = NUM_LEDS - 1;

    while(left < leftTarget - packet + 1) {

      // рисуем текущий кадр
      for(int i=0;i<NUM_LEDS;i++)
        strip.setPixelColor(i, buffer[i]);

      // левый пакет
      for(int i=0;i<packet;i++)
        strip.setPixelColor(left + i, color);

      // правый пакет
      for(int i=0;i<packet;i++)
        strip.setPixelColor(right - i, color);

      strip.show();
      delay(25);

      left++;
      right--;
    }

    // фиксируем пакет в центре
    for(int i=0;i<packet;i++) {

      buffer[leftTarget - i + 1] = color;
      buffer[rightTarget + i] = color;

    }

    leftTarget -= packet;
    rightTarget += packet;

    delay(120);
  }

  delay(1000);
}
void effectMosaicWave() {
  Serial.println("effectMosaicWave");

  const int blockSize = 3; // размер блока
  const int waveSteps = 15; // сколько шагов для смещения
  uint32_t stripBuffer[NUM_LEDS];

  // очищаем буфер
  for(int i=0;i<NUM_LEDS;i++) stripBuffer[i] = 0;

  // создаем "случайные блоки"
  for(int step=0; step<NUM_LEDS/2; step++) {

    // случайное положение
    int pos = random(NUM_LEDS - blockSize);
    uint32_t color = randomColor();

    for(int i=0;i<blockSize;i++) {
      stripBuffer[pos + i] = color;
    }

    // рисуем текущий буфер
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);
    strip.show();
    delay(50);

    // создаем "волны" смещения
    for(int w=0; w<waveSteps; w++) {
      for(int i=NUM_LEDS-1; i>0; i--) {
        stripBuffer[i] = stripBuffer[i-1]; // сдвиг вправо
      }
      stripBuffer[0] = 0; // свободное место слева

      for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);
      strip.show();
      delay(30);
    }
  }

  delay(800);
}

void effectCenterExplosion() {
  Serial.println("effectCenterExplosion");

  const int blockCount = 6;       // сколько блоков появится в центре
  const int expansionSteps = NUM_LEDS / 2;  // шаги расширения к краям
  uint32_t stripBuffer[NUM_LEDS];

  // очищаем буфер
  for(int i=0;i<NUM_LEDS;i++) stripBuffer[i] = 0;

  int center = NUM_LEDS / 2;

  // 1. создаем блоки в центре
  for(int b=0; b<blockCount; b++) {
    int offset = random(-3,4); // случайное смещение блока относительно центра
    uint32_t color = randomColor();
    int pos = center + offset;
    if(pos >= 0 && pos < NUM_LEDS) stripBuffer[pos] = color;
  }

  // рисуем начальные блоки
  for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);
  strip.show();
  delay(300);

  // 2. расширяем блоки к краям
  for(int step=1; step<=expansionSteps; step++) {
    uint32_t newBuffer[NUM_LEDS];
    for(int i=0;i<NUM_LEDS;i++) newBuffer[i] = 0;

    for(int i=0;i<NUM_LEDS;i++) {
      if(stripBuffer[i] != 0) {
        int left = i - step;
        int right = i + step;

        if(left >= 0) newBuffer[left] = stripBuffer[i];
        if(right < NUM_LEDS) newBuffer[right] = stripBuffer[i];
        newBuffer[i] = stripBuffer[i]; // сохраняем центральный блок
      }
    }

    // копируем обратно в буфер
    for(int i=0;i<NUM_LEDS;i++) stripBuffer[i] = newBuffer[i];

    // рисуем
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);
    strip.show();
    delay(40);
  }

  delay(800);
}
void effectColorCrossing() {
  Serial.println("effectColorCrossing");

  const int center = NUM_LEDS / 2;
  const int spreadSteps = center;   // шаги до края
  const int repetitions = 3;        // сколько раз повторяем цикл
  uint32_t stripBuffer[NUM_LEDS];

  for(int rep = 0; rep < repetitions; rep++) {
    // очищаем буфер
    for(int i=0;i<NUM_LEDS;i++) stripBuffer[i] = 0;

    // задаем 2 случайных цвета для центрального заряда
    uint32_t colorLeft = randomColor();
    uint32_t colorRight = randomColor();

    for(int step = 0; step <= spreadSteps; step++) {
      // очищаем текущий кадр
      for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i,0);

      int leftPos = center - step;
      int rightPos = center + step;

      if(leftPos >= 0) {
        // если там уже что-то есть — суммируем цвета
        uint32_t prev = stripBuffer[leftPos];
        if(prev != 0) {
          stripBuffer[leftPos] = strip.Color(
            min(255, ((prev >> 16) & 0xFF) + ((colorLeft >> 16) & 0xFF)),
            min(255, ((prev >> 8) & 0xFF) + ((colorLeft >> 8) & 0xFF)),
            min(255, (prev & 0xFF) + (colorLeft & 0xFF))
          );
        } else {
          stripBuffer[leftPos] = colorLeft;
        }
      }

      if(rightPos < NUM_LEDS) {
        uint32_t prev = stripBuffer[rightPos];
        if(prev != 0) {
          stripBuffer[rightPos] = strip.Color(
            min(255, ((prev >> 16) & 0xFF) + ((colorRight >> 16) & 0xFF)),
            min(255, ((prev >> 8) & 0xFF) + ((colorRight >> 8) & 0xFF)),
            min(255, (prev & 0xFF) + (colorRight & 0xFF))
          );
        } else {
          stripBuffer[rightPos] = colorRight;
        }
      }

      // рисуем текущий кадр
      for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);
      strip.show();
      delay(40);
    }

    // задержка перед новым циклом
    delay(300);
  }
}
void effectEdgeAccumulation() {
  Serial.println("effectEdgeAccumulation");

  const int totalSteps = NUM_LEDS;   // 120 шагов
  uint32_t stripBuffer[NUM_LEDS];     // массив текущего состояния ленты
  for(int i=0;i<NUM_LEDS;i++) stripBuffer[i] = 0;

  int leftEdge = 0;
  int rightEdge = NUM_LEDS - 1;
  int stepDelay = 40; // задержка между шагами огонька

  // Начальный огонёк
  int position = 0; 
  int direction = 1; // 1 — в конец, -1 — в начало
  uint32_t currentColor = randomColor();

  while(leftEdge <= rightEdge) {
    clearStrip();

    // Рисуем уже накопленные цвета
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);

    // Рисуем текущий огонёк
    strip.setPixelColor(position, currentColor);

    strip.show();
    delay(stepDelay);

    // Двигаем огонёк
    position += direction;

    // Если достиг края — фиксируем цвет и создаём новый огонёк
    if(position <= leftEdge) {
      stripBuffer[leftEdge] = currentColor; // фиксируем цвет на левом краю
      leftEdge++;                            // сдвигаем левый край
      direction = 1;                         // меняем направление
      position = leftEdge;                   // старт следующего огонька
      currentColor = randomColor();          // новый цвет
    } 
    else if(position >= rightEdge) {
      stripBuffer[rightEdge] = currentColor; // фиксируем цвет на правом краю
      rightEdge--;                            // сдвигаем правый край
      direction = -1;                         // меняем направление
      position = rightEdge;                   // старт следующего огонька
      currentColor = randomColor();           // новый цвет
    }
  }

  // Финальный показ всех накопленных цветов
  for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, stripBuffer[i]);
  strip.show();
  delay(500);
}
// ===== эффект: плавная цветовая волна =====
void effectColorWave() {
  Serial.println("effectColorWave");

  const int waveLength = 10;  // длина волны в светодиодах
  const int delayMs = 50;     // задержка между шагами

  // создаём массив текущих цветов
  uint32_t waveBuffer[NUM_LEDS];
  for(int i=0; i<NUM_LEDS; i++) waveBuffer[i] = 0;

  // выбираем случайный базовый цвет
  uint32_t baseColor = randomColor();

  // волна движется по всей ленте
  for(int start=0; start<NUM_LEDS + waveLength; start++) {

    for(int i=0; i<NUM_LEDS; i++) {
      // создаём градиент волны
      int distance = start - i;
      if(distance >= 0 && distance < waveLength) {
        // уменьшаем яркость к краям волны
        float factor = 1.0 - (float)distance / waveLength;
        uint8_t r = ((baseColor >> 16) & 0xFF) * factor;
        uint8_t g = ((baseColor >> 8) & 0xFF) * factor;
        uint8_t b = (baseColor & 0xFF) * factor;
        waveBuffer[i] = strip.Color(r, g, b);
      } else {
        waveBuffer[i] = 0;
      }
    }

    // рисуем текущий кадр
    for(int i=0; i<NUM_LEDS; i++) strip.setPixelColor(i, waveBuffer[i]);
    strip.show();
    delay(delayMs);
  }
}
// ===== эффект: движущаяся радуга =====
void effectRainbowFlow() {
  Serial.println("effectRainbowFlow");

  const int delayMs = 50;   // задержка между шагами
  const int cycles = 3;     // сколько раз пройти по всей ленте

  for(int c = 0; c < cycles; c++) {
    for(int shift = 0; shift < NUM_LEDS; shift++) {
      for(int i = 0; i < NUM_LEDS; i++) {
        // выбираем цвет из палитры, смещая индекс
        uint32_t color = palette[(i + shift) % 7];
        strip.setPixelColor(i, color);
      }
      strip.show();
      delay(delayMs);
    }
  }
}
// ===== эффект: пульсирующие огоньки =====
void effectBreathingDots() {
  Serial.println("effectBreathingDots");

  const int numDots = 5;       // сколько точек на ленте
  const int steps = 50;        // количество шагов яркости
  const int delayMs = 20;      // задержка между шагами
  int positions[numDots];       // позиции точек на ленте

  // случайное расположение точек
  for(int i=0;i<numDots;i++) {
    positions[i] = random(NUM_LEDS);
  }

  // основной цикл пульсации
  for(int cycle = 0; cycle < 5; cycle++) { // повторяем 5 раз
    // нарастающая яркость
    for(int s=0; s<=steps; s++) {
      clearStrip();
      for(int i=0;i<numDots;i++) {
        uint32_t baseColor = randomColor();
        // изменяем яркость пропорционально шагу
        uint8_t r = ((baseColor >> 16) & 0xFF) * s / steps;
        uint8_t g = ((baseColor >> 8) & 0xFF) * s / steps;
        uint8_t b = (baseColor & 0xFF) * s / steps;
        strip.setPixelColor(positions[i], strip.Color(r,g,b));
      }
      strip.show();
      delay(delayMs);
    }

    // убывающая яркость
    for(int s=steps; s>=0; s--) {
      clearStrip();
      for(int i=0;i<numDots;i++) {
        uint32_t baseColor = randomColor();
        uint8_t r = ((baseColor >> 16) & 0xFF) * s / steps;
        uint8_t g = ((baseColor >> 8) & 0xFF) * s / steps;
        uint8_t b = (baseColor & 0xFF) * s / steps;
        strip.setPixelColor(positions[i], strip.Color(r,g,b));
      }
      strip.show();
      delay(delayMs);
    }

    // меняем позиции точек для следующего цикла
    for(int i=0;i<numDots;i++) {
      positions[i] = random(NUM_LEDS);
    }
  }
}

// ===== эффект: метеоры с хвостами =====
void effectMeteorShower() {
  Serial.println("effectMeteorShower");

  const int meteorCount = 3;       // количество метеоров
  const int tailLength = 8;        // длина хвоста
  const int steps = NUM_LEDS + tailLength;
  const int baseDelay = 30;        // базовая задержка

  // массивы для метеоров: позиция и цвет
  int positions[meteorCount];
  uint32_t colors[meteorCount];
  int directions[meteorCount];      // направление движения: 1 – вправо, -1 – влево
  int delays[meteorCount];          // индивидуальная скорость

  // инициализация
  for(int i=0;i<meteorCount;i++) {
    positions[i] = random(NUM_LEDS);
    colors[i] = randomColor();
    directions[i] = 1; // все движутся вправо
    delays[i] = baseDelay + random(20); // немного разной скорости
  }

  // основной цикл движения
  for(int step=0; step<steps; step++) {
    clearStrip();

    for(int m=0;m<meteorCount;m++) {
      // рисуем хвост метеора
      for(int t=0; t<tailLength; t++) {
        int pos = positions[m] - t * directions[m];
        if(pos >= 0 && pos < NUM_LEDS) {
          // уменьшаем яркость по длине хвоста
          float factor = (float)(tailLength - t) / tailLength;
          uint8_t r = ((colors[m] >> 16) & 0xFF) * factor;
          uint8_t g = ((colors[m] >> 8) & 0xFF) * factor;
          uint8_t b = (colors[m] & 0xFF) * factor;
          strip.setPixelColor(pos, strip.Color(r,g,b));
        }
      }

      // движение метеора
      positions[m] += directions[m];

      // случайно менять цвет после прохождения
      if(positions[m] >= NUM_LEDS || positions[m] < 0) {
        directions[m] *= -1;           // меняем направление
        positions[m] = constrain(positions[m], 0, NUM_LEDS-1);
        colors[m] = randomColor();     // новый цвет
      }
    }

    strip.show();

    // маленькая задержка для каждого метеора
    int maxDelay = 0;
    for(int m=0;m<meteorCount;m++) {
      if(delays[m] > maxDelay) maxDelay = delays[m];
    }
    delay(maxDelay / meteorCount);
  }
}
void effectDiscoExplosion() {
  Serial.println("effectDiscoExplosion");

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = 0;

  int duration = 20000; // всего эффект ~20 секунд
  int stepDelay = 50;
  int steps = duration / stepDelay;

  // ===== стадия 1: накопление света =====
  for(int s=0; s<steps/3; s++) {
    int pos = random(NUM_LEDS);
    buffer[pos] = randomColor();
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(stepDelay);
  }

  // ===== стадия 2: апдейт/смена цвета =====
  for(int s=0; s<steps/3; s++) {
    for(int i=0;i<NUM_LEDS;i++) {
      if(buffer[i] != 0) buffer[i] = randomColor();
    }
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(stepDelay);
  }

  // ===== стадия 3: вау-эффект =====
  for(int s=0; s<steps/3; s++) {
    for(int i=0;i<NUM_LEDS;i++) {
      int r = random(0, 256);
      int g = random(0, 256);
      int b = random(0, 256);
      strip.setPixelColor(i, strip.Color(r,g,b));
    }
    strip.show();
    delay(30);
  }

  // финальный сброс
  clearStrip();
}
void effectFlowVector() {
  Serial.println("effectFlowVector");

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = 0;

  int duration = 20000; // ~20 секунд
  int stepDelay = 40;
  int steps = duration / stepDelay;

  int vectorPos = NUM_LEDS / 2; // стартуем с центра
  int vectorDir = 1;             // направление движения (1 - вправо, -1 - влево)
  int vectorSpeed = 2;           // сколько LED за шаг

  // ===== стадия 1: накопление =====
  for(int s=0; s<steps/3; s++) {
    // добавляем «энергетические блоки»
    for(int i=0;i<vectorSpeed;i++) {
      int pos = vectorPos + i;
      if(pos >= 0 && pos < NUM_LEDS) buffer[pos] = randomColor();
    }

    // рисуем буфер
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(stepDelay);

    // движем вектор
    vectorPos += vectorDir * vectorSpeed;
    if(vectorPos <= 0 || vectorPos >= NUM_LEDS-1) vectorDir *= -1; // отскакиваем от края
  }

  // ===== стадия 2: поток/развитие =====
  for(int s=0; s<steps/3; s++) {
    // сдвигаем весь буфер в сторону движения
    if(vectorDir > 0) {
      for(int i=NUM_LEDS-1;i>0;i--) buffer[i] = buffer[i-1];
      buffer[0] = randomColor();
    } else {
      for(int i=0;i<NUM_LEDS-1;i++) buffer[i] = buffer[i+1];
      buffer[NUM_LEDS-1] = randomColor();
    }

    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(stepDelay);
  }

  // ===== стадия 3: залипательный вау =====
  for(int s=0; s<steps/3; s++) {
    // создаем «энергетические волны»
    for(int i=0;i<NUM_LEDS;i++) {
      int brightness = abs((i + s*3) % 50 - 25) * 10; // градиентная волна
      uint32_t color = strip.Color(
        min(255, (brightness + random(50)) % 256),
        min(255, (255 - brightness) % 256),
        min(255, (brightness*2) % 256)
      );
      strip.setPixelColor(i, color);
    }
    strip.show();
    delay(30);
  }

  clearStrip();
}
void effectLayeredRun() {
  Serial.println("effectLayeredRun");

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = strip.Color(0, 0, 0); // стартуем с чёрного

  // ===== слой 0: базовый цвет =====
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = strip.Color(0,255,0); // зелёный фон
  for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
  strip.show();
  delay(500);

  // ===== слой 1: синий огонёк =====
  for(int pos=0; pos<NUM_LEDS; pos++) {
    // уменьшаем яркость прошлых LED
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = max(0, r - 0);      // красного нет
      g = max(0, g - 5);      // зелёный слегка тускнеет
      b = max(0, b - 15);     // синий тускнеет
      buffer[i] = strip.Color(r,g,b);
    }

    // синий огонёк
    buffer[pos] = strip.Color(0,50,255);

    // рисуем
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(30);
  }

  // ===== слой 2: красный огонёк обратный =====
  for(int pos=NUM_LEDS-1; pos>=0; pos--) {
    // слегка меняем фон под красным
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = min(255,r+10);
      g = max(0,g-5);
      b = max(0,b-5);
      buffer[i] = strip.Color(r,g,b);
    }

    buffer[pos] = strip.Color(255,0,0); // красный огонёк

    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(40);
  }

  // ===== слой 3: суперскоростной пробег =====
  int speed = 1; // огонёк за один шаг
  int fastSteps = NUM_LEDS / speed;
  for(int step=0; step<fastSteps; step++) {
    int pos = step*speed;
    if(pos < NUM_LEDS) buffer[pos] = strip.Color(255,255,255); // белый огонёк

    // легкое затухание всего остального
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = max(0,r-30);
      g = max(0,g-30);
      b = max(0,b-30);
      buffer[i] = strip.Color(r,g,b);
    }

    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(5); // супербыстро
  }

  // ===== финальный эффект: легкое мерцание =====
  for(int t=0; t<20; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = min(255, r + random(0,30));
      g = min(255, g + random(0,30));
      b = min(255, b + random(0,30));
      strip.setPixelColor(i, strip.Color(r,g,b));
    }
    strip.show();
    delay(40);
  }

  clearStrip();
}
void effectEpicDisco() {
  Serial.println("effectEpicDisco");

  uint32_t buffer[NUM_LEDS];

  // ===== слой 0: градиент фон =====
  for(int i=0;i<NUM_LEDS;i++) {
    uint8_t g = map(i, 0, NUM_LEDS-1, 150, 50); // зелёный градиент
    uint8_t b = map(i, 0, NUM_LEDS-1, 50, 150); // голубой градиент
    buffer[i] = strip.Color(0, g, b);
    strip.setPixelColor(i, buffer[i]);
  }
  strip.show();
  delay(500);

  // ===== слой 1: встречные огоньки =====
  int left = 0;
  int right = NUM_LEDS-1;
  while(left <= right) {
    // затухание предыдущих LED
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = max(0, r - 10);
      g = max(0, g - 5);
      b = max(0, b - 10);
      buffer[i] = strip.Color(r,g,b);
    }

    // новые огоньки
    buffer[left] = strip.Color(0,50,255);   // синий
    buffer[right] = strip.Color(255,0,0);   // красный

    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(30);

    left++;
    right--;
  }

  // ===== слой 2: случайные вспышки =====
  for(int t=0; t<30; t++) {
    int pos = random(NUM_LEDS);
    buffer[pos] = strip.Color(random(150,255), random(150,255), random(150,255));
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(50);
    // лёгкое затухание после вспышки
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      buffer[i] = strip.Color(max(0,r-30), max(0,g-30), max(0,b-30));
    }
  }

  // ===== слой 3: суперскоростной белый поток с распылением =====
  for(int pos=0; pos<NUM_LEDS; pos++) {
    // наносим белый огонёк и лёгкий «шлейф»
    buffer[pos] = strip.Color(255,255,255);
    if(pos>0) buffer[pos-1] = strip.Color(180,180,180);
    if(pos>1) buffer[pos-2] = strip.Color(100,100,100);
    if(pos<NUM_LEDS-1) buffer[pos+1] = strip.Color(180,180,180);
    if(pos<NUM_LEDS-2) buffer[pos+2] = strip.Color(100,100,100);

    for(int i=0;i<NUM_LEDS;i++) {
      // небольшое затухание всего остального
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = max(0,r-20);
      g = max(0,g-20);
      b = max(0,b-20);
      buffer[i] = strip.Color(r,g,b);
    }

    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(5); // супербыстро
  }

  // ===== финальный эффект: смешивание всех цветов =====
  for(int t=0; t<25; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;
      r = min(255, r + random(0,50));
      g = min(255, g + random(0,50));
      b = min(255, b + random(0,50));
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(30);
  }

  clearStrip();
}
void effectMelancholy() {
  Serial.println("effectMelancholy - color enhanced");

  uint32_t buffer[NUM_LEDS];

  // ===== базовый градиент =====
  for(int i=0;i<NUM_LEDS;i++) {
    uint8_t b = 20 + i/3;               // глубина синего
    uint8_t g = i / 8;                  // легкая зелёная нотка
    uint8_t r = i / 12;                 // чуть красного для фиолетового
    buffer[i] = strip.Color(r, g, b);
    strip.setPixelColor(i, buffer[i]);
  }
  strip.show();
  delay(500);

  const int duration = 20000; // 20 секунд
  const int fps = 30;
  const int frames = duration / (1000 / fps);

  const int pointsCount = 8;          // количество медленных огоньков
  float positions[pointsCount];
  float speeds[pointsCount];
  uint32_t colors[pointsCount];

  // ===== инициализация огоньков =====
  for(int p=0;p<pointsCount;p++) {
    positions[p] = random(NUM_LEDS);
    speeds[p] = random(3,12)/10.0;    // разные скорости
    colors[p] = strip.Color(0, random(40,80), random(80,180)); // холодные тона
  }

  for(int f=0; f<frames; f++) {

    // ===== пульсация фона =====
    float pulse = (sin(f*0.07) + 1.0)/2.0; // медленная пульсация
    for(int i=0;i<NUM_LEDS;i++) {
      uint8_t r = ((buffer[i]>>16)&0xFF) * 0.6; // приглушаем
      uint8_t g = ((buffer[i]>>8)&0xFF) * 0.6 + pulse*40;
      uint8_t b = (buffer[i]&0xFF) * 0.6 + pulse*60;
      buffer[i] = strip.Color(r, g, b);
    }

    // ===== движение огоньков =====
    for(int p=0;p<pointsCount;p++) {
      positions[p] += speeds[p];
      if(positions[p] >= NUM_LEDS) positions[p] = 0;
      int pos = (int)positions[p];

      // основной свет огонька
      buffer[pos] = colors[p];

      // мягкий след
      if(pos>0) {
        uint32_t prev = buffer[pos-1];
        uint8_t r = ((prev>>16)&0xFF)/2 + ((colors[p]>>16)&0xFF)/2;
        uint8_t g = ((prev>>8)&0xFF)/2 + ((colors[p]>>8)&0xFF)/2;
        uint8_t b = (prev&0xFF)/2 + (colors[p]&0xFF)/2;
        buffer[pos-1] = strip.Color(r,g,b);
      }
    }

    // ===== случайные вспышки =====
    if(random(100) < 6) {
      int spark = random(NUM_LEDS);
      uint32_t sparkColor = strip.Color(random(20,60), random(20,60), random(100,200));
      buffer[spark] = sparkColor;
    }

    // ===== отрисовка =====
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  // ===== финальное затухание =====
  for(int t=0; t<80; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c >> 16) & 0xFF;
      uint8_t g = (c >> 8) & 0xFF;
      uint8_t b = c & 0xFF;

      r = max(0,r-2);
      g = max(0,g-3);
      b = max(0,b-4);

      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(50);
  }

  clearStrip();
}
void effectMelancholy_v2() {
  Serial.println("effectMelancholy v2.0");

  uint32_t buffer[NUM_LEDS];

  // ===== базовый градиент фона =====
  for(int i=0; i<NUM_LEDS; i++) {
    uint8_t r = i / 20;                // легкий фиолетовый
    uint8_t g = i / 15;                // холодная зеленая нотка
    uint8_t b = 40 + i / 2;            // глубокий синий
    buffer[i] = strip.Color(r,g,b);
    strip.setPixelColor(i, buffer[i]);
  }
  strip.show();
  delay(500);

  const int duration = 20000; // 20 секунд
  const int fps = 30;
  const int frames = duration / (1000 / fps);

  const int pointsCount = 10;          // количество меланхоличных огоньков
  float positions[pointsCount];
  float speeds[pointsCount];
  uint32_t colors[pointsCount];

  // ===== инициализация огоньков =====
  for(int p=0; p<pointsCount; p++) {
    positions[p] = random(NUM_LEDS);
    speeds[p] = random(2,10)/10.0;     // разные скорости
    colors[p] = strip.Color(
      random(10,40),                    // немного красного для фиолетового
      random(10,50),                    // холодная зеленая нотка
      random(80,180)                    // насыщенный синий
    );
  }

  for(int f=0; f<frames; f++) {

    // ===== пульсация фона =====
    float pulse = (sin(f*0.06) + 1.0)/2.0; // медленная пульсация
    for(int i=0; i<NUM_LEDS; i++) {
      uint8_t r = ((buffer[i]>>16)&0xFF)*0.7;
      uint8_t g = ((buffer[i]>>8)&0xFF)*0.7 + pulse*30;
      uint8_t b = (buffer[i]&0xFF)*0.7 + pulse*50;
      buffer[i] = strip.Color(r,g,b);
    }

    // ===== движение огоньков =====
    for(int p=0; p<pointsCount; p++) {
      positions[p] += speeds[p];
      if(positions[p] >= NUM_LEDS) positions[p] = 0;
      int pos = (int)positions[p];

      // основной цвет огонька
      buffer[pos] = colors[p];

      // мягкий след
      if(pos>0) {
        uint32_t prev = buffer[pos-1];
        uint8_t r = ((prev>>16)&0xFF)/2 + ((colors[p]>>16)&0xFF)/2;
        uint8_t g = ((prev>>8)&0xFF)/2 + ((colors[p]>>8)&0xFF)/2;
        uint8_t b = (prev&0xFF)/2 + (colors[p]&0xFF)/2;
        buffer[pos-1] = strip.Color(r,g,b);
      }
      if(pos<NUM_LEDS-1) {
        uint32_t next = buffer[pos+1];
        uint8_t r = ((next>>16)&0xFF)/2 + ((colors[p]>>16)&0xFF)/2;
        uint8_t g = ((next>>8)&0xFF)/2 + ((colors[p]>>8)&0xFF)/2;
        uint8_t b = (next&0xFF)/2 + (colors[p]&0xFF)/2;
        buffer[pos+1] = strip.Color(r,g,b);
      }
    }

    // ===== меланхоличные вспышки =====
    if(random(100) < 8) {
      int spark = random(NUM_LEDS);
      uint32_t sparkColor = strip.Color(
        random(20,50),
        random(20,50),
        random(100,220)
      );
      buffer[spark] = sparkColor;
    }

    // ===== рисуем кадр =====
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  // ===== финальное плавное затухание =====
  for(int t=0; t<100; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, ((c>>16)&0xFF)-2);
      uint8_t g = max(0, ((c>>8)&0xFF)-3);
      uint8_t b = max(0, (c&0xFF)-4);
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(40);
  }

  clearStrip();
}
void effectMelancholy_v3() {
  Serial.println("effectMelancholy v3.0");

  uint32_t buffer[NUM_LEDS];

  // ===== базовый градиент фона =====
  for(int i=0; i<NUM_LEDS; i++) {
    uint8_t r = i / 30;          // фиолетовая нотка
    uint8_t g = i / 20;          // холодная зеленая
    uint8_t b = 60 + i / 2;      // глубокий синий
    buffer[i] = strip.Color(r,g,b);
    strip.setPixelColor(i, buffer[i]);
  }
  strip.show();
  delay(500);

  const int duration = 20000;   // 20 секунд
  const int fps = 40;
  const int frames = duration / (1000 / fps);

  const int pointsCount = 12;   // количество огоньков
  float positions[pointsCount];
  float speeds[pointsCount];
  float phases[pointsCount];    // для синусоидального пульса
  uint32_t colors[pointsCount];

  // ===== инициализация огоньков =====
  for(int p=0; p<pointsCount; p++) {
    positions[p] = random(NUM_LEDS);
    speeds[p] = random(1,8)/10.0;     // разные скорости
    phases[p] = random(1000)/1000.0 * TWO_PI;  // случайная фаза
    colors[p] = strip.Color(
      random(20,50),                   // немного красного
      random(20,60),                   // холодная зелень
      random(80,180)                   // синий
    );
  }

  for(int f=0; f<frames; f++) {

    // ===== плавное движение градиента фона =====
    float waveShift = sin(f*0.03) * 20; // синусоидальная волна
    for(int i=0; i<NUM_LEDS; i++) {
      uint8_t r = ((buffer[i]>>16)&0xFF)*0.7 + sin((i+waveShift)*0.05)*15;
      uint8_t g = ((buffer[i]>>8)&0xFF)*0.7 + sin((i+waveShift)*0.04)*20;
      uint8_t b = (buffer[i]&0xFF)*0.7 + sin((i+waveShift)*0.03)*30;
      buffer[i] = strip.Color(r,g,b);
    }

    // ===== движение и пульсация огоньков =====
    for(int p=0; p<pointsCount; p++) {
      positions[p] += speeds[p];
      if(positions[p] >= NUM_LEDS) positions[p] = 0;
      int pos = (int)positions[p];

      // синусоидальная яркость
      float pulse = (sin(f*0.2 + phases[p]) + 1.0)/2.0; // от 0 до 1
      uint8_t r = ((colors[p]>>16)&0xFF) * (0.5 + 0.5*pulse);
      uint8_t g = ((colors[p]>>8)&0xFF) * (0.5 + 0.5*pulse);
      uint8_t b = (colors[p]&0xFF) * (0.5 + 0.5*pulse);

      buffer[pos] = strip.Color(r,g,b);

      // мягкий след
      if(pos>0) {
        uint32_t prev = buffer[pos-1];
        uint8_t rr = ((prev>>16)&0xFF)/2 + r/2;
        uint8_t gg = ((prev>>8)&0xFF)/2 + g/2;
        uint8_t bb = (prev&0xFF)/2 + b/2;
        buffer[pos-1] = strip.Color(rr,gg,bb);
      }
      if(pos<NUM_LEDS-1) {
        uint32_t next = buffer[pos+1];
        uint8_t rr = ((next>>16)&0xFF)/2 + r/2;
        uint8_t gg = ((next>>8)&0xFF)/2 + g/2;
        uint8_t bb = (next&0xFF)/2 + b/2;
        buffer[pos+1] = strip.Color(rr,gg,bb);
      }
    }

    // ===== редкие драматические вспышки =====
    if(random(100) < 6) {
      int spark = random(NUM_LEDS);
      uint32_t sparkColor = strip.Color(
        random(30,70),
        random(30,70),
        random(150,255)
      );
      buffer[spark] = sparkColor;
    }

    // ===== рисуем кадр =====
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  // ===== эпическое затухание =====
  for(int t=0; t<120; t++) {
    float fadePulse = (sin(t*0.1) + 1.0)/2.0; // дыхание при затухании
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, (int)(((c>>16)&0xFF) * (1.0 - t/120.0) * fadePulse));
      uint8_t g = max(0, (int)(((c>>8)&0xFF) * (1.0 - t/120.0) * fadePulse));
      uint8_t b = max(0, (int)((c&0xFF) * (1.0 - t/120.0) * fadePulse));
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(25);
  }

  clearStrip();
}

void effectMelancholy_v4() {
  Serial.println("effectMelancholy v4 - epic 20s");

  uint32_t buffer[NUM_LEDS];

  // ===== инициализация градиента фона =====
  for(int i=0;i<NUM_LEDS;i++) {
    uint8_t r = 10 + i/15;        // мягкий красный
    uint8_t g = 20 + i/10;        // холодный зеленый
    uint8_t b = 80 + i/2;         // глубокий синий
    buffer[i] = strip.Color(r,g,b);
    strip.setPixelColor(i, buffer[i]);
  }
  strip.show();
  delay(300);

  const int duration = 20000;   // 20 секунд
  const int fps = 50;
  const int frames = duration / (1000 / fps);

  const int pointsCount = 15;
  float positions[pointsCount];
  float speeds[pointsCount];
  float phases[pointsCount];
  uint32_t colors[pointsCount];

  // ===== инициализация огоньков =====
  for(int p=0;p<pointsCount;p++){
    positions[p] = random(NUM_LEDS);
    speeds[p] = random(2,10)/10.0;
    phases[p] = random(1000)/1000.0 * TWO_PI;
    colors[p] = strip.Color(random(30,80), random(30,90), random(120,200));
  }

  for(int f=0; f<frames; f++){

    // ===== фоновые волны =====
    float waveShift = sin(f*0.04)*20;
    for(int i=0;i<NUM_LEDS;i++){
      uint8_t r = ((buffer[i]>>16)&0xFF)*0.6 + sin((i+waveShift)*0.05)*20;
      uint8_t g = ((buffer[i]>>8)&0xFF)*0.6 + sin((i+waveShift)*0.04)*25;
      uint8_t b = (buffer[i]&0xFF)*0.6 + sin((i+waveShift)*0.03)*30;
      buffer[i] = strip.Color(r,g,b);
    }

    // ===== движение и пульсация огоньков =====
    for(int p=0;p<pointsCount;p++){
      positions[p] += speeds[p];
      if(positions[p]>=NUM_LEDS) positions[p]=0;
      int pos = (int)positions[p];

      float pulse = (sin(f*0.3 + phases[p]) + 1.0)/2.0; 
      uint8_t r = ((colors[p]>>16)&0xFF)*(0.4 + 0.6*pulse);
      uint8_t g = ((colors[p]>>8)&0xFF)*(0.4 + 0.6*pulse);
      uint8_t b = (colors[p]&0xFF)*(0.4 + 0.6*pulse);

      buffer[pos] = strip.Color(r,g,b);

      // мягкий след
      if(pos>1){
        uint32_t prev = buffer[pos-1];
        buffer[pos-1] = strip.Color(
          ((prev>>16)&0xFF)/2 + r/2,
          ((prev>>8)&0xFF)/2 + g/2,
          (prev&0xFF)/2 + b/2
        );
      }
      if(pos<NUM_LEDS-2){
        uint32_t next = buffer[pos+1];
        buffer[pos+1] = strip.Color(
          ((next>>16)&0xFF)/2 + r/2,
          ((next>>8)&0xFF)/2 + g/2,
          (next&0xFF)/2 + b/2
        );
      }
    }

    // ===== редкие вспышки-импульсы =====
    if(random(100)<8){
      int spark = random(NUM_LEDS);
      uint32_t sparkColor = strip.Color(random(40,90), random(40,100), random(150,255));
      buffer[spark] = sparkColor;
      if(spark>0) buffer[spark-1]=sparkColor;
      if(spark<NUM_LEDS-1) buffer[spark+1]=sparkColor;
    }

    // ===== отрисовка кадра =====
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  // ===== эпическое дыхание/затухание =====
  for(int t=0;t<120;t++){
    float fadePulse = (sin(t*0.12)+1.0)/2.0;
    for(int i=0;i<NUM_LEDS;i++){
      uint32_t c = buffer[i];
      uint8_t r = max(0,(int)(((c>>16)&0xFF)*(1.0 - t/120.0)*fadePulse));
      uint8_t g = max(0,(int)(((c>>8)&0xFF)*(1.0 - t/120.0)*fadePulse));
      uint8_t b = max(0,(int)((c&0xFF)*(1.0 - t/120.0)*fadePulse));
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(20);
  }

  clearStrip();
}
void effectMelancholy_v5() {
  Serial.println("effectMelancholy v5 - epic 20s");

  const int duration = 20000; // 20 секунд
  const int fps = 50;
  const int frames = duration / (1000 / fps);

  uint32_t buffer[NUM_LEDS];

  // ===== инициализация фонового градиента =====
  for (int i = 0; i < NUM_LEDS; i++) {
    uint8_t r = 10 + i / 20;
    uint8_t g = 20 + i / 10;
    uint8_t b = 60 + i / 2;
    buffer[i] = strip.Color(r, g, b);
    strip.setPixelColor(i, buffer[i]);
  }
  strip.show();
  delay(300);

  // ===== движущиеся огоньки =====
  const int pointsCount = 12;
  float positions[pointsCount];
  float speeds[pointsCount];
  float phases[pointsCount];
  uint32_t colors[pointsCount];

  for (int p = 0; p < pointsCount; p++) {
    positions[p] = random(NUM_LEDS);
    speeds[p] = random(2, 8) / 10.0;
    phases[p] = random(1000) / 1000.0 * TWO_PI;
    colors[p] = strip.Color(random(40, 80), random(40, 100), random(120, 200));
  }

  for (int f = 0; f < frames; f++) {

    // ===== фоновые волны =====
    float waveShift = sin(f * 0.03) * 25;
    for (int i = 0; i < NUM_LEDS; i++) {
      uint8_t r = ((buffer[i] >> 16) & 0xFF) * 0.6 + sin((i + waveShift) * 0.05) * 15;
      uint8_t g = ((buffer[i] >> 8) & 0xFF) * 0.6 + sin((i + waveShift) * 0.04) * 20;
      uint8_t b = (buffer[i] & 0xFF) * 0.6 + sin((i + waveShift) * 0.03) * 25;
      buffer[i] = strip.Color(r, g, b);
    }

    // ===== огоньки =====
    for (int p = 0; p < pointsCount; p++) {
      positions[p] += speeds[p];
      if (positions[p] >= NUM_LEDS) positions[p] = 0;
      int pos = (int)positions[p];

      float pulse = (sin(f * 0.3 + phases[p]) + 1.0) / 2.0;
      uint8_t r = ((colors[p] >> 16) & 0xFF) * (0.4 + 0.6 * pulse);
      uint8_t g = ((colors[p] >> 8) & 0xFF) * (0.4 + 0.6 * pulse);
      uint8_t b = (colors[p] & 0xFF) * (0.4 + 0.6 * pulse);

      buffer[pos] = strip.Color(r, g, b);

      // мягкий след
      if (pos > 1) {
        uint32_t prev = buffer[pos - 1];
        buffer[pos - 1] = strip.Color(
          ((prev >> 16) & 0xFF) / 2 + r / 2,
          ((prev >> 8) & 0xFF) / 2 + g / 2,
          (prev & 0xFF) / 2 + b / 2
        );
      }
      if (pos < NUM_LEDS - 2) {
        uint32_t next = buffer[pos + 1];
        buffer[pos + 1] = strip.Color(
          ((next >> 16) & 0xFF) / 2 + r / 2,
          ((next >> 8) & 0xFF) / 2 + g / 2,
          (next & 0xFF) / 2 + b / 2
        );
      }
    }

    // ===== редкие вспышки =====
    if (random(100) < 7) {
      int spark = random(NUM_LEDS);
      uint32_t sparkColor = strip.Color(random(50, 90), random(50, 100), random(150, 255));
      buffer[spark] = sparkColor;
      if (spark > 0) buffer[spark - 1] = sparkColor;
      if (spark < NUM_LEDS - 1) buffer[spark + 1] = sparkColor;
    }

    // ===== отрисовка =====
    for (int i = 0; i < NUM_LEDS; i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000 / fps);
  }

  // ===== финальное «дыхание» =====
  for (int t = 0; t < 120; t++) {
    float fadePulse = (sin(t * 0.1) + 1.0) / 2.0;
    for (int i = 0; i < NUM_LEDS; i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, (int)(((c >> 16) & 0xFF) * (1.0 - t / 120.0) * fadePulse));
      uint8_t g = max(0, (int)(((c >> 8) & 0xFF) * (1.0 - t / 120.0) * fadePulse));
      uint8_t b = max(0, (int)((c & 0xFF) * (1.0 - t / 120.0) * fadePulse));
      buffer[i] = strip.Color(r, g, b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(20);
  }

  clearStrip();
}

void effectHellAndHeaven() {
  Serial.println("effectHellAndHeaven");

  const int duration = 20000; // 20 секунд
  const int fps = 30;
  const int frames = duration / (1000 / fps);

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = 0;

  int left = 0;
  int right = NUM_LEDS - 1;

  for(int f=0; f<frames; f++) {
    // затухание предыдущих цветов
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, ((c>>16)&0xFF) - 5);
      uint8_t g = max(0, ((c>>8)&0xFF) - 3);
      uint8_t b = max(0, (c&0xFF) - 5);
      buffer[i] = strip.Color(r,g,b);
    }

    // горячий «ад» слева
    uint32_t hellColor = strip.Color(random(180,255), random(0,80), 0); 
    buffer[left] = hellColor;

    // холодный «рай» справа
    uint32_t heavenColor = strip.Color(0, random(80,180), random(180,255));
    buffer[right] = heavenColor;

    // небольшие случайные вспышки
    if(random(100) < 5) {
      int spark = random(NUM_LEDS);
      buffer[spark] = strip.Color(random(100,255), random(50,200), random(50,255));
    }

    // отрисовка
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);

    // движение огоньков к центру
    left++; if(left >= NUM_LEDS/2) left = 0;
    right--; if(right < NUM_LEDS/2) right = NUM_LEDS-1;
  }

  // финальное затухание
  for(int t=0; t<60; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, ((c>>16)&0xFF)-4);
      uint8_t g = max(0, ((c>>8)&0xFF)-4);
      uint8_t b = max(0, (c&0xFF)-4);
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(40);
  }

  clearStrip();
}
void effectEnergySurge() {
  Serial.println("effectEnergySurge");

  uint32_t buffer[NUM_LEDS]; // текущие цвета ленты
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = 0;

  const int duration = 20000; // 20 секунд
  const int fps = 40;
  const int frames = duration / (1000 / fps);

  const int numSparks = 5;           // количество бегущих огоньков
  float positions[numSparks];
  float speeds[numSparks];
  uint32_t colors[numSparks];

  // ===== инициализация огоньков =====
  for(int i=0;i<numSparks;i++) {
    positions[i] = random(NUM_LEDS);
    speeds[i] = random(2,8)/10.0;    // разная скорость
    colors[i] = strip.Color(random(50,150), random(50,150), random(50,150));
  }

  for(int f=0; f<frames; f++) {

    // затухание всей ленты
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = ((c>>16)&0xFF) * 0.85;
      uint8_t g = ((c>>8)&0xFF) * 0.85;
      uint8_t b = (c&0xFF) * 0.85;
      buffer[i] = strip.Color(r,g,b);
    }

    // движение огоньков
    for(int s=0;s<numSparks;s++) {
      positions[s] += speeds[s];
      if(positions[s] >= NUM_LEDS) positions[s] -= NUM_LEDS;

      int pos = (int)positions[s];

      // суммируем цвета с текущим буфером
      uint32_t prev = buffer[pos];
      uint8_t r = min(255, ((prev>>16)&0xFF) + ((colors[s]>>16)&0xFF));
      uint8_t g = min(255, ((prev>>8)&0xFF) + ((colors[s]>>8)&0xFF));
      uint8_t b = min(255, (prev&0xFF) + (colors[s]&0xFF));
      buffer[pos] = strip.Color(r,g,b);

      // мягкий след огонька
      if(pos>0) {
        prev = buffer[pos-1];
        r = min(255, ((prev>>16)&0xFF) + ((colors[s]>>16)&0xFF)/2);
        g = min(255, ((prev>>8)&0xFF) + ((colors[s]>>8)&0xFF)/2);
        b = min(255, (prev&0xFF) + (colors[s]&0xFF)/2);
        buffer[pos-1] = strip.Color(r,g,b);
      }
      if(pos<NUM_LEDS-1) {
        prev = buffer[pos+1];
        r = min(255, ((prev>>16)&0xFF) + ((colors[s]>>16)&0xFF)/2);
        g = min(255, ((prev>>8)&0xFF) + ((colors[s]>>8)&0xFF)/2);
        b = min(255, (prev&0xFF) + (colors[s]&0xFF)/2);
        buffer[pos+1] = strip.Color(r,g,b);
      }
    }

    // случайные «всплески энергии»
    if(random(100) < 5) {
      int spark = random(NUM_LEDS);
      buffer[spark] = strip.Color(random(100,255), random(50,200), random(50,255));
    }

    // отрисовка
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  // финальное накопление и затухание
  for(int t=0; t<60; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, ((c>>16)&0xFF)-4);
      uint8_t g = max(0, ((c>>8)&0xFF)-4);
      uint8_t b = max(0, (c&0xFF)-4);
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(40);
  }

  clearStrip();
}
void effectEnergySurgeDual() {
  Serial.println("effectEnergySurgeDual");

  uint32_t buffer[NUM_LEDS]; // текущие цвета ленты
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = 0;

  const int duration = 20000; // 20 секунд
  const int fps = 40;
  const int frames = duration / (1000 / fps);

  const int numSparks = 4; // по 2 огонька в каждую сторону
  float positions[numSparks];
  float speeds[numSparks];
  uint32_t colors[numSparks];

  // ===== инициализация огоньков =====
  for(int i=0;i<numSparks;i++) {
    positions[i] = random(NUM_LEDS);
    speeds[i] = random(2,6)/10.0; // скорость
    if(i<2) colors[i] = strip.Color(255,50,50);   // красный бегущий вправо
    else colors[i] = strip.Color(50,50,255);      // синий бегущий влево
    if(i>=2) speeds[i] = -speeds[i];             // направление влево
  }

  for(int f=0; f<frames; f++) {

    // затухание всей ленты
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = ((c>>16)&0xFF) * 0.85;
      uint8_t g = ((c>>8)&0xFF) * 0.85;
      uint8_t b = (c&0xFF) * 0.85;
      buffer[i] = strip.Color(r,g,b);
    }

    // движение огоньков
    for(int s=0;s<numSparks;s++) {
      positions[s] += speeds[s];
      if(positions[s] >= NUM_LEDS) positions[s] -= NUM_LEDS;
      if(positions[s] < 0) positions[s] += NUM_LEDS;

      int pos = (int)positions[s];

      // суммируем цвета с текущим буфером
      uint32_t prev = buffer[pos];
      uint8_t r = min(255, ((prev>>16)&0xFF) + ((colors[s]>>16)&0xFF));
      uint8_t g = min(255, ((prev>>8)&0xFF) + ((colors[s]>>8)&0xFF));
      uint8_t b = min(255, (prev&0xFF) + (colors[s]&0xFF));
      buffer[pos] = strip.Color(r,g,b);

      // мягкий след огонька
      int left = (pos>0)?pos-1:NUM_LEDS-1;
      int right = (pos<NUM_LEDS-1)?pos+1:0;

      prev = buffer[left];
      r = min(255, ((prev>>16)&0xFF) + ((colors[s]>>16)&0xFF)/2);
      g = min(255, ((prev>>8)&0xFF) + ((colors[s]>>8)&0xFF)/2);
      b = min(255, (prev&0xFF) + (colors[s]&0xFF)/2);
      buffer[left] = strip.Color(r,g,b);

      prev = buffer[right];
      r = min(255, ((prev>>16)&0xFF) + ((colors[s]>>16)&0xFF)/2);
      g = min(255, ((prev>>8)&0xFF) + ((colors[s]>>8)&0xFF)/2);
      b = min(255, (prev&0xFF) + (colors[s]&0xFF)/2);
      buffer[right] = strip.Color(r,g,b);
    }

    // случайные всплески для динамики
    if(random(100) < 5) {
      int spark = random(NUM_LEDS);
      buffer[spark] = strip.Color(random(50,200), random(50,200), random(50,200));
    }

    // отрисовка
    for(int i=0;i<NUM_LEDS;i++) strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  // финальное накопление и затухание
  for(int t=0; t<60; t++) {
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = max(0, ((c>>16)&0xFF)-4);
      uint8_t g = max(0, ((c>>8)&0xFF)-4);
      uint8_t b = max(0, (c&0xFF)-4);
      buffer[i] = strip.Color(r,g,b);
      strip.setPixelColor(i, buffer[i]);
    }
    strip.show();
    delay(40);
  }

  clearStrip();
}
void effectEnergySurgeDualBrightReverse() {
  Serial.println("effectEnergySurgeDualBrightReverse");

  const int tailLength = 30;      // длина температурного следа
  const int duration = 20000;
  const int fps = 40;
  const int frames = duration / (1000 / fps);

  uint32_t buffer[NUM_LEDS];

  // нормальное состояние — белая лента
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = strip.Color(255,255,255);

  float position = 0;
  float speed = 0.6;

  for(int f=0; f<frames; f++) {

    // движение эффекта
    position += speed;
    if(position >= NUM_LEDS) position -= NUM_LEDS;
    int head = (int)position;

    // медленное возвращение к белому
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c>>16)&0xFF;
      uint8_t g = (c>>8)&0xFF;
      uint8_t b = c&0xFF;

      r = min(255, r + 2);
      g = min(255, g + 2);
      b = min(255, b + 2);

      buffer[i] = strip.Color(r,g,b);
    }

    // температурный спектр — теперь первый пик точно синий
    for(int t=0; t<tailLength; t++) {

      int idx = head - t;
      if(idx < 0) idx += NUM_LEDS;

      float k = (float)t / (tailLength-1); // диапазон 0..1

      uint8_t r,g,b;

      if(k < 0.15) {
        // ярко-синий (начало хвоста)
        r = 0;
        g = 0;
        b = 255;
      }
      else if(k < 0.3) {
        // голубой
        r = 0;
        g = 120;
        b = 255;
      }
      else if(k < 0.45) {
        // почти белый
        r = 200;
        g = 200;
        b = 255;
      }
      else if(k < 0.6) {
        // желтый
        r = 255;
        g = 220;
        b = 0;
      }
      else if(k < 0.8) {
        // оранжевый
        r = 255;
        g = 120;
        b = 0;
      }
      else {
        // красный (конец хвоста)
        r = 255;
        g = 0;
        b = 0;
      }

      buffer[idx] = strip.Color(r,g,b);
    }

    for(int i=0;i<NUM_LEDS;i++)
      strip.setPixelColor(i, buffer[i]);

    strip.show();
    delay(1000/fps);
  }

  clearStrip();
}

void effectCrazyRunner() {
  Serial.println("effectCrazyRunner");

  const int fps = 100;         // высокая скорость для одного бегущего светодиода
  const int duration = 20000;  // 20 секунд
  const int frames = duration / (1000 / fps);

  float pos = 0;               // позиция бегущего огонька
  float speed = 1.0;           // базовая скорость
  float acceleration = 0.05;   // небольшая переменная скорость
  int direction = 1;           // направление движения

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = strip.Color(0,0,0);

  for(int f=0; f<frames; f++) {
    // Случайное ускорение/замедление
    speed += ((float)random(-5,6)/100.0);
    if(speed < 0.2) speed = 0.2;
    if(speed > 3.0) speed = 3.0;

    pos += speed * direction;

    if(pos >= NUM_LEDS) { pos = NUM_LEDS-1; direction=-1; }
    if(pos < 0) { pos = 0; direction=1; }

    // Размытый след (как структура)
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c>>16)&0xFF;
      uint8_t g = (c>>8)&0xFF;
      uint8_t b = c&0xFF;

      // слегка тускнеем каждый кадр
      r = (r>5) ? r-5 : 0;
      g = (g>5) ? g-5 : 0;
      b = (b>5) ? b-5 : 0;

      buffer[i] = strip.Color(r,g,b);
    }

    // основной бегущий пик
    int p = (int)pos;
    uint8_t red = random(150,255);
    uint8_t green = random(0,50);
    uint8_t blue = random(150,255);

    buffer[p] = strip.Color(red,green,blue);

    // небольшие «всплески» по бокам для структуры
    if(p>0) buffer[p-1] = strip.Color(red/2,green/2,blue/2);
    if(p<NUM_LEDS-1) buffer[p+1] = strip.Color(red/2,green/2,blue/2);

    for(int i=0;i<NUM_LEDS;i++)
      strip.setPixelColor(i, buffer[i]);

    strip.show();
    delay(1000/fps);
  }

  clearStrip();
}

void effectCrazyRunnerV2() {
  Serial.println("effectCrazyRunnerV2");

  const int fps = 120;         // суперскорость
  const int duration = 20000;  // 20 секунд
  const int frames = duration / (1000 / fps);

  const int numRunners = 3;    // три бегущих огонька
  float positions[numRunners];
  float speeds[numRunners];
  int directions[numRunners];
  int baseColorIndex[numRunners];

  // Инициализация бегунов
  for(int i=0;i<numRunners;i++) {
    positions[i] = random(0, NUM_LEDS);
    speeds[i] = 0.5 + (float)random(50,150)/100.0; // 0.5 .. 2.0
    directions[i] = (random(0,2) == 0) ? 1 : -1;

    baseColorIndex[i] = random(0,7); // случайный индекс палитры
  }

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = strip.Color(0,0,0);

  for(int f=0; f<frames; f++) {
    // Тускнеем каждый кадр
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c>>16)&0xFF;
      uint8_t g = (c>>8)&0xFF;
      uint8_t b = c&0xFF;

      r = (r>2) ? r-2 : 0;
      g = (g>2) ? g-2 : 0;
      b = (b>2) ? b-2 : 0;

      buffer[i] = strip.Color(r,g,b);
    }

    for(int j=0;j<numRunners;j++) {
      // Обновление позиции
      positions[j] += speeds[j]*directions[j];
      if(positions[j] >= NUM_LEDS) { positions[j] = NUM_LEDS-1; directions[j] = -1; }
      if(positions[j] < 0) { positions[j] = 0; directions[j] = 1; }

      int p = (int)positions[j];

      // Берем базовый цвет из палитры
      uint32_t c = palette[baseColorIndex[j]];
      uint8_t r = (c>>16)&0xFF;
      uint8_t g = (c>>8)&0xFF;
      uint8_t b = c&0xFF;

      // Немного «разогреваем» цвет по времени для эффекта разгорания
      float t = (float)f/frames;
      r = min(255, r + t*50);
      g = min(255, g + t*50);
      b = min(255, b + t*50);

      // Основной пик
      buffer[p] = strip.Color(r,g,b);

      // Следы
      if(p>0) buffer[p-1] = strip.Color(r/2, g/2, b/2);
      if(p<NUM_LEDS-1) buffer[p+1] = strip.Color(r/2, g/2, b/2);
    }

    // Обновляем ленту
    for(int i=0;i<NUM_LEDS;i++)
      strip.setPixelColor(i, buffer[i]);
    strip.show();

    delay(1000/fps);
  }

  clearStrip();
}

void effectCrazyRunnerV4() {
  Serial.println("effectCrazyRunnerV4");

  const int fps = 120;
  const int duration = 20000;
  const int frames = duration / (1000 / fps);

  const int numRunners = 4; // больше бегунков
  float positions[numRunners];
  float speeds[numRunners];
  int directions[numRunners];
  int baseColorIndex[numRunners];
  float colorPhase[numRunners];

  // Инициализация
  for(int i=0;i<numRunners;i++) {
    positions[i] = random(0, NUM_LEDS);
    speeds[i] = 0.5 + (float)random(50,200)/100.0;
    directions[i] = (random(0,2)==0)?1:-1;
    baseColorIndex[i] = random(0,7);
    colorPhase[i] = random(0,1000)/1000.0*3.1415*2;
  }

  uint32_t buffer[NUM_LEDS];
  for(int i=0;i<NUM_LEDS;i++) buffer[i] = strip.Color(0,0,0);

  for(int f=0; f<frames; f++) {
    // Тускнеем каждый кадр
    for(int i=0;i<NUM_LEDS;i++) {
      uint32_t c = buffer[i];
      uint8_t r = (c>>16)&0xFF;
      uint8_t g = (c>>8)&0xFF;
      uint8_t b = c&0xFF;

      r = (r>3)?r-3:0;
      g = (g>3)?g-3:0;
      b = (b>3)?b-3:0;

      buffer[i] = strip.Color(r,g,b);
    }

    for(int j=0;j<numRunners;j++) {
      // Случайная динамика скорости
      speeds[j] += ((float)random(-10,11))/100.0;
      if(speeds[j]<0.3) speeds[j]=0.3;
      if(speeds[j]>3.0) speeds[j]=3.0;

      // Обновление позиции
      positions[j] += speeds[j]*directions[j];
      if(positions[j]>=NUM_LEDS) { positions[j]=NUM_LEDS-1; directions[j]=-1; }
      if(positions[j]<0) { positions[j]=0; directions[j]=1; }

      int p = (int)positions[j];

      uint32_t baseColor = palette[baseColorIndex[j]];
      uint8_t r = (baseColor>>16)&0xFF;
      uint8_t g = (baseColor>>8)&0xFF;
      uint8_t b = baseColor&0xFF;

      // Колебание яркости и хвост
      float brightness = 0.5 + 0.5*sin(colorPhase[j] + (float)f/frames*3.1415*4);
      r = min(255,(int)(r*brightness));
      g = min(255,(int)(g*brightness));
      b = min(255,(int)(b*brightness));

      // Основной пик
      buffer[p] = strip.Color(r,g,b);

      // Хвостовые пиксели
      for(int t=1;t<=4;t++) {
        int idx = p - t*directions[j];
        if(idx>=0 && idx<NUM_LEDS) {
          float tailBrightness = brightness * (1.0 - t*0.2);
          uint8_t tr = min(255,(int)(r*tailBrightness));
          uint8_t tg = min(255,(int)(g*tailBrightness));
          uint8_t tb = min(255,(int)(b*tailBrightness));

          // смешиваем с уже существующим цветом
          uint32_t existing = buffer[idx];
          tr = max(tr,(existing>>16)&0xFF);
          tg = max(tg,(existing>>8)&0xFF);
          tb = max(tb,existing&0xFF);

          buffer[idx] = strip.Color(tr,tg,tb);
        }
      }
    }

    // обновляем ленту
    for(int i=0;i<NUM_LEDS;i++)
      strip.setPixelColor(i, buffer[i]);
    strip.show();
    delay(1000/fps);
  }

  clearStrip();
}

void effectCrazyRunnerV3() {
  strip.begin();
  strip.show();
  static uint32_t baseColor = strip.Color(20, 20, 20); // базовый светящийся фон
  static uint32_t palette[7] = {
    strip.Color(255, 0, 0),
    strip.Color(255, 127, 0),
    strip.Color(255, 255, 0),
    strip.Color(0, 255, 0),
    strip.Color(0, 0, 255),
    strip.Color(75, 0, 130),
    strip.Color(148, 0, 211)
  };

  // Структура для взрывов
  struct Blast { int center, radius, maxRadius; uint32_t color; bool active; };
  static Blast blasts[5] = {};
  static bool initialized = false;

  if (!initialized) {
    for (int i = 0; i < 5; i++) blasts[i].active = false;
    initialized = true;
    randomSeed(analogRead(0));
  }

  // Плавное затухание к базовому цвету
  const float fadeStep = 0.05;
  for (int i = 0; i < NUM_LEDS; i++) {
    uint32_t c = strip.getPixelColor(i);
    uint8_t r = ((c >> 16) & 0xFF) + (((baseColor >> 16) & 0xFF) - ((c >> 16) & 0xFF)) * fadeStep;
    uint8_t g = ((c >> 8) & 0xFF) + (((baseColor >> 8) & 0xFF) - ((c >> 8) & 0xFF)) * fadeStep;
    uint8_t b = (c & 0xFF) + ((baseColor & 0xFF) - (c & 0xFF)) * fadeStep;
    strip.setPixelColor(i, strip.Color(r, g, b));
  }

  // Создаем новые взрывы случайно
  if (random(0, 100) < 10) { // 10% шанс за кадр
    for (int i = 0; i < 5; i++) {
      if (!blasts[i].active) {
        blasts[i].active = true;
        blasts[i].center = random(0, NUM_LEDS);
        blasts[i].radius = 0;
        blasts[i].maxRadius = random(10, 30);
        blasts[i].color = palette[random(0, 7)];
        break;
      }
    }
  }

  // Обрабатываем активные взрывы
  for (int i = 0; i < 5; i++) {
    if (blasts[i].active) {
      int c = blasts[i].center;
      int r = blasts[i].radius;
      for (int offset = -r; offset <= r; offset++) {
        int idx = c + offset;
        if (idx >= 0 && idx < NUM_LEDS) {
          float intensity = 1.0 - (abs(offset) / float(blasts[i].maxRadius));
          uint32_t col = blasts[i].color;
          uint8_t rr = ((col >> 16) & 0xFF) * intensity;
          uint8_t gg = ((col >> 8) & 0xFF) * intensity;
          uint8_t bb = (col & 0xFF) * intensity;
          strip.setPixelColor(idx, strip.Color(rr, gg, bb));
        }
      }
      blasts[i].radius++;
      if (blasts[i].radius > blasts[i].maxRadius) blasts[i].active = false;
    }
  }

  strip.show();
  delay(30);
}
void effectSnake1DInfinite() {
  strip.begin();
  strip.show();
  randomSeed(analogRead(0));

  const int maxSnakeLength = NUM_LEDS;
  int snake[maxSnakeLength];
  int snakeLength = 3;

  // стартовая позиция змейки
  int head = NUM_LEDS / 2;
  for (int i = 0; i < snakeLength; i++) {
    snake[i] = (head - i + NUM_LEDS) % NUM_LEDS; // цикличность
    strip.setPixelColor(snake[i], strip.Color(0, 255, 0));
  }
  strip.show();
  delay(60);

  while (snakeLength < NUM_LEDS) {
    // генерируем еду в свободной позиции
    int food;
    bool valid;
    do {
      food = random(0, NUM_LEDS);
      valid = true;
      for (int i = 0; i < snakeLength; i++) {
        if (snake[i] == food) valid = false;
      }
    } while (!valid);

    strip.setPixelColor(food, strip.Color(255, 0, 0));
    strip.show();
    delay(60);

    // двигаемся к еде, выбирая ближайший путь
    while (snake[0] != food) {
      // минимальный путь через цикличность
      int rightDist = (food - snake[0] + NUM_LEDS) % NUM_LEDS;
      int leftDist  = (snake[0] - food + NUM_LEDS) % NUM_LEDS;
      int dir = (rightDist <= leftDist) ? 1 : -1; // направление к ближайшей еде

      head = (snake[0] + dir + NUM_LEDS) % NUM_LEDS; // циклический переход

      // сдвигаем хвост
      for (int i = snakeLength - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
      }
      snake[0] = head;

      // обновляем ленту с учётом цикличности
      strip.clear();
      for (int i = 0; i < snakeLength; i++) {
        int pos = (snake[i] + NUM_LEDS) % NUM_LEDS; // всегда внутри 0..NUM_LEDS-1
        strip.setPixelColor(pos, strip.Color(0, 255, 0));
      }
      strip.setPixelColor(food, strip.Color(255, 0, 0));
      strip.show();
      delay(30);
    }

    // съели еду — увеличиваем длину на 1 пиксель
    snakeLength++;
  }

  // финальная белая лента
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(255, 255, 255));
  }
  strip.show();
}

void effectSnake1DInfiniteV2() {
  strip.begin();
  strip.show();
  randomSeed(analogRead(0));

  const int maxSnakeLength = NUM_LEDS;

  int snake1[maxSnakeLength], snake2[maxSnakeLength];
  int len1 = 3, len2 = 3;

  int head1 = NUM_LEDS / 4;
  int head2 = 3 * NUM_LEDS / 4;

  for (int i = 0; i < len1; i++) snake1[i] = (head1 - i + NUM_LEDS) % NUM_LEDS;
  for (int i = 0; i < len2; i++) snake2[i] = (head2 - i + NUM_LEDS) % NUM_LEDS;

  while (true) {
    int food1, food2;
    auto generateFood = [](int snake[], int len) {
      int f; bool valid;
      do {
        f = random(0, NUM_LEDS);
        valid = true;
        for (int i = 0; i < len; i++) if (snake[i] == f) valid = false;
      } while (!valid);
      return f;
    };

    food1 = generateFood(snake1, len1); // желтая еда для зеленой змейки
    food2 = generateFood(snake2, len2); // красная еда для синей змейки

    bool finished = false;

    while (!finished) {
      // --- Змейка 1 (зелёная) ---
      int rightDist1 = (food1 - snake1[0] + NUM_LEDS) % NUM_LEDS;
      int leftDist1  = (snake1[0] - food1 + NUM_LEDS) % NUM_LEDS;
      int dir1 = (rightDist1 <= leftDist1) ? 1 : -1;
      head1 = (snake1[0] + dir1 + NUM_LEDS) % NUM_LEDS;

      for (int i = len1 - 1; i > 0; i--) snake1[i] = snake1[i - 1];
      snake1[0] = head1;

      if (snake1[0] == food1) {
        len1++;
        if (len1 < NUM_LEDS) food1 = generateFood(snake1, len1);
      }

      // --- Змейка 2 (синяя) ---
      int rightDist2 = (food2 - snake2[0] + NUM_LEDS) % NUM_LEDS;
      int leftDist2  = (snake2[0] - food2 + NUM_LEDS) % NUM_LEDS;
      int dir2 = (rightDist2 <= leftDist2) ? 1 : -1;
      head2 = (snake2[0] + dir2 + NUM_LEDS) % NUM_LEDS;

      for (int i = len2 - 1; i > 0; i--) snake2[i] = snake2[i - 1];
      snake2[0] = head2;

      if (snake2[0] == food2) {
        len2++;
        if (len2 < NUM_LEDS) food2 = generateFood(snake2, len2);
      }

      // --- Обновляем ленту с ярким головой и тусклым хвостом, смешивая цвета ---
      uint8_t r[NUM_LEDS] = {0};
      uint8_t g[NUM_LEDS] = {0};
      uint8_t b[NUM_LEDS] = {0};

      for (int i = 0; i < len1; i++) {
        int brightness = 10 + 245 * pow((float)(len1 - i) / len1, 4);
        g[snake1[i]] = min(255, g[snake1[i]] + brightness);
      }

      for (int i = 0; i < len2; i++) {
        int brightness = 10 + 245 * pow((float)(len2 - i) / len2, 4);
        b[snake2[i]] = min(255, b[snake2[i]] + brightness);
      }

      for (int i = 0; i < NUM_LEDS; i++) {
        strip.setPixelColor(i, strip.Color(r[i], g[i], b[i]));
      }

      // Цвет еды
      strip.setPixelColor(food1, strip.Color(255, 0, 50)); // желтая еда для зелёной змейки
      strip.setPixelColor(food2, strip.Color(255, 0, 0));   // красная еда для синей змейки
      strip.show();
      delay(40);

      if (len1 >= NUM_LEDS || len2 >= NUM_LEDS) finished = true;
    }

    // --- Финал ---
    bool snake1Win = (len1 >= len2);
    int winner = snake1Win ? 1 : 2;
    int loser  = snake1Win ? 2 : 1;

    // Победитель мигает
    for (int k = 0; k < 5; k++) {
      strip.clear();
      if (winner == 1) {
        for (int i = 0; i < len1; i++) {
          int brightness = 10 + (245 * (len1 - i)) / len1;
          strip.setPixelColor(snake1[i], strip.Color(0, brightness, 0));
        }
      } else {
        for (int i = 0; i < len2; i++) {
          int brightness = 10 + (245 * (len2 - i)) / len2;
          strip.setPixelColor(snake2[i], strip.Color(0, 0, brightness));
        }
      }
      strip.show();
      delay(150);
      strip.clear();
      strip.show();
      delay(150);
    }

    // Проигравший — взрыв
    int *loserSnake = (loser == 1) ? snake1 : snake2;
    int loserLen = (loser == 1) ? len1 : len2;
    for (int radius = 0; radius < loserLen; radius++) {
      for (int i = 0; i < loserLen; i++) {
        int dist = abs(i - radius);
        int brightness = max(0, 255 - dist * 25);
        strip.setPixelColor(loserSnake[i], strip.Color(brightness, brightness, brightness));
      }
      strip.show();
      delay(50);
    }

    // Сброс
    len1 = len2 = 3;
    head1 = NUM_LEDS / 4;
    head2 = 3 * NUM_LEDS / 4;
    for (int i = 0; i < len1; i++) snake1[i] = (head1 - i + NUM_LEDS) % NUM_LEDS;
    for (int i = 0; i < len2; i++) snake2[i] = (head2 - i + NUM_LEDS) % NUM_LEDS;
    delay(300);
  }
}
void effectFirestormPulse() {
    strip.begin();
    strip.show();
    randomSeed(analogRead(0));

    const int numPulses = 5;      // максимум одновременно вспышек
    const int pulseMaxRadius = 15; // насколько далеко распространяется огонь
    const int delayMs = 50;

    struct Pulse {
        int center;
        int radius;
        bool active;
    };

    Pulse pulses[numPulses];

    for (int i = 0; i < numPulses; i++) {
        pulses[i].active = false;
    }

    while (true) {
        strip.clear();

        // создаем новую вспышку случайно
        if (random(0, 10) < 3) { // ~30% шанс за шаг
            for (int i = 0; i < numPulses; i++) {
                if (!pulses[i].active) {
                    pulses[i].center = random(0, NUM_LEDS);
                    pulses[i].radius = 0;
                    pulses[i].active = true;
                    break;
                }
            }
        }

        // обновляем существующие вспышки
        for (int i = 0; i < numPulses; i++) {
            if (pulses[i].active) {
                for (int r = 0; r <= pulses[i].radius; r++) {
                    int idx1 = (pulses[i].center + r) % NUM_LEDS;
                    int idx2 = (pulses[i].center - r + NUM_LEDS) % NUM_LEDS;

                    // цвет от центра к краям (синий -> фиолетовый -> красный)
                    float t = float(r) / pulseMaxRadius;
                    uint8_t rVal = uint8_t(255 * t);
                    uint8_t gVal = uint8_t(50 * (1 - t));
                    uint8_t bVal = uint8_t(255 * (1 - t));

                    // если на этом пикселе уже есть более яркий цвет, не затемняем
                    uint32_t oldColor1 = strip.getPixelColor(idx1);
                    uint8_t oldR1 = (oldColor1 >> 16) & 0xFF;
                    uint8_t oldG1 = (oldColor1 >> 8) & 0xFF;
                    uint8_t oldB1 = oldColor1 & 0xFF;
                    if (rVal > oldR1 || gVal > oldG1 || bVal > oldB1)
                        strip.setPixelColor(idx1, strip.Color(rVal, gVal, bVal));

                    uint32_t oldColor2 = strip.getPixelColor(idx2);
                    uint8_t oldR2 = (oldColor2 >> 16) & 0xFF;
                    uint8_t oldG2 = (oldColor2 >> 8) & 0xFF;
                    uint8_t oldB2 = oldColor2 & 0xFF;
                    if (rVal > oldR2 || gVal > oldG2 || bVal > oldB2)
                        strip.setPixelColor(idx2, strip.Color(rVal, gVal, bVal));
                }

                pulses[i].radius++;
                if (pulses[i].radius > pulseMaxRadius) {
                    pulses[i].active = false; // заканчиваем вспышку
                }
            }
        }

        strip.show();
        delay(delayMs);
    }
}
// ===== массив эффектов =====
typedef void (*EffectFunc)();

EffectFunc effects[] = {

  //effectStartToEnd,
  //effectEndToStart,
  //effectMeetInCenter,
  //effectCenterToEdges,
  // effectCenterAccumulation,
  // effectMosaicWave,
  // effectCenterExplosion,
  // effectColorCrossing,
  // effectColorWave,
  // effectRainbowFlow,
  // effectBreathingDots,
  // effectMeteorShower,
  // effectDiscoExplosion,
  // effectFlowVector,
  // effectLayeredRun,
  // effectEpicDisco,
  // effectMelancholy,
  // effectMelancholy_v2,
  // effectMelancholy_v3,
  // effectMelancholy_v4,
  // effectMelancholy_v5,
  // effectHellAndHeaven,
  // effectEnergySurge,
  // effectEnergySurgeDual,
  // effectEnergySurgeDualBrightReverse,
  // effectCrazyRunner,
  // effectCrazyRunnerV2,
  // effectCrazyRunnerV3,
  // effectCrazyRunnerV4,
  // effectSnake1DInfinite,
  // effectSnake1DInfiniteV2,
  effectSnake1DInfiniteV2,
  // effectFirestormPulse
  
  

};


const int effectsCount = sizeof(effects) / sizeof(effects[0]);


// ===== запуск случайного эффекта =====
void callRandomEffect() {

  int index = random(effectsCount);

  effects[index]();
}

#endif
