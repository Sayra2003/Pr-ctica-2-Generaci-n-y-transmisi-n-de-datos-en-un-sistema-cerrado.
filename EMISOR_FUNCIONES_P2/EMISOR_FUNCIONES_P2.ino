//EMISOR ARDUINO NARANJA

#include <math.h>

// ================== SEÑAL 1 ==================
const int periodoCardiaca1 = 60;
int t1 = 0;

// ================== SEÑAL 2 ==================
float bpm = 75.0;
float periodoCardiaca2;
unsigned long tiempoInicioModo = 0;

// ================== SEÑAL 3 ==================
const int periodoMisil = 40;
const float amplitudMisil = 20;
int t3 = 0;

// ================== CONTROL GENERAL ==================
unsigned long tiempoCambio = 0;
int modo = 1;

// ------------------------------------------------------
float gauss(float x, float mu, float sigma, float A) {
  return A * exp(-((x - mu) * (x - mu)) / (2 * sigma * sigma));
}

// ------------------------------------------------------
// SEÑAL 1 - ECG discreta
float generarCardiacaDiscreta() {

  int fase = t1 % periodoCardiaca1;
  float valor = 0;

  if (fase == 5)  valor = 20;
  if (fase == 8)  valor = -15;
  if (fase == 12) valor = 18;
  if (fase == 25) valor = -40;
  if (fase == 26) valor = 120;
  if (fase == 27) valor = -60;
  if (fase == 35) valor = 25;
  if (fase == 40) valor = -20;
  if (fase == 45) valor = 15;

  t1++;
  return valor;
}

// ------------------------------------------------------
// SEÑAL 2 - ECG gaussiana
float generarCardiacaGaussiana() {

  float t = millis() - tiempoInicioModo;
  float fase = fmod(t, periodoCardiaca2) / periodoCardiaca2;

  float ecg = 0;

  ecg += gauss(fase, 0.20, 0.03, 0.3);
  ecg += gauss(fase, 0.45, 0.01, -0.6);
  ecg += gauss(fase, 0.48, 0.008, 3.5);
  ecg += gauss(fase, 0.52, 0.015, -1.2);
  ecg += gauss(fase, 0.75, 0.06, 0.6);

  return ecg * 40;   // amplificación
}

// ------------------------------------------------------
// SEÑAL 3 - misil
float generarMisil() {

  int tLocal = t3 % (periodoMisil + 1);
  float y = 0;

  float x = (6.0 * tLocal) / periodoMisil;

  if (x >= 0 && x <= 1)     y = x;
  else if (x > 1 && x <= 2) y = 1;
  else if (x > 2 && x <= 3) y = x - 1;
  else if (x > 3 && x <= 4) y = 4 * (x - 3.5) * (x - 3.5) + 1;
  else if (x > 4 && x <= 6) y = -x + 6;

  t3++;

  return y * amplitudMisil;
}

// ------------------------------------------------------

void resetearModo() {

  t1 = 0;
  t3 = 0;
  tiempoInicioModo = millis();
}

// ------------------------------------------------------

void setup() {

  Serial.begin(115200);

  pinMode(9, OUTPUT);

  periodoCardiaca2 = 60000.0 / bpm;

  tiempoCambio = millis();
  tiempoInicioModo = millis();
}

// ------------------------------------------------------

void loop() {

  if (millis() - tiempoCambio >= 8000) {

    modo++;

    if (modo > 3) modo = 1;

    tiempoCambio = millis();

    resetearModo();
  }

  float valorOriginal = 0;

  if      (modo == 1) valorOriginal = generarCardiacaDiscreta();
  else if (modo == 2) valorOriginal = generarCardiacaGaussiana();
  else if (modo == 3) valorOriginal = generarMisil();

  // Escalar para PWM
  int salidaPWM = map(valorOriginal, -60, 120, 0, 255);
  salidaPWM = constrain(salidaPWM,0,255);

  analogWrite(9, salidaPWM);

  Serial.println(valorOriginal);

  delay(20);
}