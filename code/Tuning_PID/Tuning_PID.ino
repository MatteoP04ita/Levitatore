#include "Adafruit_VL53L0X.h"

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// --- Pin ---
const int pwmPin = 3;

// --- Parametri Fisici ---
const float H_tubo = 520.0;
float setpoint = 300.0; 

// --- Variabili di Tuning ---
float KP = 0.5;     
float KI = 0.2;
float KD = 0.2;

// Variabile per ricordare quale parametro stiamo modificando (Default: Proporzionale)
char parametroAttivo = 'P'; 

// --- Variabili di Stato del PID ---
float pv_last = 0.0;
float ierr = 0.0;
float op0 = 0.0; 

// --- Variabili di Tempo ---
unsigned long lastTime = 0;
const unsigned long dt_ms = 50;  
float dt = dt_ms / 1000.0;       

void setup() {
  Serial.begin(115200); 
  pinMode(pwmPin, OUTPUT);

  if (!lox.begin()) {
    Serial.println(F("Errore: Sensore non trovato."));
    while(1);
  }
  
  // Stampa le istruzioni all'avvio
  Serial.println(F("======================================="));
  Serial.println(F("    MODALITA' TUNING EMPIRICO PID      "));
  Serial.println(F("======================================="));
  Serial.println(F("Comandi:"));
  Serial.println(F("- 'kp', 'ki', 'kd', 'sp': seleziona cosa tarare"));
  Serial.print(F("STATO -> KP: ")); Serial.print(KP, 3);
  Serial.print(F(" | KI: ")); Serial.print(KI, 3);
  Serial.print(F(" | KD: ")); Serial.print(KD, 3);
  Serial.print(F(" | SETPOINT: ")); Serial.println(setpoint, 1);
  Serial.println(F("======================================="));
  delay(3000); // Pausa per farti leggere le istruzioni

  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);
  if (measure.RangeStatus != 4) {
    pv_last = H_tubo - measure.RangeMilliMeter;
  }
}

void loop() {
  // --- GESTIONE CONSOLE SERIALE ---
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toLowerCase();

    // Selezione del parametro da modificare
    if (input == "kp" || input == "p") {
      parametroAttivo = 'P';
      Serial.println(F(">>> MODIFICA: KP <<<"));
    } 
    else if (input == "ki" || input == "i") {
      parametroAttivo = 'I';
      Serial.println(F(">>> MODIFICA: KI <<<"));
    } 
    else if (input == "kd" || input == "d") {
      parametroAttivo = 'D';
      Serial.println(F(">>> MODIFICA: KD <<<"));
    }
    else if (input == "setpoint" || input == "sp") {
      parametroAttivo = 'S';
      Serial.println(F(">>> MODIFICA: SETPOINT (mm) <<<"));
    }
    else {
      float variazione = input.toFloat();
      
      if (variazione != 0.0 || input == "0" || input == "0.0") {
        if (parametroAttivo == 'P') KP = variazione;
        else if (parametroAttivo == 'I') KI = variazione;
        else if (parametroAttivo == 'D') KD = variazione;
        else if (parametroAttivo == 'S') setpoint = variazione;

        // Limiti di sicurezza
        if (KP < 0) KP = 0; if (KI < 0) KI = 0; if (KD < 0) KD = 0;
        if (setpoint < 0) setpoint = 0;
        if (setpoint > H_tubo) setpoint = H_tubo - 100;

        // Reset integrale per evitare sbalzi
        //ierr = 0; 

        Serial.print(F("STATO -> KP: ")); Serial.print(KP, 3);
        Serial.print(F(" | KI: ")); Serial.print(KI, 3);
        Serial.print(F(" | KD: ")); Serial.print(KD, 3);
        Serial.print(F(" | SETPOINT: ")); Serial.println(setpoint, 1);
      }
    }
  }

  // --- 2. CICLO DI CONTROLLO FISICO ---
  unsigned long now = millis();

  if (now - lastTime >= dt_ms) {
    lastTime = now;

    // Lettura
    VL53L0X_RangingMeasurementData_t measure;
    lox.rangingTest(&measure, false);
    float distance = 500.0; 
    if (measure.RangeStatus != 4) distance = measure.RangeMilliMeter;

    float pv = H_tubo - distance;
    if (pv < 0) pv = 0; 
    if (pv > H_tubo) pv = H_tubo;

    // Matematica PID
    float error = setpoint - pv;
    ierr = ierr + KI * error * dt;
    float dpv = (pv - pv_last) / dt;

    float P = KP * error;
    float I = ierr;
    float D = -KD * dpv; 

    float op = op0 + P + I + D;
    float ophi = 255.0;
    float oplo = 0.0;

    // Anti-windup
    if (op < oplo || op > ophi) {
      ierr = ierr - KI * error * dt; 
    }
    
    if (op > ophi) op = ophi;
    if (op < oplo) op = oplo;

    // Attuazione
    analogWrite(pwmPin, (int)op);
    pv_last = pv;

  }
}