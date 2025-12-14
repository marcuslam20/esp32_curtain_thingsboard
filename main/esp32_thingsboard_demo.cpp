// File: main/esp32_thingsboard_demo.cpp (ĐÃ SỬA LỖI LOGIC CHỜ WI-FI)

#include <stdio.h>
#include <string.h>
#include <cstdlib>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h" 
#include "esp_system.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
#include "esp_wifi.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
// Thư viện ThingsBoard
#include "Espressif_MQTT_Client.h"
#include "ThingsBoard.h"
#include "Telemetry.h" 
#include "RPC_Callback.h" 
#include "Server_Side_RPC.h" 
#include <ArduinoJson.h> 
#include <iterator>
#include "serviceRF.h"

// --- CẤU HÌNH 
#define WIFI_SSID           "T3 61 74 Thanh Cong"         
#define WIFI_PASSWORD       "0368344730"            
#define THINGSBOARD_HOST    "performentmarketing.ddnsgeek.com"    
#define THINGSBOARD_PORT    1883                       
#define ACCESS_TOKEN        "9bDZkl9mEijq78jWmPZK" 
// --- KẾT THÚC CẤU HÌNH ---

// TEST LED TOGGLE
#define LED_GPIO_PIN (gpio_num_t)2

static const char *TAG = "MAIN_APP";

// Biến toàn cục để xử lý sự kiện Wi-Fi
static EventGroupHandle_t s_wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0

// Khởi tạo đối tượng MQTT Client
Espressif_MQTT_Client<DefaultLogger> mqtt_client;
ThingsBoard tb(mqtt_client); 

// === KHAI BÁO RPC VÀ API TĨNH ===
void setFan_rpc_handler(const JsonVariantConst &params, JsonDocument &response);
void getState_rpc_handler(const JsonVariantConst &params, JsonDocument &response);

// 1. Khai báo RPC_Callback tĩnh/toàn cục
static RPC_Callback setFan_callback("setRelayState", setFan_rpc_handler);
static RPC_Callback getState_callback("getState", getState_rpc_handler);

// 2. Định nghĩa số lượng callback
const size_t NUM_RPC_CALLBACKS = 2;
// const size_t MAX_RPC_RESPONSE_SIZE = 256U;
const size_t MAX_SIMULTANEOUS_RPC_RESPONSES = 2;
// 3. Định nghĩa mảng C-style chứa các callbacks (Sẽ được truyền vào RPC_Subscribe)
static RPC_Callback rpc_callbacks_arr[] = {
    setFan_callback,
    getState_callback
};

// 4. Khởi tạo Server_Side_RPC bằng hàm tạo mặc định
static Server_Side_RPC<NUM_RPC_CALLBACKS, MAX_SIMULTANEOUS_RPC_RESPONSES> rpc_server_handler; 

// 5. Định nghĩa mảng API Implementations tĩnh
static IAPI_Implementation* api_implementations[] = { &rpc_server_handler };
const size_t NUM_API_IMPLEMENTATIONS = sizeof(api_implementations) / sizeof(api_implementations[0]);
// =========================================================================


void nvs_init(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
}
// TEST LED TOGGLE FUNCTION
void led_init() {
    gpio_reset_pin(LED_GPIO_PIN);
    gpio_set_direction(LED_GPIO_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO_PIN, 0);
    ESP_LOGI(TAG, "LED da duoc khoi tao tren GPIO %d", LED_GPIO_PIN);
}

// Hàm xử lý các sự kiện Wi-Fi 
static void event_handler(void* arg, esp_event_base_t event_base,
                                int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "Da nhan IP: " IPSTR, IP2STR(&event->ip_info.ip));
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT); // Báo hiệu kết nối thành công
    }
}

static void wifi_init() {
    s_wifi_event_group = xEventGroupCreate(); // Khởi tạo Event Group

    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    
    // Đăng ký Event Handler để xử lý kết nối
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL, NULL));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL, NULL));

    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // Cấu hình Wi-Fi 
    wifi_config_t wifi_config = {}; 
    strncpy((char*)wifi_config.sta.ssid, WIFI_SSID, sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char*)wifi_config.sta.password, WIFI_PASSWORD, sizeof(wifi_config.sta.password) - 1);
    wifi_config.sta.scan_method = WIFI_FAST_SCAN;
    wifi_config.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL;
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    // CHỜ ĐẾN KHI KẾT NỐI WI-FI THÀNH CÔNG (Block the call)
    ESP_LOGI(TAG, "Dang cho Wi-Fi ket noi va lay IP...");
    xEventGroupWaitBits(s_wifi_event_group,
                        WIFI_CONNECTED_BIT,
                        pdFALSE,
                        pdFALSE,
                        portMAX_DELAY);
    
    ESP_LOGI(TAG, "Wi-Fi da ket noi thanh cong!");
}

// RPC Handler From ThingsBoard

void setFan_rpc_handler(const JsonVariantConst &params, JsonDocument &response) {
    
    // --- DEBUG: Print Raw Params ---
    char params_buffer[128];
    size_t len = serializeJson(params, params_buffer, sizeof(params_buffer));
    
    if (len > 0 && len < sizeof(params_buffer)) {
        ESP_LOGI(TAG, "RPC DEBUG: Raw Params: %s", params_buffer);
    } else {
        ESP_LOGW(TAG, "RPC DEBUG: Raw Params length: %u", len);
    }
    // ------------------------------------------
    
    bool state = (gpio_get_level(LED_GPIO_PIN) == 1); // Giữ trạng thái hiện tại
    const char* received_value_log = "UNKNOWN_FORMAT_FAILED"; 

    // BƯỚC 1: Xử lý trường hợp SCALAR INTEGER (Target mới: params là 1 hoặc 0)
    if (params.is<int>()) {
        int received_int = params.as<int>();
        state = (received_int != 0); // Nếu là 1 -> true (ON), 0 -> false (OFF)
        received_value_log = state ? "SCALAR_INT_SUCCESS_ON" : "SCALAR_INT_SUCCESS_OFF";
    }
    // BƯỚC 2: Fallback cho định dạng Object cũ (Chỉ để an toàn)
    else if (params.is<JsonObject>() && params.containsKey("state")) {
         // Ép kiểu cưỡng bức lần cuối cho trường hợp Object cũ (nếu có)
         JsonVariantConst state_value = params["state"];
         if (!state_value.isNull()) {
            int received_int = state_value.as<int>();
            state = (received_int != 0);
            received_value_log = state ? "OBJECT_FALLBACK_ON" : "OBJECT_FALLBACK_OFF";
         }
    }
    
    // Thực hiện lệnh điều khiển
    gpio_set_level(LED_GPIO_PIN, state ? 1 : 0);

    if (state) {
        Curtain_Send_Close_Command();
        ESP_LOGI(TAG, "Den LED da duoc BAT va Curtain da Close .");
    } else {
        Curtain_Send_Stop_Command();
        ESP_LOGI(TAG, "Den LED da duoc TAT va Curtain da Stop.");
    }
    ESP_LOGI(TAG, "RPC 'setRelayState' received state: '%s'. Result: %s", received_value_log, state ? "ON" : "OFF");

    // Trả lời ThingsBoard
    response["success"] = true;
    response["state"] = state ? "on" : "off";
}
void getState_rpc_handler(const JsonVariantConst &params, JsonDocument &response) {
    int current_state = gpio_get_level(LED_GPIO_PIN);
    bool state_bool = (current_state == 1);
    response["state"] = state_bool;
    ESP_LOGI(TAG, "RPC 'getState' da duoc goi. Trang thai hien tai: %s", current_state ? "ON" : "OFF");
}
// Hàm gửi Telemetry (Đã sửa lỗi Template Deduction)
void send_telemetry_data() {
    static float temperature = 25.0f;
    static int humidity = 60;
    temperature += 0.1f;
    humidity += (rand() % 3 - 1); 

    static Telemetry telemetry[2]; 
    telemetry[0] = Telemetry("temperature", temperature);
    telemetry[1] = Telemetry("humidity", humidity);

    // FIX: Chỉ định rõ ràng tham số template <2>
    if (tb.sendTelemetry<2>(&telemetry[0], &telemetry[2])) {
        ESP_LOGI(TAG, "Da gui Telemetry thanh cong: Temp=%.2f, Hum=%d", temperature, humidity);
    } else {
        ESP_LOGE(TAG, "Gui Telemetry that bai.");
    }
}

extern "C" {
    void app_main(void) {
        // 1. Khởi tạo và CHỜ Wi-Fi kết nối
        led_init();
        wifi_init();
        nvs_init();
        RF_Service_gateway_start(); // Khởi động dịch vụ RF Gateway
        OnGatewayPairCurtain(); // Bắt đầu ghép đôi Curtain 

        // Khai báo biến lập lịch (FIX LỖI BIÊN DỊCH TRƯỚC ĐÓ)
        uint64_t last_telemetry_time = esp_timer_get_time(); 
        const uint64_t TELEMETRY_INTERVAL_US = 10000000ULL; // 10 giây
        tb.setBufferSize(1024U, 1024U);
        // 2. Vòng lặp chính của ứng dụng
        while (1) {
                
            // 3. Kết nối ThingsBoard (Chỉ chạy khi Wi-Fi đã kết nối ở bước 1)
            if (!tb.connected()) {
                ESP_LOGI(TAG, "Dang co gang ket noi ThingsBoard...");
                
                // Gọi hàm connect() với đầy đủ tham số
                if (tb.connect(THINGSBOARD_HOST, ACCESS_TOKEN, THINGSBOARD_PORT)) {
                    ESP_LOGI(TAG, "Ket noi ThingsBoard thanh cong!");

                   // Bước 3a: Đăng ký API Implementations (Chỉ cần cho ThingsBoard biết rằng có RPC handler)
                    IAPI_Implementation** start_ptr = (IAPI_Implementation**)api_implementations;
                    IAPI_Implementation** end_ptr = (IAPI_Implementation**)(api_implementations + NUM_API_IMPLEMENTATIONS);
                    tb.Subscribe_API_Implementations(start_ptr, end_ptr);

                    // Bước 3b: Đăng ký RPC Callbacks tường minh (QUAN TRỌNG - FIX LỖI TEMPLATE SỬ DỤNG std::begin/std::end)
                    if (!rpc_server_handler.RPC_Subscribe(std::begin(rpc_callbacks_arr), std::end(rpc_callbacks_arr))) {
                        ESP_LOGE(TAG, "Loi! Khong dang ky duoc RPC handlers!");
                    } else {
                         ESP_LOGI(TAG, "Server-side RPC handlers registered successfully.");
                    }
                   
                    last_telemetry_time = esp_timer_get_time(); // Reset timer sau khi kết nối lại
                } else {
                    ESP_LOGE(TAG, "Ket noi ThingsBoard that bai. Thu lai sau...");
                    vTaskDelay(pdMS_TO_TICKS(5000));
                    continue;
                }
            }
            
            // 4. Gửi dữ liệu và duy trì kết nối
            // send_telemetry_data();
            tb.loop();

            // Chờ 10 giây trước khi gửi lần tiếp theo
            // vTaskDelay(pdMS_TO_TICKS(60000));
            // Chỉ gửi Telemetry sau mỗi 10 giây
            if (esp_timer_get_time() - last_telemetry_time >= TELEMETRY_INTERVAL_US) {
                send_telemetry_data();
                last_telemetry_time = esp_timer_get_time();
            }

            // Dùng delay nhỏ
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }
}