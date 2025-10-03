// Pinos do sensor ultrassônico
const int trigPin = 3;
const int echoPin = 4;

// Pinos dos relés
const int releK1 = 5;
const int releK2 = 6;

// Distância limite
const int distanciaLimite = 30

// Estados de controle
;bool primeiraDeteccaoFeita = false;
;bool segundaDeteccaoFeita = false;

void setup() {
  // Estado inicial
  digitalWrite(releK1, HIGH); // K1 ligado
  digitalWrite(releK2, LOW);  // K2 desligado
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(releK1, OUTPUT);
  pinMode(releK2, OUTPUT);

  // Estado inicial
  digitalWrite(releK1, HIGH); // K1 ligado
  digitalWrite(releK2, LOW);  // K2 desligado

  Serial.begin(9600);
}

void loop() {
  const int numLeituras = 3;
  float leituras[numLeituras];
  bool leituraValida = true;

  // Realiza múltiplas leituras
  for (int i = 0; i < numLeituras; i++) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duracao = pulseIn(echoPin, HIGH, 30000); // timeout de 30ms
    float distancia = duracao * 0.034 / 2;

    if (duracao > 0) {
      leituras[i] = distancia;
      Serial.print("Leitura ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(distancia);
      Serial.println(" cm");
    } else {
      leituraValida = false;
      Serial.println("Leitura inválida.");
      break;
    }

    delay(100); // Intervalo entre leituras
  }

  // Verifica consistência das leituras
  if (leituraValida) {
    float tolerancia = 2.0;
    bool consistentes = true;

    for (int i = 1; i < numLeituras; i++) {
      if (abs(leituras[i] - leituras[0]) > tolerancia) {
        consistentes = false;
        break;
      }
    }

    // Se leituras forem consistentes e abaixo do limite
    if (consistentes && leituras[0] < distanciaLimite) {
      if (!primeiraDeteccaoFeita) {
        primeiraDeteccaoFeita = true;
        digitalWrite(releK2, HIGH);
        digitalWrite(releK1, HIGH);
        Serial.println("Primeira detecção: ambos relés desligados.");
        delay(15000);
      } else if (!segundaDeteccaoFeita) {
        segundaDeteccaoFeita = true;
        digitalWrite(releK1, LOW);
        digitalWrite(releK2, LOW);
        Serial.println("Segunda detecção: ambos relés ligados permanentemente.");
        delay(1000);
      }
    } else {
      Serial.println("Leituras não confiáveis ou fora do limite.");
    }
  }

  delay(500); // Pausa antes do próximo ciclo
}
