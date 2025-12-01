#include <Arduino.h>
#include <DHT.h>

// Định nghĩa chân GPIO4 cho chân data của DHT11
#define DHTPIN 4     // Chân GPIO4 trên ESP32
#define DHTTYPE DHT11   // Loại cảm biến DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);  // Khởi tạo Serial để in kết quả
  dht.begin();         // Khởi tạo DHT11
}

void loop() {
  delay(2000);  // Đọc dữ liệu mỗi 2 giây (DHT11 cần thời gian giữa các lần đọc)

  // Đọc độ ẩm
  float h = dht.readHumidity();
  // Đọc nhiệt độ (ở độ C)
  float t = dht.readTemperature();

  // Kiểm tra nếu đọc thất bại (NaN) - có thể do lỗi kết nối hoặc cảm biến
  if (isnan(h) || isnan(t)) {
    Serial.println("Lỗi: Không thể đọc từ cảm biến DHT11!");
    return;
  }

  // In kết quả ra Serial Monitor (cả nhiệt độ và độ ẩm)
  Serial.print("Độ ẩm: ");
  Serial.print(h);
  Serial.print(" %\t");
  Serial.print("Nhiệt độ: ");
  Serial.print(t);
  Serial.println(" °C");
}
