#define sensor 3    // Receptor do laser
#define buzzer 5    // Buzzer

// LEDs
#define LED_VERMELHO 10  // LED vermelho
#define LED_VERDE 9     // LED verde

void setup() {
  pinMode(sensor, INPUT);  // Configura o sensor como entrada
  pinMode(LED_VERMELHO, OUTPUT);  // Configura o LED vermelho como saída
  pinMode(LED_VERDE, OUTPUT);     // Configura o LED verde como saída
  pinMode(buzzer, OUTPUT);        // Configura o buzzer como saída
}

void loop() {
  bool value = digitalRead(sensor);  // Lê o valor do sensor (1 = laser visível, 0 = laser interrompido)

  if (value == 0) {  // Laser interrompido (não detectado)
    digitalWrite(LED_VERMELHO, LOW);  // Acende o LED vermelho
    digitalWrite(LED_VERDE, HIGH);      // Apaga o LED verde
    digitalWrite(buzzer, HIGH);        // Ativa o buzzer
  } else {  // Laser visível (detectado)
    digitalWrite(LED_VERMELHO, HIGH);   // Apaga o LED vermelho
    digitalWrite(LED_VERDE, LOW);     // Acende o LED verde
    digitalWrite(buzzer, LOW);         // Desativa o buzzer
  }
}
