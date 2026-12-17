#ifndef MAIN_H
#define MAIN_H

#include <stdint.h>
#include <shiftregister_gpio.h>
#include "dgx_image.h"
#include <string.h>
#include <semaphore.h>
#include <cJSON.h>
#include <esp_littlefs.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "driver/ledc.h"
#include "nvs_flash.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "bus/dgx_spi_esp32.h"
#include "drivers/st7796s.h"
#include "dgx_bits.h"
#include "dgx_draw.h"
#include "dgx_font.h"
#include "fonts/DroidSansRegular9.h"
#include "dgx_vscreen.h"
#include "iot_button.h"
#include "button_gpio.h"
#include "esp_netif_sntp.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_adc/adc_oneshot.h"
#include "protocol_examples_common.h"
#include "freertos/queue.h"

// Constants
//*********************************************************************************************************************

// NWS API string constants 
#define API_HOST    "https://api.weather.gov/"
#define LATITUDE    "39.9623"
#define LONGITUDE   "-76.7276"
#define NWS_API_ITEM_LIMIT  "1"
#define LAT_LONG_DELIM  ","
#define PARAM_DELIM "&"
#define PARAM_START "?"
#define NWS_API_URL_PART_LIMIT_PARAM    "limit="
#define NWS_API_URL_POINT_PARAM "point="
#define NWS_API_ALERT_REGION    "PA"
#define NWS_API_POINTS_URL_PART "points/"
#define NWS_API_ALERTS_URL_PART "alerts/active"
#define NWS_API_OBSERVATIONS_LATEST_URL_PART    "/observations/latest"
#define NWS_API_MESSAGE_TYPE_ALERT  "Alert"

// JSON string constants
#define JSON_PROPERTIES "properties"
#define JSON_OBSERVATION_STATIONS   "observationStations"
#define JSON_TEMPERATURE    "temperature"
#define JSON_VALUE  "value"
#define JSON_TEXT_DESCRIPTION   "textDescription"
#define JSON_WIND_SPEED "windSpeed"
#define JSON_WIND_DIR   "windDirection"
#define JSON_DEWPOINT   "dewpoint"
#define JSON_FORECAST   "forecast"
#define JSON_PERIODS    "periods"
#define JSON_IS_DAYTIME    "isDaytime"
#define JSON_FEATURES "features"
#define JSON_EXTREME  "extreme"
#define JSON_SEVERE "severe"
#define JSON_MODERATE "moderate"
#define JSON_SEVERITY   "severity"
#define JSON_EVENT  "event"
#define JSON_DATE_TIME  "dateTime"
#define JSON_TONIGHT  "Tonight"
#define JSON_NAME  "name"
#define JSON_SHORT_FORECAST "shortForecast"
#define JSON_START_TIME "startTime"
#define JSON_END_TIME "endTime"
#define JSON_NIGHT  " Night"
#define JSON_SUNNY  "Sunny"
#define JSON_VISIBILITY "visibility"
#define JSON_DETAILED_FORECAST  "detailedForecast"
#define JSON_STATION_NAME "stationName"
#define JSON_CLOUD_LAYERS "cloudLayers"
#define JSON_BASE "base"

// Logging string constants
#define TAG_HTTP_GET    "http_get"
#define TAG_INFO    "INFO"
#define TAG_ERROR   "ERROR"

// Menu string constants
#define MENU_OPTION_BACK    "Back"
#define MENU_OPTION_CLEAR_ERROR_CODE  "Clear Error Code"
#define MENU_OPTION_SYSTEM_INFO  "View System Info"
#define MENU_OPTION_CLEAR "Clear"
#define MENU_OPTION_CLOUDY  "Cloudy"
#define MENU_OPTION_FOG "Fog"
#define MENU_OPTION_PARTLY_CLOUDY "Partly Cloudy"
#define MENU_OPTION_SCATTERED_SHOWERS "Scattered Showers"
#define MENU_OPTION_SNOW  "Snow"
#define MENU_OPTION_THUNDERSTORM  "Thunderstorm"
#define MENU_OPTION_TORNADO_WARNING "Tornado Warning"
#define MENU_OPTION_TORNADO_WATCH "Tornado Watch"
#define MENU_OPTION_UPDATE_FORECASTS  "Update Forecasts"
#define MENU_OPTION_UPDATE_CC "Update Current Conditions"
#define MENU_OPTION_SCROLLING_TEXT  "Scrolling Text"
#define MENU_OPTION_WRAPPED_TEXT  "Wrapped Text"

#define MENU_PRESS_MENU_BTN_TO_EXIT_VIEW  "Press 'Menu' button to exit view"

// State and view constants
#define STATE_INIT  UINT8_C(0)
#define STATE_MAIN  UINT8_C(1)
#define STATE_MENU  UINT8_C(2)

#define VIEW_CC  UINT8_C(0)
#define VIEW_FORECAST UINT8_C(1)
#define VIEW_LOCAL_FORECAST UINT8_C(2)
#define VIEW_SI UINT8_C(3)
#define VIEW_WRAPPED_TEXT UINT8_C(4)
#define VIEW_MENU UINT8_C(5)

// Current condition string constants
#define CC_CLEAR    "Clear"
#define CC_CLOUDY    "Cloudy"
#define CC_PARTLY   "Partly"
#define CC_RAIN "Rain"
#define CC_SHOWERS  "Showers"
#define CC_SNOW "Snow"
#define CC_THUNDER  "Thunder"
#define CC_FOG  "Fog"
#define CC_HAZE "Haze"
#define WIND_DIR_N  "N "
#define WIND_DIR_NW "NW"
#define WIND_DIR_W  "W "
#define WIND_DIR_SW "SW"
#define WIND_DIR_S  "S "
#define WIND_DIR_SE "SE"
#define WIND_DIR_E  "E "
#define WIND_DIR_NE "NE"

// File constants
#define FILE_PATH_BUFFER_SIZE UINT16_C(128)

#define BASE_PATH  "/littlefs"
#define PARTITION_NAME  "littlefs"
#define FILE_LOGO_BIN "logo.bin"
#define FILE_SUN_BIN  "sun.bin"
#define FILE_CLOUD_BIN  "cloud.bin"
#define FILE_RAIN_BIN "rain.bin"
#define FILE_STORM_BIN  "storm.bin"
#define FILE_DEWPOINT_BIN "dewpoint.bin"
#define FILE_HIGH_BIN "high.bin"
#define FILE_LOW_BIN  "low.bin"
#define FILE_SNOW_BIN "snow.bin"
#define FILE_MOON_BIN "moon.bin"
#define FILE_UNKNOWN_BIN  "unknown.bin"
#define FILE_NOAA_BIN "noaa.bin"
#define FILE_FOG_BIN  "fog.bin"

#define IMG_ARR_SIZE 1024U

// UI string constants
#define HEADER_CURR_CONDITIONS   "Current Conditions"
#define HEADER_EXT_FORECAST "Extended Forecast"
#define HEADER_LOCAL_FORECAST "Local Forecast"
#define FOOTER_WS32 "Weather Star 32"
#define FOOTER_BY "Joshua Snyder"
#define TEST_WRAPPED_TEXT "According to all known laws of aviation, there is no way that a bee should be able to fly. Its wings are too small to get its fat little body off the ground. The bee, of course, flies anyway. Because bees don't care what humans think is impossible."

// API constants
#define HTTP_GET_RESPONSE_BUFFER_SIZE   UINT16_C(32768)
#define DATE_BUFFER_SIZE   UINT8_C(32)
#define TIME_BUFFER_SIZE  UINT8_C(8)
#define ALERT_EVENT_BUFFER_SIZE UINT8_C(32)
#define REQUEST_URL_BUFFER_SIZE    UINT8_C(1024)
#define OB_STN_BUFFER_SIZE UINT8_C(255)
#define SEVERITY_BUFFER_SIZE UINT8_C(16)
#define DATE_TIME_STRING_BUFFER_SIZE  UINT16_C(32)
#define TIME_ZONE "EST5EDT,M3.2.0,M11.1.0"
#define DATE_TIME_STRING_FORMAT "%Y-%m-%dT%H:%M:%S"
#define MAX_EF_COUNT  UINT8_C(7)
#define MAX_EF_COUNT_PER_MAIN_STATE UINT8_C(3)

// Menu constants
#define MENU_JSON_STR "{\"Menu\":{\"Back\":0,\"Settings\":{\"Back\":0},\"Tests\":{\"Back\":0,\"EAS\":[\"Back\",\"Blizzard Watch\",\"Blizzard Warning\",\"Severe T'storm Watch\",\"Severe T'storm Warning\",\"Tornado Watch\",\"Tornado Warning\"],\"Current Conditions\":[\"Back\",\"Clear\",\"Cloudy\",\"Fog\",\"Partly Cloudy\",\"Scattered Showers\",\"Snow\",\"Thunderstorm\"],\"Wrapped Text\":0},\"View System Info\":0,\"Clear Error Code\":0,\"Update Forecasts\":0,\"Update Current Conditions\":0,\"Test\":0}}"
#define MENU_NODE_DATA_BUFFER_SIZE  UINT8_C(50)
#define MENU_OPTION_BUFFER_SIZE UINT8_C(50)
#define MENU_MAX_OPTIONS_DISPLAYED  UINT8_C(8)

// System info constants
#define HEAP_SIZE_BUFFER_SIZE UINT8_C(32)

// Buzzer constants
#define EAS_TONE_FREQ_1 UINT16_C(850)
#define EAS_TONE_FREQ_2 UINT16_C(860)
#define BUZZER_POWER_ON_FREQ  UINT16_C(1000)
#define BUZZER_POWER_ON_DURATION_MS UINT16_C(250)
#define EAS_TONE_DURATION_MS  UINT16_C(3000)
const ledc_timer_bit_t BUZZER_DUTY_RESOLUTION = LEDC_TIMER_16_BIT;

// UI constants
#define MAIN_CONTAINER_COLOR  dgx_rgb_to_16(41, 54, 103)
#define TEXT_SIZE   UINT8_C(2)
#define SHADOW_OFFSET INT8_C(3)

#define STATE_TITLE_BUFFER_SIZE UINT8_C(32)
#define STATE_TITLE_CURRENT_CONDITIONS  "Current Conditions"
#define STATE_TITLE_LOCAL_FORECAST  "Local Forecast"
#define STATE_TITLE_EXT_FORECAST  "Extended Forecast"
#define STATE_TITLE_MENU  "Menu"

#define HEADER_RECT_X_POS INT8_C(0)
#define HEADER_RECT_Y_POS INT8_C(10)
#define HEADER_RECT_W INT16_C(370)
#define HEADER_RECT_H INT8_C(40)
#define HEADER_TEXT_X_POS INT16_C(10)
#define HEADER_TEXT_Y_POS INT16_C(35)

#define DATE_X_POS INT16_C(380)
#define DATE_Y_POS  INT8_C(25)
#define TIME_X_POS  INT16_C(400)
#define TIME_Y_POS  INT8_C(45)

#define EF_DAY_CONTAINER_X_POS_BASE INT8_C(10)
#define EF_DAY_1_CONTAINER_X_POS  INT8_C(5)
#define EF_DAY_2_CONTAINER_X_POS  INT8_C(165)
#define EF_CONTAINER_Y_POS  INT8_C(60)
#define EF_DAY_1_DAY_X_POS  INT8_C(62)
#define EF_DAY_2_DAY_X_POS  INT16_C(220)
#define EF_DAY_Y_POS  INT8_C(95)

#define EF_DAY_1_LOW_TEMP_X_POS  INT8_C(111)
#define EF_DAY_2_LOW_TEMP_X_POS  INT16_C(271)
#define EF_DAY_1_HIGH_TEMP_X_POS INT8_C(45)
#define EF_DAY_2_HIGH_TEMP_X_POS INT16_C(205)
#define EF_TEMP_Y_POS  INT16_C(300)
#define EF_TEMP_FONT_SCALE UINT8_C(3)

#define EF_SHORT_FORECAST_Y_POS INT16_C(190)

#define EF_CONTAINER_H  INT8_C(166)
#define EF_CONTAINER_W  INT8_C(146)

#define EF_IMG_SIZE INT8_C(32)
#define EF_IMG_SCALE  UINT8_C(2)

#define EF_DAY_1_IMG_X_POS  INT8_C(50)
#define EF_DAY_2_IMG_X_POS  INT16_C(209)
#define EF_IMG_Y_POS  INT8_C(115)

#define EF_HIGH_LOW_ARR_Y_POS INT16_C(185)

#define EF_TEMP_BUFFER_SIZE  UINT8_C(4)

#define CC_HIGH_ARR_X_POS INT16_C(199)
#define CC_LOW_ARR_X_POS  INT16_C(253)
#define CC_ARR_Y_POS  INT8_C(70)

#define CC_HIGH_TEMP_X_POS  INT16_C(234)
#define CC_LOW_TEMP_X_POS INT16_C(289)
#define CC_HIGH_LOW_TEMP_Y_POS  INT8_C(105)
#define CC_HIGH_LOW_TEMP_FONT_SCALE  UINT8_C(2)

#define CC_TEMP_X_POS INT16_C(100)
#define CC_TEMP_Y_POS INT8_C(90)

#define CC_WIND_X_POS INT16_C(210)
#define CC_WIND_Y_POS INT8_C(120)

#define CC_DEW_POINT_X_POS  INT16_C(255)
#define CC_DEW_POINT_Y_POS  INT16_C(155)
#define CC_DEW_POINT_IMG_Y_POS  INT16_C(170)
#define CC_DEW_POINT_IMG_SIZE INT8_C(16)

#define CC_VISIBILITY_X_POS INT16_C(190)
#define CC_VISIBILITY_Y_POS INT16_C(215)

#define CC_DESC_X_POS INT8_C(10)
#define CC_DESC_Y_POS INT16_C(230)

#define CC_CEILING_Y_POS  INT8_C(185)

#define CC_CONDITION_IMG_SIZE  INT8_C(32)
#define CC_CONDITION_IMG_X_POS  INT8_C(65)
#define CC_CONDITION_IMG_Y_POS  INT8_C(85)
#define CC_CONDITION_IMG_SCALE  INT8_C(3)

#define MAIN_CONTAINER_X_POS  INT8_C(5)
#define MAIN_CONTAINER_Y_POS  INT8_C(60)
#define MAIN_CONTAINER_W  INT16_C(470)
#define MAIN_CONTAINER_H  INT16_C(250)

#define SI_X_POS INT8_C(10)
#define SI_FREE_HEAP_SIZE_Y_POS INT8_C(80)
#define SI_MIN_FREE_HEAP_SIZE_Y_POS INT8_C(110)
#define SI_FONT_SCALE INT8_C(2)

#define ALERT_TEXT_X_POS  INT8_C(10)
#define ALERT_TEXT_Y_POS  INT8_C(20)
#define ALERT_RECT_X_POS  INT8_C(0)
#define ALERT_RECT_Y_POS  INT8_C(0)
#define ALERT_RECT_W  INT16_C(320)
#define ALERT_RECT_H INT8_C(30)

#define LF_TEXT_BOUND_W INT16_C(460)
#define LF_TEXT_X_POS INT8_C(10)
#define LF_TEXT_Y_POS INT8_C(65)
#define LF_TEXT_FONT_SCALE  INT8_C(2)

#define NOAA_LOGO_IMG_X_POS INT16_C(290)
#define NOAA_LOGO_IMG_Y_POS INT8_C(12)

#define LOGO_IMG_SIZE INT8_C(32)
#define LOGO_IMG_X_POS  INT8_C(15)
#define LOGO_IMG_Y_POS  INT8_C(-2)
#define LOGO_IMG_SCALE  INT8_C(2)

#define MENU_OPTION_X_POS  INT8_C(10)
#define MENU_OPTION_Y_POS INT8_C(60)
#define MENU_OPTION_OFFSET INT8_C(20)
#define MENU_TEXT_FONT_SCALE  UINT8_C(2)

#define EXIT_MESSAGE_X_POS  INT8_C(170)
#define EXIT_MESSAGE_Y_POS  INT16_C(220)
#define EXIT_MESSAGE_FONT_SCALE INT8_C(1)

#define HEADER_TEXT_FONT_SCALE  INT8_C(2)

#define WRAPPED_TEXT_ROW_OFFEST INT8_C(20)
#define WRAPPED_TEXT_MAX_NUM_ROWS UINT8_C(10)
#define WRAPPED_TEXT_TEMP_BUFFER_SIZE UINT16_C(512)
#define SHADOW_IMG_REPLACEMENT_COLOR  UINT16_C(0x1082)

// Weather data constants
#define DESC_BUFFER_SIZE  UINT8_C(255)
#define DAY_BUFFER_SIZE UINT8_C(4)
#define WIND_DIR_BUFFER_SIZE UINT8_C(3)
#define LOCAL_FORECAST_BUFFER_SIZE  UINT16_C(2048)
#define ALERT_CYCLE_MS  UINT16_C(10000) // 10 seconds
#define MAIN_STATE_CYCLE_MS UINT16_C(15000)  // 15 seconds
#define GENERIC_ALERT_EVENT "Check local news"

// Refresh time constants
#define FORECAST_REFRESH_TIME_MS  UINT64_C(28800000)  // 8 hours
#define CURR_CONDITIONS_REFRESH_TIME_MS UINT64_C(300000) // 5 minutes
#define ALERTS_TIME_REFRESH_MS  UINT32_C(120000)  // 2 minutes
#define TIME_REFRESH_TIME_MS  UINT16_C(60000) // 1 minute
#define MAIN_STATE_PROGRESS_BAR_TIME_MS UINT8_C(10)

// Current conditions constants
#define PM_THRESHOLD  UINT8_C(18)
#define CC_STAT_BUFFER_SIZE UINT8_C(50)
const bool DEG_F = true;

// Button constants;
#define BTN_SHORT_PRESS_TIME_MS  UINT8_C(200)
#define BTN_LONG_PRESS_TIME_MS  UINT16_C(5000)

// Seven segment error code constants
#define ERROR_NWS_API_GET UINT8_C(0x01)
#define ERROR_DISPLAY_CC  UINT8_C(0x02)
#define ERROR_DISPLAY_ALERT UINT8_C(0x03)
#define ERROR_SP_JSON UINT8_C(0x04)
#define ERROR_P_JSON  UINT8_C(0x05)
#define ERROR_EP_JSON UINT8_C(0x06)
#define ERROR_TIME_API_GET  UINT8_C(0x07)
#define ERROR_REQUEST_URL_LIMIT UINT8_C(0x08)
#define ERROR_FS_LOAD UINT8_C(0x09)

// draw_string() constants
#define FORMAT_WRAPPED  UINT8_C(0x01)
#define FORMAT_ALIGN_CENTER UINT8_C(0x02)
#define FORMAT_ALIGN_RIGHT  UINT8_C(0x04)

// Update display context constants
#define UPDATE_DISPLAY_CLEAR_SCREEN UINT8_C(0x1)
#define UPDATE_DISPLAY_DRAW_HEADER  UINT8_C(0x2)
#define UPDATE_DISPLAY_DRAW_DATE_TIME UINT8_C(0x4)
#define UPDATE_DISPLAY_DRAW_VIEW  UINT8_C(0x8)
#define UPDATE_DISPLAY_DRAW_ALERT UINT8_C(0x10)

// Bitmap image cache constants
#define FILE_NAME_BUFFER_SIZE UINT16_C(64)

// Pin constants
const gpio_num_t PIN_MENU = (gpio_num_t) GPIO_NUM_14;
const gpio_num_t PIN_MENU_UP = (gpio_num_t) GPIO_NUM_34;
const gpio_num_t PIN_MENU_DOWN = (gpio_num_t) GPIO_NUM_35;
const gpio_num_t PIN_BUZZER_1 = (gpio_num_t) GPIO_NUM_21;
const gpio_num_t PIN_BUZZER_2 = (gpio_num_t) GPIO_NUM_22;
const gpio_num_t PIN_BUZZER_VOL = (gpio_num_t) GPIO_NUM_25;
const gpio_num_t PIN_REG_SCLK = (gpio_num_t) GPIO_NUM_27;
const gpio_num_t PIN_REG_OE = (gpio_num_t) GPIO_NUM_13;
const gpio_num_t PIN_REG_SER = (gpio_num_t) GPIO_NUM_15;
const gpio_num_t PIN_REG_RCLK = (gpio_num_t) GPIO_NUM_12;
const gpio_num_t PIN_INC_DATA_LED = (gpio_num_t) GPIO_NUM_26;

// Structs
//*********************************************************************************************************************

typedef struct alert_node {
  char data[MENU_NODE_DATA_BUFFER_SIZE];
  char severity[SEVERITY_BUFFER_SIZE];
  time_t expire_time;
  struct alert_node *next_node;
} alert_node_t;

typedef struct {
  alert_node_t *root_node;
  alert_node_t *curr_node;
} alert_list_t;

typedef struct ext_forecast_node {
  struct ext_forecast_node *next_node;
  char desc[DESC_BUFFER_SIZE], day[DAY_BUFFER_SIZE];
  time_t start_time, end_time;
  uint8_t high_temp, low_temp;
} ext_forecast_node_t;

typedef struct {
  int16_t high_temp, low_temp, temperature, visibility;
  float dew_point, wind_speed, wind_dir_f, ceiling;
  char desc[DESC_BUFFER_SIZE], wind_dir[WIND_DIR_BUFFER_SIZE], location[DESC_BUFFER_SIZE];
} cc_info_t;

typedef struct main_state_node {
  uint8_t view;
  char local_forecast[LOCAL_FORECAST_BUFFER_SIZE], view_title[STATE_TITLE_BUFFER_SIZE];
  struct main_state_node *next_node;
  cc_info_t cc;
  ext_forecast_node_t *ext_forecasts_root_node; // 3 ext forecasts per main state
} main_state_node_t;

typedef struct {
  main_state_node_t *root_node;
  main_state_node_t *curr_node;
  uint8_t prev_state;
} main_state_list_t;

typedef struct {
  uint8_t draw_mode;  // DRAW_MODE_CENTER | DRAW_MODE_WRAPPED, etc.
  int bound_w, bound_h;
} draw_string_context_t;

typedef struct {
  char str[WRAPPED_TEXT_TEMP_BUFFER_SIZE];
  int y_pos;
} wrapped_string_row_t;

typedef struct {
  wrapped_string_row_t rows[WRAPPED_TEXT_MAX_NUM_ROWS];
  int num_rows;
} wrapped_string_data_t;

typedef struct {
  ledc_mode_t speed_mode;
  ledc_channel_t channel;
} buzzer_task_args_t;

typedef struct {
  uint8_t actions;
  char header_title[STATE_TITLE_BUFFER_SIZE];
} update_display_ctx_t;

typedef struct bitmap_image_cache_node {
  uint16_t *bitmap;
  char image_label[FILE_NAME_BUFFER_SIZE];
  struct bitmap_image_cache_node *next_node;
} bitmap_image_cache_node_t;

typedef struct {
  char option[MENU_OPTION_BUFFER_SIZE];
  void *arg;
  void (*function)(void *arg);
} menu_function_map_item_t;

typedef struct menu_node {
	char data[MENU_NODE_DATA_BUFFER_SIZE];
	struct menu_node *first_child;
	struct menu_node *next_sibling;
	struct menu_node *prev_sibling;
  menu_function_map_item_t *menu_map_item;
} menu_node_t;

typedef struct {
  char event[ALERT_EVENT_BUFFER_SIZE];
  char severity[SEVERITY_BUFFER_SIZE];
} test_alert_ctx_t;

// Global vars
//*********************************************************************************************************************

// Bitmap image cache
bitmap_image_cache_node_t *bitmap_image_cache_root_node = NULL;

// Buffer for HTTP response
char http_response_buffer[HTTP_GET_RESPONSE_BUFFER_SIZE];
int http_response_buffer_len = 0;
esp_http_client_config_t config;
esp_http_client_handle_t client;

// Buttons
button_config_t menu_btn_config, menu_up_btn_config, menu_down_btn_config;
button_gpio_config_t menu_btn_gpio_config, menu_down_btn_gpio_config, menu_up_btn_gpio_config;

// TFT SPI display bus and screen.
dgx_bus_protocols_t *bus;
dgx_screen_t *tft;

// Date and time
char date[DATE_BUFFER_SIZE], time_[TIME_BUFFER_SIZE];
int curr_day = 0;
int prev_day = -1;
bool is_night = false;
time_t curr_time_utc;

// Weather data
char temperature_char = 'C';

// Alert list (singly linked list)
alert_list_t alert_list;

// Menu variables
uint8_t curr_state, curr_view;
int8_t curr_menu_pos = 0;

// State and menu variables
menu_node_t *root_menu_node, *curr_parent_node, *curr_menu_node, *curr_section_lead_node, *global_temp_node;
main_state_list_t main_state_list = {0};

// Error bits
uint8_t error_bits = 0x00;

// Shift register configuration
shiftregister_config_t reg_config = {
    .data_io_num = PIN_REG_SER,
    .clk_io_num = PIN_REG_SCLK,
    .rclk_io_num = PIN_REG_RCLK,
    .mode = SHIFTREGISTER_MODE_WRITE
};

// Mutex
SemaphoreHandle_t mutex;

// Queues
QueueHandle_t update_display_queue;

// Task handles
TaskHandle_t forecast_task_handle, cc_task_handle, alert_task_handle, cycle_alert_task_handler, 
    cycle_main_state_task_handle, refresh_display_task_handle, time_task_handle, eas_task_handle_1, eas_task_handle_2,
    error_bits_task_handle;

// Timers
TimerHandle_t alert_cycle_timer, main_view_cycle_timer, cc_refresh_timer, forecast_refresh_timer, alert_refresh_timer,
    time_refresh_timer;

// File system
esp_vfs_littlefs_conf_t conf;

// ADC
adc_oneshot_unit_handle_t adcl_handle;
adc_oneshot_unit_init_cfg_t adc_init_cfg;
adc_oneshot_chan_cfg_t adc_chan_cfg;

// Buzzer duty
uint32_t curr_buzzer_duty;

// Macro functions
//*********************************************************************************************************************
#define CONVERT_TO_UNITS(T, val) ({*val = DEG_F ? (*val * 1.8) + 32 : *val;})

// Function prototypes
//*********************************************************************************************************************

uint16_t fast_blend(uint8_t alpha, uint32_t fgc, uint32_t bgc);
void fill_rect_v_gradient(int16_t x, int16_t y, int w, int h, uint32_t color_1, uint32_t color_2);

//*********************************************************************************************************************

bool read_buzzer_volume();

//*********************************************************************************************************************

uint16_t *fs_get_image_data(const char *file_name, size_t size);
void fs_add_image(const uint16_t *image_data, const char *file_name, unsigned int size);

void bitmap_image_cache_add_node(const char *file_name, uint16_t *bitmap);

uint16_t *get_image_data(const char *file_name, size_t size);

//*********************************************************************************************************************

char* string_to_lower(const char *str);
bool string_compare(const char *str_1, const char *str_2, int usr_comp_size);
bool string_contains(const char *str_1, const char *str_2, bool case_sensitive);

//*********************************************************************************************************************

dgx_font_context_t build_font_context(uint32_t color, int8_t scale);

//*********************************************************************************************************************

time_t get_utc_time_t_from_str(const char *datetime_str, const char *format);

//*********************************************************************************************************************

int divide_round_up(int a, int b);

void set_curr_state_title(char *new_curr_title);
void set_curr_ui_state(uint8_t new_curr_state);
void set_curr_mode_state(uint8_t new_curr_state);

//*********************************************************************************************************************

menu_node_t* menu_nodes_find_gp_node(menu_node_t *node, menu_node_t *grandparent_node);

void menu_action_exit();
void menu_action_back(void *arg);
void menu_action_set_cc(void *arg);
void menu_action_add_test_alert(void *arg);
void menu_action_view_si(void *arg);
void menu_action_view_wrapped_text(void *arg);
void menu_action_clear_error_code(void *arg);
void menu_action_update_cc(void *arg);
void menu_action_update_forecasts(void *arg);
void menu_action_perform();

menu_node_t* menu_nodes_create(cJSON *curr_json, menu_node_t *parent_node, bool is_array);

//*********************************************************************************************************************

esp_err_t http_event_handler(esp_http_client_event_t *evt);

//*********************************************************************************************************************

void main_states_add(const uint8_t view, const char *local_forecast, ext_forecast_node_t *forecasts_root_node, 
  char *view_title);
void main_states_remove_forecast();

//*********************************************************************************************************************

ext_forecast_node_t* ext_forecast_nodes_create(const char *desc, const char *day, uint8_t high_temp, uint8_t low_temp,
  const char *start_time_str, const char *end_time_str);
void ext_forecast_nodes_clear (ext_forecast_node_t *root_node);

//*********************************************************************************************************************

void draw_header_rect();
void draw_header_string(const char *str);

void draw_string(const char *str, int16_t x, int16_t y, dgx_font_context_t font_context, 
  draw_string_context_t *draw_string_context);
wrapped_string_data_t *get_wrapped_string_rows(const char *str, int16_t x, int16_t y, int16_t bound_width, 
  int16_t bound_height, dgx_font_context_t *font_context, draw_string_context_t *draw_string_context);

void draw_alert(alert_node_t *alert);

void draw_date_time();
void draw_exit_instructions(int x, int y);

void draw_bitmap(const uint16_t *bitmap, int size, int x, int y, uint32_t scale);
void draw_low_arrow_bitmap(int size, int x, int y, uint32_t scale);
void draw_high_arrow_bitmap(int size, int x, int y, uint32_t scale);
void draw_dew_point_bitmap(int size, int x, int y, uint32_t scale);
void draw_logo_bitmap(int size, int x, int y, uint32_t scale);
void draw_noaa_logo_bitmap(int size, int x, int y, uint32_t scale);
void draw_ext_forecast_condition_bitmap(const char *condition, int16_t container_x_pos);
void draw_condition_bitmap(const char *condition);

void draw_condition_clear(int size, int x, int y, uint32_t scale, bool time_sensitive);
void draw_condition_cloudy(int size, int x, int y, uint32_t scale);
void draw_condition_fog(int size, int x, int y, uint32_t scale);
void draw_condition_partly_cloudy(int size, int x, int y, uint32_t scale, bool time_sensitive);
void draw_condition_rain(int size, int x, int y, uint32_t scale);
void draw_condition_snow(int size, int x, int y, uint32_t scale);
void draw_condition_storm(int size, int x, int y, uint32_t scale);
void draw_condition_unknown(int size, int x, int y, uint32_t scale);

void draw_main_container();
void draw_ext_forecast_container(int x, int y);

void draw_for_new_state();

void clear_screen();

//*********************************************************************************************************************

void reset_response_buffer(char *response_buffer, int *response_len);
bool get_bit_val_at_pos(uint8_t num, uint8_t bit_pos);

//*********************************************************************************************************************

bool alerts_add_test_alert(const char *event, const char *severity);
bool alerts_add(const char *event, const char *alert_exp_date_time, const char *severity);
bool alerts_remove_expired();

//*********************************************************************************************************************

bool update_time();
bool update_alerts();
bool update_curr_conditions();
bool update_forecasts();
bool update_seven_seg();
void update_menu(bool menu, bool menu_up, bool menu_down);
void update_curr_alert();

//*********************************************************************************************************************

void draw_cc_view();
void draw_local_forecast_view();
void draw_ext_forecast_view();
void draw_menu_view();
void draw_si_view();
void draw_test_wrapped_text_view();
void draw_curr_alert();

//*********************************************************************************************************************

void http_get_current_conditions(void *arg);
void http_get_forecast(void *arg);
void http_get_alerts(void *arg);

void get_time(void *arg);

void check_error_bits(void *arg);
void check_and_update_display(void *arg);

void menu_btn_event(void *arg, void *usr_data);
void menu_up_btn_event(void *arg, void *usr_data);
void menu_down_btn_event(void *arg, void *usr_data);

void play_eas_tone_buzzer(void *arg);

void cycle_alerts(void *arg);
void cycle_main_states(void *arg);

//*********************************************************************************************************************

void alert_cycle_timer_callback(TimerHandle_t xTimer);
void main_view_cycle_timer_callback(TimerHandle_t xTimer);
void cc_refresh_timer_callback(TimerHandle_t xTimer);
void forecast_refresh_timer_callback(TimerHandle_t xTimer);
void alert_refresh_timer_callback(TimerHandle_t xTimer);
void time_refresh_timer_callback(TimerHandle_t xTimer);

//*********************************************************************************************************************

void init_pins();
bool init_display();
bool init_menu();
void init_http_client_config();
void init_buzzers();
void init_clock();
void init_fs();
void init_main_states();

void handle_init_error(const char *error_msg);

//*********************************************************************************************************************

// Menu functions
menu_function_map_item_t menu_function_map_items[15] = {
  {MENU_OPTION_BACK, NULL, menu_action_back},
  {MENU_OPTION_SYSTEM_INFO, NULL, menu_action_view_si},
  {MENU_OPTION_WRAPPED_TEXT, NULL, menu_action_view_wrapped_text},
  {MENU_OPTION_CLEAR_ERROR_CODE, NULL, menu_action_clear_error_code},
  {MENU_OPTION_UPDATE_CC, NULL, menu_action_update_cc},
  {MENU_OPTION_UPDATE_FORECASTS, NULL, menu_action_update_forecasts},
  {MENU_OPTION_CLEAR, CC_CLEAR, menu_action_set_cc},
  {MENU_OPTION_CLOUDY, CC_CLOUDY, menu_action_set_cc},
  {MENU_OPTION_FOG, CC_FOG, menu_action_set_cc},
  {MENU_OPTION_PARTLY_CLOUDY, CC_PARTLY, menu_action_set_cc},
  {MENU_OPTION_SCATTERED_SHOWERS, CC_RAIN, menu_action_set_cc},
  {MENU_OPTION_SNOW, CC_SNOW, menu_action_set_cc},
  {MENU_OPTION_THUNDERSTORM, MENU_OPTION_THUNDERSTORM, menu_action_set_cc},
  {MENU_OPTION_TORNADO_WARNING, &(test_alert_ctx_t){.event = MENU_OPTION_TORNADO_WARNING, .severity = JSON_EXTREME}, 
    menu_action_add_test_alert},
  {MENU_OPTION_TORNADO_WATCH, &(test_alert_ctx_t){.event = MENU_OPTION_TORNADO_WATCH, .severity = JSON_SEVERE}, 
    menu_action_add_test_alert}
};

#endif
