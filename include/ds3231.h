/**
 * @file ds3231.h
 * @brief Public API for the DS3231 RTC driver
 */

#pragma once

#include <time.h>
#include <stdbool.h>
#include "driver/i2c_master.h"
#include "esp_err.h"

#define DS3231_I2C_ADDR_DEFAULT         0x68                     /**< I2C address of the DS3231 */
#define DS3231_I2C_SPEED_MAX        400000UL                     /**< Maximum I2C bus clock speed in Hz */
#define DS3231_TIMEOUT_MS               50                       /**< Default timeout of each I2C transaction im ms */
#define DS3231_LOCK_TIMEOUT_MS          (20 * DS3231_TIMEOUT_MS) /**< Internal mutex timeout in ms */

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @brief Time format of the device
 */
typedef enum {
    DS3231_TIME_FORMAT_12H, /**< 12-hour format with AM/PM  */
    DS3231_TIME_FORMAT_24H /**< 24-hour format */
} ds3231_time_format_t;

/**
 * @brief Square wave output on the INT/SQW pin
 */
typedef enum {
    DS3231_FREQ_1HZ    = 0x00, /**<1 Hz */
    DS3231_FREQ_1024HZ = 0x08, /**<1.024 kHz */
    DS3231_FREQ_4096HZ = 0x10, /**<4.096 kHz */
    DS3231_FREQ_8192HZ = 0x18  /**<8.192 kHz */
} ds3231_squarewave_freq_t;

/**
 * @brief Alarms whose interrupts are enabled
 */
typedef enum {
    DS3231_ALARM_NONE   = 0x00, /**< No alarm interrupts enabled */
    DS3231_ALARM_A1     = 0x01, /**< Alarm 1 interrupt enabled */
    DS3231_ALARM_A2     = 0x02, /**< Alarm 2 interrupt enabled */
    DS3231_ALARM_A1_A2  = 0x03  /**< Both alarm interrupts enabled */
} ds3231_alarms_t;

/**
 * @brief Alarm flags which sets by the device when the time matches the alarm
 */
typedef enum {
    DS3231_ALARM_NO_INTERR              = 0x00, /**< No alarm has fired */
    DS3231_ALARM1_FLAG_INTERR           = 0x01, /**< Alarm 1 has fired */
    DS3231_ALARM2_FLAG_INTERR           = 0x02, /**< Alarm 2 has fired */
    DS3231_ALARM1_ALARM2_FLAGS_INTERR   = 0x03  /**< Both alarms have fired */
} ds3231_alarm_flags_t;

/**
 * @brief Match mode of alarm 1
 */
typedef enum {
    DS3231_ALARM1_INTERR_PER_SEC          = 0x0F, /**< Alarm once per second */
    DS3231_ALARM1_INTERR_MATCH_SEC        = 0x0E, /**< Alarm when seconds match */
    DS3231_ALARM1_INTERR_MATCH_MINSEC     = 0x0C, /**< Alarm when minutes and seconds match */
    DS3231_ALARM1_INTERR_MATCH_HOURMINSEC = 0x08, /**< Alarm when hours, minutes, and seconds match */
    DS3231_ALARM1_INTERR_HOURMINSECDAY    = 0x10, /**< Alarm when day of the week, hours, minutes, and seconds match */
    DS3231_ALARM1_INTERR_HOURMINSECDATE   = 0x00  /**< Alarm when date, hours, minutes, and seconds match */
} ds3231_alarm1_match_t;

/**
 * @brief Match mode of alarm 2
 */
typedef enum {
    DS3231_ALARM2_INTERR_PER_MIN           = 0x07, /**< Alarm once per minute */
    DS3231_ALARM2_INTERR_MATCH_MIN         = 0x06, /**< Alarm when minutes match */
    DS3231_ALARM2_INTERR_MATCH_HOURMIN     = 0x04, /**< Alarm when hours and minutes match */
    DS3231_ALARM2_INTERR_MATCH_HOURMINDATE = 0x00, /**< Alarm when date, hours, and minutes match */
    DS3231_ALARM2_INTERR_HOURMINDAY        = 0x10  /**< Alarm when day of the week, hours, and minutes match */
} ds3231_alarm2_match_t;

/**
 * @brief Handle of a DS3231 device
 */
typedef void *ds3231_handle_t;

/**
 * @brief Device configuration
 * 
 * @note Fields left at 0 use the default values.
 */
typedef struct {
    uint32_t i2c_speed;  /**< I2C bus clock speed in Hz, up to 400 kHz. 0 means 400 kHz */
    int timeout_ms;      /**< Timeout of each I2C transaction in ms. 0 means DS3231_TIMEOUT_MS (50 ms) */
    uint32_t lock_timeout_ms; /**< Timeout of taking the internal mutex in ms. 0 means 20 * timeout_ms */
} ds3231_config_t;

/**
 * @brief Default device configuration
 */
#define DS3231_DEFAULT_CONFIG() {           \
    .i2c_speed = DS3231_I2C_SPEED_MAX,      \
    .timeout_ms = DS3231_TIMEOUT_MS,        \
    .lock_timeout_ms = 0,                   \
}

/**
 * @brief Initialize device handle
 * @param[in] i2c_bus I2C bus handle
 * @param[in] cfg Device configuration. Use DS3231_DEFAULT_CONFIG() for default values
 * @param[out] ds3231_handle Device handle
 * @return ESP_OK on success
 */
esp_err_t ds3231_create(i2c_master_bus_handle_t i2c_bus, ds3231_config_t *cfg, ds3231_handle_t *ds3231_handle);

/**
 * @brief Free device handle
 * 
 * @param[in] ds3231_handle Device handle
 */
void ds3231_delete(ds3231_handle_t ds3231_handle);

/**
 * @brief Check validity of the time module saved
 * 
 * @warning The result is reliable only when battery is installed
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] time_valid True if time is valid, false if not
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_get_time_valid(ds3231_handle_t ds3231_handle, bool *time_valid);

/**
 * @brief Check whether the oscillator is enabled when running on battery or not
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] enabled True if the oscillator is running on battery, false if it stops
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_osc_battery_get_status(ds3231_handle_t ds3231_handle, bool *enabled);

/**
 * @brief Enable or disable the oscillator when running on battery
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] enabled True to keep the oscillator running on battery, false to stop
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_osc_battery_set_status(ds3231_handle_t ds3231_handle, bool enabled);

/**
 * @brief Get the current time format
 *
 * @param[in] ds3231_handle Device handle
 * @param[out] timeformat Format of time
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_get_time_format(ds3231_handle_t ds3231_handle, ds3231_time_format_t *timeformat);

/**
 * @brief Set current date time
 * 
 * @note Only years 2000-2099 are supported. The tm_yday and tm_isdst fields
 *       of the tm structure are ignored
 * 
 * @warning The time format of the device is set by this function.
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] timeinfo Date and time to set. Uses tm_sec, tm_min, tm_hour,
 *                     tm_mday, tm_mon, tm_year and tm_wday.
 * 
 * @param[in] format Format in which the time is stored in the device
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_set_time(ds3231_handle_t ds3231_handle, struct tm *timeinfo, ds3231_time_format_t format);

/**
 * @brief Get the current date and time. 
 * 
 * @note The tm_isdst field is always sets to 0
 * 
 * @note This function doesn't check whether the time is valid. Use ds3231_get_time_valid() for it
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] timeinfo Date and time read from the device. Uses tm_sec, tm_min, tm_hour,
 *                      tm_mday, tm_mon, tm_year and tm_wday, tm_yday, tm_isdst
 * @param[out] format Format in which the time is stored in the device. May be NULL
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_get_time(ds3231_handle_t ds3231_handle, struct tm *timeinfo, ds3231_time_format_t *format);

/**
 * @brief Read temperature from the chip
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] temp Temperature, Celsius
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_get_temperature(ds3231_handle_t ds3231_handle, float *temp);

/**
 * @brief Get the aging offset
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] age Aging offset
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_get_aging(ds3231_handle_t ds3231_handle, int8_t *age);

/**
 * @brief Set the aging offset
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] age Aging offset in range -128..127
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_set_aging(ds3231_handle_t ds3231_handle, int8_t age);

/**
 * @brief Set square wave frequency
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] freq Frequency to set
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_set_freq(ds3231_handle_t ds3231_handle, ds3231_squarewave_freq_t freq);

/**
 * @brief Get square wave frequency
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] freq Frequency read from the device
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_get_freq(ds3231_handle_t ds3231_handle, ds3231_squarewave_freq_t *freq);

/**
 * @brief Enable generating of the square wave
 * 
 * @note Set the square wave frequency with the ds3231_squarewave_set_freq() function first.
 *       Otherwise, the value currently stored in the device will be used.
 * 
 * @warning Enabling the square wave, you automatically disable alarm interrupts
 *  
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_enable(ds3231_handle_t ds3231_handle);

/**
 * @brief Disable generating of the square wave
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_disable(ds3231_handle_t ds3231_handle);

/**
 * @brief Check whether the square wave output is enabled
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] enabled True if square wave generation is enabled,
 *                     false if the INT/SQW pin is used as the alarm interrupt output
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_get_status(ds3231_handle_t ds3231_handle, bool *enabled);

/**
 * @brief Allow the device to run the square wave when powered from the battery
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_battery_enable(ds3231_handle_t ds3231_handle);

/**
 * @brief Disallow the device to run the square wave when powered from the battery
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_battery_disable(ds3231_handle_t ds3231_handle);

/**
 * @brief Check whether square wave is enabled when running on battery or not
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] enabled True if square wave is enabled when running on battery, false if not
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_battery_get_status(ds3231_handle_t ds3231_handle, bool *enabled);

/**
 * @brief Enable 32 kHz output
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_32khz_enable(ds3231_handle_t ds3231_handle);

/**
 * @brief Disable 32 kHz output
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_32khz_disable(ds3231_handle_t ds3231_handle);

/**
 * @brief Check whether the 32 kHz output is enabled or not
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] enabled True if 32 kHz output is enabled, false if not
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_squarewave_32khz_get_status(ds3231_handle_t ds3231_handle, bool *enabled);

/**
 * @brief Get which alarm interrupts are enabled
 * 
 * @note 
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] interr Get the enabled alarm interrupt
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm_interr_get_status(ds3231_handle_t ds3231_handle, ds3231_alarms_t *interr);

/**
 * @brief Enable interrupts for alarm 1
 * 
 * @note You must turn off the square wave output with ds3231_squarewave_disable() 
 *       before using alarm interrupts
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm1_interr_enable(ds3231_handle_t ds3231_handle);

/**
 * @brief Disable interrupts for alarm 1
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm1_interr_disable(ds3231_handle_t ds3231_handle);

/**
 * @brief Read alarm 1 config (match mode and alarm time)
 * 
 * @note Only fields relevant to the returned match mode are valid
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] interr Alarm match mode
 * @param[out] timeinfo the tm structure for time
 * @param[out] format Format in which the alarm hour is stored in the device. May be NULL
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm1_get_time(ds3231_handle_t ds3231_handle, ds3231_alarm1_match_t *interr, struct tm *timeinfo, ds3231_time_format_t *format);

/**
 * @brief Set the time of interrupt
 * 
 * @note In the structure tm you can fill the necessarry values only
 * 
 * @warning The formt must match the current time format (see ds3231_get_time_format())
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] interr Necessary interrupt matches
 * @param[in] timeinfo the tm structure for time
 * @param[in] format Format in which the alarm hour is stored in the device
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm1_set_time(ds3231_handle_t ds3231_handle, ds3231_alarm1_match_t interr, struct tm *timeinfo, ds3231_time_format_t format);

/**
 * @brief Read alarm 2 config (match mode and alarm time)
 * 
 * @note Only fields relevant to the returned match mode are valid
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] interr Alarm match mode
 * @param[out] timeinfo the tm structure for time
 * @param[out] format Format in which the alarm hour is stored in the device. May be NULL
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm2_get_time(ds3231_handle_t ds3231_handle, ds3231_alarm2_match_t *interr, struct tm *timeinfo, ds3231_time_format_t *format);

/**
 * @brief Set the time of interrupt
 * 
 * @note In the structure tm you can fill the necessarry values only
 * 
 * @warning The formt must match the current time format (see ds3231_get_time_format())
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] interr Necessary interrupt matches
 * @param[in] timeinfo the tm structure for time
 * @param[in] format Format in which the alarm hour is stored in the device
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm2_set_time(ds3231_handle_t ds3231_handle, ds3231_alarm2_match_t interr, struct tm *timeinfo, ds3231_time_format_t format);

/**
 * @brief Enable interrupts for alarm 2
 * 
 * @note You must turn off the square wave output with ds3231_squarewave_disable() 
 *       before using alarm interrupts
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm2_interr_enable(ds3231_handle_t ds3231_handle);

/**
 * @brief Disable interrupts for alarm 2
 * 
 * @param[in] ds3231_handle Device handle
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm2_interr_disable(ds3231_handle_t ds3231_handle);

/**
 * @brief Get the flags of which alarm was triggered
 * 
 * @param[in] ds3231_handle Device handle
 * @param[out] interr Flags of the alarms that have fired
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm_get_flags(ds3231_handle_t ds3231_handle, ds3231_alarm_flags_t *interr);

/**
 * @brief Clear interrupt flags
 * 
 * @param[in] ds3231_handle Device handle
 * @param[in] interr Flags to clear
 * 
 * @return ESP_OK on success
 */
esp_err_t ds3231_alarm_clear_flags(ds3231_handle_t ds3231_handle, ds3231_alarm_flags_t interr);

#ifdef __cplusplus
}
#endif
