#define BLYNK_TEMPLATE_ID "TMPL6hF8nEFm7" //Kết nối ESP32 với Blynk Cloud
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "kyOo8itDymWdC0IIM9HFzxy8ao7QnNyM" //Nhận lệnh điều khiển & gửi dữ liệu cảm biến

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h> //Giao tiếp Blynk
#include <OneWire.h> //Giao tiếp DS18B20
#include <DallasTemperature.h> //Đọc nhiệt độ nước

#define BLYNK_PRINT Serial

char ssid[] = "My Phone"; // khai báo wifi để esp32 kết nối với internet, bắt buộc để để bộ dữ liệu
char pass[] = "88888888"; 

BlynkTimer timer; //tạo vòng lặp thời gian và hàm chạy theo thời gian

// --- Chân cắm mạch Nước ---
const int PH_WATER_PIN = 32;  // Cảm biến độ axit nối D32  
const int EC_WATER_PIN = 33;  // Cảm biến nồng độ dinh dưỡng nối D33
#define ONE_WIRE_BUS 4  // DS18B20 nối D4

OneWire oneWire(ONE_WIRE_BUS); // Khai báo giao tiếp OneWire
DallasTemperature sensors(&oneWire); 

const int WATER_FAN_PIN = 14;  // Relay 1: Quạt làm mát nước
const int WATER_PUMP_PIN = 27; // Relay 2: Bơm dinh dưỡng

// --- 6 LED trạng thái mạch Nước ---
const int LED_PH_R = 18; const int LED_PH_Y = 19; const int LED_PH_G = 21; 
const int LED_EC_R = 22; const int LED_EC_Y = 23; const int LED_EC_G = 25;

// --- Cấu hình chân ảo (Virtual Pins) ---
#define VPIN_WATER_TEMP V20  
#define VPIN_WATER_PH V21 
#define VPIN_WATER_EC V22
#define VPIN_WATER_FAN_STATUS V23
#define VPIN_WATER_PUMP_STATUS V24

// Chân ảo điều khiển thủ công
#define VPIN_CONTROL_FAN V25
#define VPIN_CONTROL_PUMP V26

// --- Biến và Ngưỡng ---
const float WATER_TEMP_HIGH = 28.0; 
const int PH_LOW_RED = 1000;
const int EC_LOW_RED = 1500;

bool isManualFan = false;  // Trạng thái điều khiển tay quạt
bool isManualPump = false; // Trạng thái điều khiển tay bơm

// ==========================================================
// HÀM LẮNG NGHE LỆNH TỪ APP BLYNK
// ==========================================================

// Điều khiển Quạt Nước từ xa
BLYNK_WRITE(VPIN_CONTROL_FAN) {// Khi nhấn nút trên App gửi xuống chân ảo
    int value = param.asInt(); // Lấy giá trị nút nhấn (0 hoặc 1)
    isManualFan = (value == 1); // Nếu nhấn nút trên App, bật chế độ thủ công
    digitalWrite(WATER_FAN_PIN, value); // Bật/Tắt quạt theo lệnh từ App
    Serial.print("Quạt Nước: "); Serial.println(isManualFan ? "BẬT THỦ CÔNG" : "CHẾ ĐỘ TỰ ĐỘNG");
}

// Điều khiển Bơm Nước từ xa
BLYNK_WRITE(VPIN_CONTROL_PUMP) { // Khi nhấn nút trên App gửi xuống chân ảo
    int value = param.asInt(); 
    isManualPump = (value == 1); // Nếu nhấn nút trên App, bật chế độ thủ công
    digitalWrite(WATER_PUMP_PIN, value);
    Serial.print("Bơm Nước: "); Serial.println(isManualPump ? "BẬT THỦ CÔNG" : "CHẾ ĐỘ TỰ ĐỘNG");
}

// ==========================================================
// HÀM LOGIC VÀ HIỂN THỊ
// ==========================================================

void updateLEDGroup(int value, int pinR, int pinY, int pinG, int low, int high) {
    if (value < low) { 
        digitalWrite(pinR, HIGH); digitalWrite(pinY, LOW); digitalWrite(pinG, LOW);
    } 
    else if (value >= low && value < high) { 
        digitalWrite(pinR, LOW); digitalWrite(pinY, HIGH); digitalWrite(pinG, LOW);
    } 
    else { 
        digitalWrite(pinR, LOW); digitalWrite(pinY, LOW); digitalWrite(pinG, HIGH);
    }
}

void runWaterLogic() {
    Serial.println("\n--- WATER SYSTEM STATUS ---");

    // 1. Đọc Nhiệt độ & Xử lý Quạt
    sensors.requestTemperatures(); // Gửi lệnh đọc nhiệt độ
    float wTemp = sensors.getTempCByIndex(0); // Đọc nhiệt độ nước đầu tiên
    
    if (wTemp != DEVICE_DISCONNECTED_C) {// Kiểm tra cảm biến có hoạt động
        Serial.print("Temp: "); Serial.print(wTemp); Serial.println(" C"); // In nhiệt độ ra Serial Monitor
        Blynk.virtualWrite(VPIN_WATER_TEMP, wTemp);// Gửi nhiệt độ lên Blynk Dashboard
        
        // Nếu KHÔNG ở chế độ thủ công, chạy tự động theo nhiệt độ
        if (!isManualFan) {
            digitalWrite(WATER_FAN_PIN, (wTemp > WATER_TEMP_HIGH) ? HIGH : LOW);
        }
    }

    // 2. Đọc pH, EC & Cập nhật LED
    int ph_raw = analogRead(PH_WATER_PIN); //
    int ec_raw = analogRead(EC_WATER_PIN);
    
    updateLEDGroup(ph_raw, LED_PH_R, LED_PH_Y, LED_PH_G, PH_LOW_RED, 2800);
    updateLEDGroup(ec_raw, LED_EC_R, LED_EC_Y, LED_EC_G, EC_LOW_RED, 3200);

    // 3. Xử lý Bơm Dinh Dưỡng
    // Nếu KHÔNG ở chế độ thủ công, chạy tự động theo mức đỏ
    if (!isManualPump) {
        if (ph_raw < PH_LOW_RED || ec_raw < EC_LOW_RED) {
            digitalWrite(WATER_PUMP_PIN, HIGH);
        } else {
            digitalWrite(WATER_PUMP_PIN, LOW);
        }
    }
    
    // 4. Đồng bộ trạng thái lên Blynk Dashboard
    Blynk.virtualWrite(VPIN_WATER_PH, ph_raw);
    Blynk.virtualWrite(VPIN_WATER_EC, ec_raw);
    Blynk.virtualWrite(VPIN_WATER_FAN_STATUS, digitalRead(WATER_FAN_PIN));
    Blynk.virtualWrite(VPIN_WATER_PUMP_STATUS, digitalRead(WATER_PUMP_PIN));
    
    Serial.print("Fan: "); Serial.println(digitalRead(WATER_FAN_PIN) ? "ON" : "OFF");
    Serial.print("Pump: "); Serial.println(digitalRead(WATER_PUMP_PIN) ? "ON" : "OFF");
}

BLYNK_CONNECTED() {
    Blynk.syncAll(); // Đồng bộ trạng thái nút nhấn khi kết nối lại
}

void setup() {
    Serial.begin(115200);// Khởi động cổng Serial để theo dõi
    
    // Thiết lập chân Output
    int outPins[] = {WATER_FAN_PIN, WATER_PUMP_PIN, 18, 19, 21, 22, 23, 25};
    for(int i=0; i<8; i++) {
        pinMode(outPins[i], OUTPUT);
        digitalWrite(outPins[i], LOW);// Khởi động tất cả chân Output ở mức LOW
    }
    
    sensors.begin();// Khởi động cảm biến nhiệt độ DS18B20
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);  // Kết nối Blynk Cloud
    
    timer.setInterval(2000L, runWaterLogic); // Chạy hàm xử lý mạch Nước mỗi 2 giây
}

void loop() {/
    Blynk.run();
    timer.run();
}