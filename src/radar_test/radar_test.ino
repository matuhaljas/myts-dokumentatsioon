/*
  Projekt Müts – prototüübi test.
  Servo pühib 0°–165° sammuga 2°, igas asendis mõõdetakse HC-SR04-ga kaugust
  5 korda ning jadaporti saadetakse rida "nurk,kaugus_cm", kus kaugus on
  keskmiste kolme näidu keskmine (0 = kaja ei tulnud).
*/
#include <Servo.h>

// === PINID (sensorkilbi mustad läbivad pesad, mitte TinkerKiti pesad) ===
const int SERVO_PIN = 6;
const int TRIG_PIN  = 9;
const int ECHO_PIN  = 10;

// === KALIBREERIMINE – muuda testimise käigus ===
const int  NURK_MIN   = 0;      // pühkimise algus (kraadi)
const int  NURK_MAX   = 165;    // pühkimise lõpp (kraadi)
const int  SAMM       = 2;      // nurga samm (kraadi)
const int  OOTUS_MS   = 10;     // servo liikumise ja kaja sumbumise aeg
const long TIMEOUT_US = 25000;  // kaja ootamise piir (~4 m)
const int  JAGAJA     = 58;     // µs ühe cm kohta edasi-tagasi (temperatuuriga muutub veidi)
const int  NAITE_ARV  = 5;      // mõõtmisi ühe nurga kohta
const int  NAITE_VAHE_MS = 10;  // paus mõõtmiste vahel

Servo servo;
int nurk = NURK_MIN;
int suund = SAMM;

// mõõdab kauguse sentimeetrites, 0 kui kaja ei tulnud
int moodaKaugus() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);   // 10 µs impulss käivitab mõõtmise
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long kestus = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);  // 0 kui aeg sai otsa
  return kestus / JAGAJA;
}

// mõõdab NAITE_ARV korda, jätab välja kajata näidud (0), sorteerib ülejäänud
// ja võtab keskmise kolme keskmise (5 näidu korral jäävad välja väikseim ja suurim).
// Kui kehtivaid näite on alla kolme, tagastab 0.
int moodaKeskmine() {
  int naidud[NAITE_ARV];
  int n = 0;
  for (int i = 0; i < NAITE_ARV; i++) {
    int k = moodaKaugus();
    if (k > 0) naidud[n++] = k;   // jätame alles ainult kehtivad näidud
    delay(NAITE_VAHE_MS);         // eelmise piiksu kaja peab sumbuma
  }
  if (n < 3) return 0;

  // sorteerime kasvavalt (pistemeetod, 5 elemendi jaoks piisav)
  for (int i = 1; i < n; i++) {
    int v = naidud[i];
    int j = i - 1;
    while (j >= 0 && naidud[j] > v) { naidud[j + 1] = naidud[j]; j--; }
    naidud[j + 1] = v;
  }

  int algus = (n - 3) / 2;  // 5 näitu -> 1, 3 või 4 näitu -> 0
  return (naidud[algus] + naidud[algus + 1] + naidud[algus + 2] + 1) / 3;  // +1 ümardab
}

void setup() {
  Serial.begin(115200);           // jadaport arvutiga
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  servo.attach(SERVO_PIN);        // servo signaal viigul D6
  servo.write(nurk);
  delay(500);                     // servo jõuab algasendisse
}

void loop() {
  servo.write(nurk);              // keera andur uude asendisse
  delay(OOTUS_MS);                // oota, kuni servo on kohal

  Serial.print(nurk);             // saada "nurk,kaugus_cm"
  Serial.print(',');
  Serial.println(moodaKeskmine());

  // piiril pööra suund ümber
  if (nurk + suund > NURK_MAX || nurk + suund < NURK_MIN) suund = -suund;
  nurk += suund;
}
