// Variables globales (à placer tout en haut de votre script)
#define LED_INTERNE PA5
const float SEUIL_CRITIQUE = 8.0;
int compteurAnomalies = 0;
float derniereTemp = 5.0; 
bool alerteActive = false;

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }
  pinMode(LED_INTERNE, OUTPUT);
  digitalWrite(LED_INTERNE, HIGH); // Éteinte par défaut (logique inversée)
}

void loop() {
  if (Serial.available() > 0) {
    float tempSimulee = Serial.parseFloat();
    
    // Ignore les entrées vides ou incorrectes
    if (tempSimulee == 0.0) return; 

    // Calcul de la variation (vitesse d'évolution)
    float deltaTemp = tempSimulee - derniereTemp;
    bool variationRapide = (abs(deltaTemp) > 2.0); // Variation de plus de 2°C d'un coup

    // 1. Test du seuil critique (Chaîne du froid)
    if (tempSimulee > SEUIL_CRITIQUE) {
      // Test si le produit est considéré comme défectueux (ex: si > 10°C)
      bool produitDefectueux = (tempSimulee > 10.0); 

      if (!alerteActive) {
        compteurAnomalies++;
        alerteActive = true;
      }
      digitalWrite(LED_INTERNE, LOW); // Allume la LED (Alerte !)

      Serial.println(">>> [ALERTE] RUPTURE DE LA CHAÎNE DU FROID ! <<<");
      if (produitDefectueux) {
        Serial.println(">>> [STATUT] Produit jugé DEFECTUEUX / A REJETER !");
      } else {
        Serial.println(">>> [STATUT] Seuil dépassé, surveillance renforcée.");
      }
    } 
    // 2. Température normale mais potentiellement instable
    else {
      alerteActive = false;
      digitalWrite(LED_INTERNE, HIGH); // Éteint la LED

      if (variationRapide) {
        Serial.println("[AVIS] Température normale mais VARIATION RAPIDE détectée ! À examiner.");
      } else {
        Serial.println("[STATUT] Température conforme et stable.");
      }
    }

    // Mémoriser la température pour le prochain calcul de variation
    derniereTemp = tempSimulee;

    // Envoi JSON IoT
    Serial.print("[DATA IoT] {\"temp\":"); Serial.print(tempSimulee);
    Serial.print(",\"variation_rapide\":"); Serial.print(variationRapide ? 1 : 0);
    Serial.print(",\"total_bugs\":"); Serial.print(compteurAnomalies);
    Serial.println("}");
    
    Serial.println("----------------------------------------");
  }
}