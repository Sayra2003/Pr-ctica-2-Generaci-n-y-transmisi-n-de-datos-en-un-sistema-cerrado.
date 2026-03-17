//RECEPTOR ARDUINO AZUL

int leerPromedio() {

  long suma = 0;

  for(int i=0;i<10;i++){
    suma += analogRead(A0);
  }

  return suma/10;
}

void setup() {
  Serial.begin(115200);
}

void loop() {

  int valor = leerPromedio();

  valor = map(valor,0,1023,-100,120);

  Serial.println(valor);

  delay(20);
}