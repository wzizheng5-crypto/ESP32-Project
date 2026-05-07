#include "esp_camera.h"
#include "esp_timer.h"
#include "img_converters.h"
#include "Arduino.h"
#include "fb_gfx.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "esp_http_server.h"
#include <WiFi.h>

// Camera model selection
#define CAMERA_MODEL_AI_THINKER

#if defined(CAMERA_MODEL_AI_THINKER)
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22
#else
#error "Camera model not selected"
#endif

const char* ssid = "MY car";     // AP SSID
const char* password = "12345678";   // AP Password

extern int gpLed =  4; // Light control pin
extern String WiFiAddr = ""; // 定义全局变量 WiFiAddr

void startCameraServer();

void setup() {
  Serial.begin(115200);
  Serial.println();

  pinMode(gpLed, OUTPUT);
  digitalWrite(gpLed, LOW);

  // Camera configuration
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 16000000;
  config.pixel_format =  PIXFORMAT_YUV422;
  if (psramFound()) {
    //config.frame_size = FRAMESIZE_UXGA;
    config.frame_size = FRAMESIZE_QVGA;  // 最高支持QVGA分辨率
    config.jpeg_quality = 8;
    config.fb_count = 1;
  } else {
    config.frame_size = FRAMESIZE_QVGA; //FRAMESIZE_SVGA;
    config.jpeg_quality = 8;
    config.fb_count = 1;
  }

  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }

  // Adjust frame size
 // sensor_t* s = esp_camera_sensor_get();
 // s->set_framesize(s, FRAMESIZE_CIF);

  // Configure Wi-Fi in AP mode
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  // Set AP IP address to 192.168.4.1
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));

  // Print AP IP address
  IPAddress apIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(apIP);
  WiFiAddr = apIP.toString(); // 将 AP IP 地址存储到 WiFiAddr

  // Start camera server
  startCameraServer();

  Serial.println("Camera ready! Connect to: http://192.168.4.1");
}

void loop() {
  // Main loop can be used for additional tasks
}
