#include <SD.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <MPU9250_WE.h>

#define SSPin 3

uint32_t TimeSS = 0;
uint32_t Time = 0;
uint8_t StartFlag = 0;
uint8_t ApogeeFlag = 0;
uint8_t SSFlag = 0;
uint8_t LandingFlag = 0;
float Altitude_1 = 0;
float Altitude_2 = 0;
float ax, ay, az;
float gx, gy, gz;
double P, T, P0, Alt;

// Используем F-строки для экономии RAM
String TeamID = "TeamID";

// Глобальные объекты
Adafruit_BMP280 bmp;
MPU9250_WE mpu(0x68);

File myFile;

void setup() {
  Serial.begin(115200);
  pinMode(SSPin, OUTPUT);
  
  Wire.begin();
  Wire.setClock(400000); // Увеличиваем скорость I2C
  delay(100);
  
  // Инициализация BMP280 с более быстрыми настройками
  bool bmpOk = bmp.begin(0x76) || bmp.begin(0x77);
  bool mpuOk = mpu.init();
  
  if(bmpOk) {
    // БЫСТРЫЕ НАСТРОЙКИ BMP280:
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     // Normal mode (не sleep)
                    Adafruit_BMP280::SAMPLING_X1,     // Давление: x1 (быстрее чем x2)
                    Adafruit_BMP280::SAMPLING_X1,     // Температура: x1 
                    Adafruit_BMP280::FILTER_OFF,      // Фильтр ВЫКЛЮЧЕН (самое важное!)
                    Adafruit_BMP280::STANDBY_MS_1);   // Минимальная задержка между измерениями
                    
    P0 = bmp.readPressure() / 100.0;
    
    // Альтернативный способ - принудительный режим (еще быстрее)
    // bmp.setSampling(Adafruit_BMP280::MODE_FORCED,
    //                Adafruit_BMP280::SAMPLING_X1,
    //                Adafruit_BMP280::SAMPLING_X1,
    //                Adafruit_BMP280::FILTER_OFF);
  }
  
  if(mpuOk) {
    mpu.setAccRange(MPU9250_ACC_RANGE_16G);
    mpu.setGyrRange(MPU9250_GYRO_RANGE_2000);
    mpu.setAccDLPF(MPU9250_DLPF_6);
    mpu.setGyrDLPF(MPU9250_DLPF_6);
  }
  
  SD.begin(10);
}

void loop() { 
  Time = millis();
  
  Altitude_2 = Altitude_1;
  Altitude_1 = Alt;
  
  // Чтение данных BMP280
  // Для режима FORCED раскомментируйте:
  // bmp.takeForcedMeasurement();
  
  P = (bmp.readPressure() / 100.0);
  T = bmp.readTemperature();
  Alt = bmp.readAltitude(P0);
  
  // Чтение MPU9250
  xyzFloat accelData = mpu.getAccRawValues();
  xyzFloat gyroData = mpu.getGyrRawValues();
  ax = accelData.x; ay = accelData.y; az = accelData.z;
  gx = gyroData.x; gy = gyroData.y; gz = gyroData.z;
  
  // Логика полета
  if (!StartFlag && Alt > 10) StartFlag = 1;
  if (!ApogeeFlag && StartFlag && (Altitude_2 > Alt) && (Altitude_1 > Alt)) ApogeeFlag = 1;
  if (!SSFlag && ApogeeFlag && (Alt < 150)) {
    SSFlag = 1;
    digitalWrite(SSPin, HIGH);
    TimeSS = millis();
  }
  if (SSFlag && (millis() - TimeSS > 4000)) digitalWrite(SSPin, LOW);
  if (!LandingFlag && SSFlag && (Alt < 15) && (Altitude_1 < 15) && (Altitude_2 < 15)) LandingFlag = 1;
  if (LandingFlag) tone(6, 1000);
  
  // Быстрый вывод в Serial
  Serial.print(TeamID); Serial.print(';');
  Serial.print(Time); Serial.print(';');
  Serial.print(Alt); Serial.print(';');
  Serial.print(P*100); Serial.print(';');
  Serial.print(sqrt(ax*ax + ay*ay + az*az)); Serial.print(';');
  Serial.print(StartFlag); Serial.print(';');
  Serial.print(ApogeeFlag); Serial.print(';');
  Serial.print(SSFlag); Serial.print(';');
  Serial.print(LandingFlag); Serial.print(';');
  Serial.print(T); Serial.println(';');
  
  // Запись на SD
  myFile = SD.open("data.txt", FILE_WRITE);
  if(myFile){
    myFile.print(TeamID); myFile.print(';');
    myFile.print(Time); myFile.print(';');
    myFile.print(Alt); myFile.print(';');
    myFile.print(P*100); myFile.print(';');
    myFile.print(T); myFile.print(';');
    myFile.print(ax, 2); myFile.print(';');
    myFile.print(ay, 2); myFile.print(';');
    myFile.print(az, 2); myFile.print(';');
    myFile.print(gx, 2); myFile.print(';');
    myFile.print(gy, 2); myFile.print(';');
    myFile.print(gz, 2); myFile.print(';');
    myFile.print(StartFlag); myFile.print(';');
    myFile.print(ApogeeFlag); myFile.print(';');
    myFile.print(SSFlag); myFile.print(';');
    myFile.println(LandingFlag);
    myFile.close();
  }
  
  delay(20); // Еще меньше задержка
}
