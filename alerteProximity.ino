// Code Arduino - Capteur de distance HC-SR04 avec LEDs
const int trigPin = 13;
const int echoPin = 12;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT); 
}

void loop() {
  // Effacer le signal Trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Envoyer une impulsion de 10 microsecondes sur la broche Trig
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Lire le temps de retour de l'onde sur la broche Echo
  long duree = pulseIn(echoPin, HIGH);

  // Calculer la distance en centimètres (vitesse du son = 0.034 cm/us, divisé par 2 pour l'aller-retour)
  float distance = duree * 0.034 / 2;

  // Envoyer la distance par le port série
  Serial.println(distance);

  delay(1000); // Petite pause d'une demi-seconde
}