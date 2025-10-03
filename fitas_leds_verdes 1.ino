// Definições dos pinos
const int triggerPin = 9;
const int echoPin = 10;
const int relePin = 8;

bool releLigado = false; // Estado inicial do relé (desligado)

void setup() {
  pinMode(triggerPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relePin, OUTPUT);
  digitalWrite(relePin, LOW); // Relé desligado inicialmente
  Serial.begin(9600);
}

void loop() {
  // Se o relé já foi ligado, não precisa verificar mais
  if (releLigado) {
    return;
  }

  // Envia pulso de trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  // Lê tempo de retorno
  long duration = pulseIn(echoPin, HIGH);

  // Calcula distância em cm
  float distance = duration * 0.034 / 2;

  Serial.print("Distância: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Se detectar objeto a menos de 15 cm, liga o relé permanentemente
  if (distance < 15.0) {
    digitalWrite(relePin, HIGH); // Liga fita LED
    releLigado = true;           // Travamento: não desliga mais
    Serial.println("Objeto detectado! Relé ativado permanentemente.");
  }

  delay(200); // Pequeno intervalo para estabilidade
}
