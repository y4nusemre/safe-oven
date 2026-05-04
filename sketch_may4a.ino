#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// --- PİN TANIMLAMALARI (Fritzing Şemana Göre) ---
#define DHTPIN 26       // DHT22 Data Pini
#define DHTTYPE DHT22   // Sensör Tipi
#define LED_PIN 27      // Uyarı LED'i
#define BUZZER_PIN 25   // Aktif Buzzer (ESP32'de uygun bir dijital pin)
#define MQ5_PIN 34      // MQ-5 LPG Analog Okuma
#define MQ7_PIN 35      // MQ-7 CO Analog Okuma
#define FLAME_PIN 32    // Alev Sensörü Dijital Okuma

// --- EŞİK DEĞERLERİ (TÜBİTAK Raporundan) ---
const int LPG_CRITICAL = 300; // 300 ppm ve üzeri kritik
const int CO_CRITICAL = 100;  // 100 ppm ve üzeri kritik
const int TEMP_CRITICAL = 60; // 60 derece anormal ısınma

// --- TWILIO SMS BİLGİLERİ ---
const char* ssid = "WIFI_ADIN";
const char* password = "WIFI_SIFREN";
String twilio_account_sid = "TWILIO_SID_BURAYA";
String twilio_auth_token = "TWILIO_TOKEN_BURAYA";
String twilio_phone_number = "+1234567890"; // Twilio numaran
String my_phone_number = "+905550000000";   // Senin numaran

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  
  // Pin Modları
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(FLAME_PIN, INPUT);
  
  // Başlangıç Durumu (Sustur)
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();
  
  // Wi-Fi Bağlantısı
  Serial.print("WiFi'a baglaniliyor...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Baglandi!");
}

void loop() {
  // 1. SENSÖRLERİ OKU
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int lpg_value = analogRead(MQ5_PIN); // MQ-5 verisi
  int co_value = analogRead(MQ7_PIN);  // MQ-7 verisi
  int flame_detected = digitalRead(FLAME_PIN); // 1 (Güvenli) veya 0 (Alev var)

  // Basit bir ppm simülasyonu (Gerçek kalibrasyon katsayıları projeye eklenecektir)
  int lpg_ppm = map(lpg_value, 0, 4095, 0, 1000); 
  int co_ppm = map(co_value, 0, 4095, 0, 500);

  Serial.println("--- SENSÖR VERİLERİ ---");
  Serial.print("LPG: "); Serial.print(lpg_ppm); Serial.println(" ppm");
  Serial.print("CO: "); Serial.print(co_ppm); Serial.println(" ppm");
  Serial.print("Sicaklik: "); Serial.print(temp); Serial.println(" C");

  // 2. KARAR MEKANİZMASI (FSM)
  bool is_lpg_critical = (lpg_ppm >= LPG_CRITICAL);
  bool is_co_critical = (co_ppm >= CO_CRITICAL);
  bool is_fire = (flame_detected == 0) || (temp >= TEMP_CRITICAL);

  if (is_lpg_critical || is_co_critical || is_fire) {
    // TEHLİKE DURUMU
    triggerAlarm();
    
    // Sadece bir kere mesaj atması için basit kontrol mekanizması eklenebilir
    String alertMsg = "DIKKAT! TEHLIKE TESPIT EDILDI.\n";
    if (is_lpg_critical) alertMsg += "- LPG Kacagi! Gaz vanasini kapatin.\n";
    if (is_co_critical) alertMsg += "- Karbonmonoksit tespiti! Ortami havalandirin.\n";
    if (is_fire) alertMsg += "- YANGIN UYARISI!\n";
    
    sendSMS(alertMsg);
    delay(10000); // Sürekli SMS atmaması için bekleme
  } else {
    // GÜVENLİ DURUM
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(2000); // 2 saniyede bir okuma yap
}

// ALARM TETİKLEME FONKSİYONU
void triggerAlarm() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
}

// TWILIO SMS GÖNDERME FONKSİYONU
void sendSMS(String message) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "https://api.twilio.com/2010-04-01/Accounts/" + twilio_account_sid + "/Messages.json";
    
    http.begin(url);
    http.setAuthorization(twilio_account_sid.c_str(), twilio_auth_token.c_str());
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String postData = "To=" + my_phone_number + "&From=" + twilio_phone_number + "&Body=" + message;
    
    int httpResponseCode = http.POST(postData);
    if (httpResponseCode > 0) {
      Serial.println("SMS Gonderildi! Kod: " + String(httpResponseCode));
    } else {
      Serial.println("SMS Hatasi: " + http.errorToString(httpResponseCode));
    }
    http.end();
  } else {
    Serial.println("WiFi Baglantisi Yok, SMS Gonderilemedi!");
  }
}