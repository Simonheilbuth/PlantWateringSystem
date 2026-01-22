#include <Arduino.h>

// --- KONFIGURATION AF PORTE ---
const int sensorPin = 35;       // Fugtighedsmåler
const int relayPin = 4;         // Relæ (Pumpe)
const int floatSwitchPin = 32;  // Vandstand (Svømmer)

// Lamper
const int greenLedPin = 21;     // Alt OK (Grøn)
const int yellowLedPin = 22;    // Tank tom (Gul)
const int redLedPin = 19;       // Vander (Rød)

// --- INDSTILLINGER FOR VANDING (Justér her!) ---
const int dryThreshold = 3000;  // Hvornår er jorden tør?
const int pumpDuration = 500;  // Hvor længe pumpen suger (i millisekunder). 1000 = 1 sekund.
const int soakTime = 30000;     // Pause tid (i millisekunder). 30000 = 30 sekunder.

void setup() {
  Serial.begin(115200);
  
  // Konfigurer inputs
  pinMode(sensorPin, INPUT);
  pinMode(floatSwitchPin, INPUT_PULLUP);
  
  // Konfigurer relæ (Start slukket)
  pinMode(relayPin, INPUT);

  // Konfigurer lamper
  pinMode(greenLedPin, OUTPUT);
  pinMode(yellowLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  
  Serial.println("--- Karse-System Startet: Interval Vanding ---");
  delay(1000);
}

void loop() {
  // 1. TJEK VANDSTANDEN FØRST
  int waterLevel = digitalRead(floatSwitchPin);
  bool tankEmpty = (waterLevel == 0);

  if (tankEmpty) { 
    Serial.println("ALARM: Tanken er tom! -> GUL LAMPE");
    
    // Stop pumpen
    pinMode(relayPin, INPUT);
    
    // Lys: Gul ON, andre OFF
    digitalWrite(yellowLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);
    digitalWrite(redLedPin, LOW);
    
    delay(1000);
    return; // Start forfra
  }

  // 2. LÆS FUGTIGHEDEN
  int sensorValue = analogRead(sensorPin);
  bool moistureOk = (sensorValue <= dryThreshold);
  Serial.print("Vandstand OK. Fugtighed: ");
  Serial.print(sensorValue);

  if (!moistureOk) {
    // --- JORDEN ER TØR -> GIV ET LILLE SKUD VAND ---
    Serial.println(" -> TØRT! Giver et lille skud vand -> RØD LAMPE");
    
    // Tænd Rød lampe
    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);
    digitalWrite(yellowLedPin, LOW);

    // START PUMPEN (Kortvarigt)
    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, LOW);
    
    // Vent mens pumpen kører (f.eks. 1 sekund)
    delay(pumpDuration);

    // STOP PUMPEN
    pinMode(relayPin, INPUT);
    Serial.println(" -> PUMPE STOPPET. Venter på at vandet synker ned...");
    
    // VENT (Lad vandet sive ned i jorden, før vi måler igen)
    // Her "sover" systemet i 30 sekunder
    delay(soakTime);
    
  } else {
    // --- JORDEN ER FUGTIG OG TANKEN FYLDT -> ALT OK ---
    Serial.println(" ALT OK -> Grøn lampe");
    
    // Sørg for pumpe er slukket
    pinMode(relayPin, INPUT);
    
    // Tænd Grøn lampe
    digitalWrite(greenLedPin, HIGH);
    digitalWrite(redLedPin, LOW);
    digitalWrite(yellowLedPin, LOW);
    
    // Vent lidt inden næste måling
    delay(1000);
  }
}