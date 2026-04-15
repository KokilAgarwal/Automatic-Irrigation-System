#define BLYNK_TEMPLATE_ID "TMPL3RYttCJeK"
#define BLYNK_TEMPLATE_NAME "Automatic Irrigation System"
#define BLYNK_AUTH_TOKEN "_TibbV7XbNdlLGmx04gkdy143X6zafCp"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Galaxy M35 5G 009D";
char pass[] = "chocolate17";

#define SOIL_SENSOR_PIN   34
#define RELAY_PIN         26

const int DRY_VALUE = 4095;
const int WET_VALUE = 2100;

const int THRESHOLD_LOW  = 40;
const int THRESHOLD_HIGH = 75;

const unsigned long READ_INTERVAL = 5000;

BlynkTimer timer;

bool pumpIsOn = false;
bool isAutoMode = true;
int rawValue = 0;
int moisturePct = 0;

// Pump control
void setPump(bool turnOn) {
  pumpIsOn = turnOn;
  digitalWrite(RELAY_PIN, turnOn ? LOW : HIGH);

  Serial.print("[PUMP] ");
  Serial.println(turnOn ? "ON" : "OFF");

  Blynk.virtualWrite(V2, turnOn ? 1 : 0);
}

// Read sensor
int readMoisture() {
  rawValue = analogRead(SOIL_SENSOR_PIN);
  int pct = map(rawValue, DRY_VALUE, WET_VALUE, 0, 100);
  pct = constrain(pct, 0, 100);
  return pct;
}

// Main loop
void irrigationLoop() {
  moisturePct = readMoisture();

  Blynk.virtualWrite(V0, moisturePct);
  Blynk.virtualWrite(V1, rawValue);

  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print(" | Moisture: ");
  Serial.print(moisturePct);
  Serial.println("%");

  if (isAutoMode) {
    if (moisturePct < THRESHOLD_LOW && !pumpIsOn) {
      setPump(true);
    } 
    else if (moisturePct > THRESHOLD_HIGH && pumpIsOn) {
      setPump(false);
    }
  }
}

// Blynk button
BLYNK_WRITE(V2) {
  int val = param.asInt();
  
  if (val == 1) {
    isAutoMode = false;
    setPump(true);
  } else {
    isAutoMode = true;
    setPump(false);
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("STARTING...");

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  analogReadResolution(12);

  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");

  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 20) {
    delay(500);
    Serial.print(".");
    timeout++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.println(WiFi.localIP());

    Blynk.config(BLYNK_AUTH_TOKEN);
    Blynk.connect();
  } else {
    Serial.println("\nWiFi FAILED");
  }

  timer.setInterval(READ_INTERVAL, irrigationLoop);
}

void loop() {
  Blynk.run();
  timer.run();
}