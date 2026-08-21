#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <MPU6050.h>

// ================= WIFI DETAILS =================
const char* ssid = "Mohan";
const char* password = "mohan123";

// Python ML server IP
const char* serverURL = "http://10.97.134.96:5000/predict";


// ================= FLEX SENSOR PINS =================
#define FLEX1 34
#define FLEX2 35
#define FLEX3 32
#define FLEX4 33

// ================= MPU6050 =================
MPU6050 mpu;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // Flex sensors
  pinMode(FLEX1, INPUT);
  pinMode(FLEX2, INPUT);
  pinMode(FLEX3, INPUT);
  pinMode(FLEX4, INPUT);

  // MPU6050
  Wire.begin(21, 22);
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("❌ MPU6050 Connection Failed!");
    while (1);
  }
  Serial.println("✅ MPU6050 Connected");

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi Connected");
  Serial.println(WiFi.localIP());
}

// ================= LOOP =================
void loop() {

  // -------- FLEX SENSOR READINGS --------
  float f1 = analogRead(FLEX1);
  float f2 = analogRead(FLEX2);
  float f3 = analogRead(FLEX3);
  float f4 = analogRead(FLEX4);

  // -------- MPU6050 READINGS --------
  int16_t ax_raw, ay_raw, az_raw;
  int16_t gx_raw, gy_raw, gz_raw;

  mpu.getMotion6(&ax_raw, &ay_raw, &az_raw,
                 &gx_raw, &gy_raw, &gz_raw);

  float ax = ax_raw / 16384.0;
  float ay = ay_raw / 16384.0;
  float az = az_raw / 16384.0;

  float gx = gx_raw / 131.0;
  float gy = gy_raw / 131.0;
  float gz = gz_raw / 131.0;

  // -------- PRINT SENSOR DATA --------
  Serial.println("----- SENSOR DATA -----");
  Serial.print("Flex: ");
  Serial.print(f1); Serial.print(", ");
  Serial.print(f2); Serial.print(", ");
  Serial.print(f3); Serial.print(", ");
  Serial.println(f4);

  Serial.print("Accel: ");
  Serial.print(ax); Serial.print(", ");
  Serial.print(ay); Serial.print(", ");
  Serial.println(az);

  Serial.print("Gyro: ");
  Serial.print(gx); Serial.print(", ");
  Serial.print(gy); Serial.print(", ");
  Serial.println(gz);

  // -------- SEND DATA TO PYTHON --------
  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{ \"data\": [" +
      String(f1) + "," +
      String(f2) + "," +
      String(f3) + "," +
      String(f4) + "," +
      String(ax) + "," +
      String(ay) + "," +
      String(az) + "," +
      String(gx) + "," +
      String(gy) + "," +
      String(gz) + "] }";

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("🧠 ML Prediction:");
      Serial.println(response);
    } else {
      Serial.print("❌ HTTP Error: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }

  delay(2000); // send every 2 seconds
}



this is my ardunio code for send the data to our model
