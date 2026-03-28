const int pinPWM = 9;
const int pinPot = A0;

// Periodos de cada función
const int periodoLatidos = 35;
const int periodoMisil = 65;

int modo = 0;

void setup() {
  Serial.begin(9600);
  pinMode(pinPWM, OUTPUT);
}

void loop() {

  // Leer potenciometro
  int valorAnalogico = analogRead(pinPot);

  // Controlar velocidad de la señal con el pot
  int delayTiempo = map(valorAnalogico, 0, 1023, 10, 120);

  static int t = 0;
  float x, y = 0;

  if (modo == 0) {
    // -------- LATIDOS --------
    x = (float)t / 2.0;

    if (x >= -1 && x < 1) y = 0;
    else if (x >= 1 && x < 3) y = 1 - pow((x - 2), 2);
    else if (x >= 3 && x < 4) y = 0;
    else if (x >= 4 && x < 4.5) y = -2 * (x - 4);
    else if (x >= 4.5 && x <= 5) y = 20 * (x - 4.4) - 3;
    else if (x >= 5 && x <= 5.5) y = -24 * (x - 5) + 9;
    else if (x >= 5.5 && x <= 6.5) y = 3 * (x - 6.5);
    else if (x >= 6.5 && x <= 8.5) y = 0;
    else if (x >= 8.5 && x <= 11) y = -0.96 * pow(x - 9.75, 2) + 1.5;
    else if (x >= 11 && x <= 11.5) y = 0;
    else if (x >= 11.5 && x <= 12.5) y = 0.26 - pow(x - 12, 2);
    else if (x >= 12.5 && x <= 13.5) y = 0;

    float yEscalada = (y + 3.0) * 40.0;
    if (yEscalada < 0) yEscalada = 0;
    if (yEscalada > 255) yEscalada = 255;

    analogWrite(pinPWM, (int)yEscalada);

    Serial.println(yEscalada);

    t++;
    if (t > periodoLatidos) {
      t = 0;
      modo = 1;
    }

    delay(delayTiempo);
  }

  else if (modo == 1) {
    // -------- MISIL --------
    x = (float)t / 10.0;

    if (x >= 0 && x < 1) y = x;
    else if (x >= 1 && x < 2) y = 1;
    else if (x >= 2 && x < 3) y = x - 1;
    else if (x >= 3 && x < 4) y = -cos(PI * (x - 3.5)) + 2;
    else if (x >= 4 && x <= 6) y = -(x - 6);
    else y = 0;

    float yEscalada = (y + 3.0) * 40.0;
    if (yEscalada < 0) yEscalada = 0;
    if (yEscalada > 255) yEscalada = 255;

    analogWrite(pinPWM, (int)yEscalada);

    Serial.println(yEscalada);

    t++;
    if (t > periodoMisil) {
      t = 0;
      modo = 2;
    }

    delay(delayTiempo);
  }

  else {
    // -------- ORNITORRINCO --------
    x = (float)t / 10.0;

    if (x >= 0 && x < 1) y = 0;
    else if (x >= 1 && x < 2) y = -1;
    else if (x >= 2 && x < 3) y = sin(PI * x);
    else if (x >= 3 && x < 5) y = -sin(PI * x);
    else y = 0;

    float yEscalada = (y + 3.0) * 40.0;
    if (yEscalada < 0) yEscalada = 0;
    if (yEscalada > 255) yEscalada = 255;

    analogWrite(pinPWM, (int)yEscalada);

    Serial.println(yEscalada);

    t++;
    if (t > periodoMisil) {
      t = 0;
      modo = 0;
    }

    delay(delayTiempo);
  }
}
