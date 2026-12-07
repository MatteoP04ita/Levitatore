#include "Adafruit_VL53L0X.h"

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// --- Pin ---
const int pwmPin = 3; // Pin PWM

// --- Parametri Fisici ---
const float H_tubo = 500.0 + 20.0;   // Altezza del tubo in mm (offset di 20 mm per centro pallina)
float setpoint = 300.0;       // Altezza desiderata pallina in mm (es. 30 cm)

// --- Parametri PID ---
float KP = 0.5;
float KI = 0.2;
float KD = 0.2;

// --- Variabili di Stato del PID ---
float pv_last = 0.0;
float ierr = 0.0;
float op0 = 0.0; // Bias base (se la ventola ha bisogno di un minimo per partire, es. 50)

// --- Variabili di Tempo ---
unsigned long lastTime = 0;
const unsigned long dt_ms = 50;  // Tempo di campionamento: 50 ms (20 Hz)
float dt = dt_ms / 1000.0;       // dt in secondi per la matematica PID

void setup() {
  Serial.begin(115200); // Velocità alta per non rallentare il loop
  pinMode(pwmPin, OUTPUT);

  // Inizializzazione sensore
  if (!lox.begin()) {
    Serial.println(F("Errore: Sensore VL53L0X non trovato."));
    while(1);
  }
  
  // Intestazione per l'importazione facile su MATLAB (CSV format)
  Serial.println(F("Time_s,Setpoint_mm,PV_Height_mm,PWM_out,P,I,D"));

  // Lettura a vuoto per inizializzare pv_last ed evitare picchi derivativi al via
  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);
  if (measure.RangeStatus != 4) {
    pv_last = H_tubo - measure.RangeMilliMeter;
  }
}

void loop() {
  unsigned long now = millis();

  // Esegue il codice solo ogni 50ms esatti
  if (now - lastTime >= dt_ms) {
    lastTime = now;

    // --- 1. Lettura Sensore ---
    VL53L0X_RangingMeasurementData_t measure;
    lox.rangingTest(&measure, false);

    float distance = 500.0; // Valore di sicurezza se non legge nulla
    if (measure.RangeStatus != 4) {  // 4 significa "Out of Range"
      distance = measure.RangeMilliMeter;
    }

    // --- 2. Calcolo Variabile di Processo (Altezza pallina) ---
    float pv = H_tubo - distance;
    if (pv < 0) pv = 0; // Sicurezza per evitare valori negativi
    if (pv > H_tubo) pv = H_tubo;

    // --- 3. Logica PID ---
    float error = setpoint - pv;

    // Calcolo errore integrale (Rettangoli)
    ierr = ierr + KI * error * dt;

    // Calcolo derivata della misura (PID_y) -> Evita il Derivative Kick
    float dpv = (pv - pv_last) / dt;

    // Contributi PID
    float P = KP * error;
    float I = ierr;
    float D = -KD * dpv; // segno meno per la derivata sulla misura

    // Output totale
    float op = op0 + P + I + D;

    // Limiti PWM (Saturazione)
    float ophi = 255.0;
    float oplo = 0.0;

    // Implementazione Anti-reset windup (Metodo Clamping)
    if (op < oplo || op > ophi) {
      ierr = ierr - KI * error * dt; // Annulla l'accumulo di questo ciclo se saturato
    }
    
    // Taglia l'output dentro i limiti
    if (op > ophi) op = ophi;
    if (op < oplo) op = oplo;

    // --- 4. Attuazione ---
    int pwm_out = (int)op;
    analogWrite(pwmPin, pwm_out);

    // Aggiornamento stato
    pv_last = pv;

    // --- 5. Stampa per MATLAB ---
    float time_s = now / 1000.0;
    Serial.print(time_s, 2); Serial.print(",");
    Serial.print(setpoint, 0); Serial.print(",");
    Serial.print(pv, 1); Serial.print(",");
    Serial.print(pwm_out); Serial.print(",");
    Serial.print(P, 2); Serial.print(",");
    Serial.print(I, 2); Serial.print(",");
    Serial.println(D, 2);

    // // --- 6. Cambio setpoint ---
    if (time_s > 50) setpoint = 200;
    else if (time_s > 40) setpoint = 400;
    else if (time_s > 30) setpoint = 100;
    else if (time_s > 20) setpoint = 400;
  }
}