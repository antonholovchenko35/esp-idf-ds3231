# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [1.0.0] - 2026-12-05

### Added
- Device configuration `ds3231_config_t` and `DS3231_DEFAULT_CONFIG()` macros for default device configuration. Fields lefts at 0 use the default values.
- Configurable I2C bus speed up to 400 kHz.
- Status getters: `ds3231_squarewave_32khz_get_status()`, `ds3231_squarewave_battery_get_status()`, `ds3231_squarewave_get_status()`.
- `timeout_ms` and `lock_timeout_ms` in `ds3231_config_t`: i2c transaction timeout and internal mutex timeout are configurable now. 0 means `DS3231_TIMEOUT_MS` (50 ms) for `timeout_ms` and 20 * `timeout_ms` for `lock_timeout_ms`.

### Changed
- **BREAKING:** `ds3231_create()` takes the pointer on `ds3231_config_t` as an argument now.
- **BREAKING:** `DS3231_I2C_CLK_SPEED` is replaced by `DS3231_I2C_SPEED_MAX`.
- **BREAKING:** The default I2C speed is 400 kHz instead of 100 kHz.
- **BREAKING:** `ds3231_set_time()`, `ds3231_alarm1_set_time()`, and `ds3231_alarm2_set_time()` take a pointer to `struct tm` instead of the structure itself.
- The default mutex timeout is 20 * `timeout_ms` instead of fixed `DS3231_LOCK_TIMEOUT_MS`. With default `timeout_ms` it is still 1000 ms.

### Fixed
- `ds3231_set_time()` returns `ESP_ERR_INVALID_ARG` if `tm_year` is outside 2000-2099 or `tm_mday` doesn't exist in the given month.
- `ds3231_alarm1_set_time()` and `ds3231_alarm2_set_time()` returns `ESP_ERR_INVALID_ARG` if a field used by match mode is out of range.

## [0.6.1] - 2026-11-22

### Added
- API reference generated with Doxygen: https://antonholovchenko35.github.io/esp-idf-ds3231/
- Doxygen comments for all enums in `ds3231.h`

## [0.6.0] - 2026-11-20

### Added
- Thread safety: the driver can be called from multiple FreeRTOS tasks without extra locking in the application.
- `DS3231_LOCK_TIMEOUT_MS`. Functions that perform a read-modify-write operations return `ESP_ERR_TIMEOUT` if the internal mutex cannot be taken in this time.

## [0.5.0] - 2026-11-11

### Added
- `ds3231_get_time()` fills `tm_yday` now (day of the year, 0..365).
- `ds3231_get_time()` fills `tm_isdst` now. It's always set to 0, because the driver treats
  the time stored in the RTC as UTC.

## [0.4.0] - 2026-10-26

### Added
- Alarm 1 and alarm 2 support: `ds3231_alarm1_set_time()`, `ds3231_alarm1_get_time()`,
  `ds3231_alarm2_set_time()`, `ds3231_alarm2_get_time()` with all match modes from the datasheet.
- Alarm interrupts: `ds3231_alarm1_interr_enable()`, `ds3231_alarm1_interr_disable()`,
  `ds3231_alarm2_interr_enable()`, `ds3231_alarm2_interr_disable()`, `ds3231_alarm_interr_get_status()`.
- Alarm flags: `ds3231_alarm_get_flags()`, `ds3231_alarm_clear_flags()`.
- Range checks for all `struct tm` fields in `ds3231_set_time()`.
- Missing NULL checks for output arguments.

### Changed
- **BREAKING:** `ds3231_set_time()` and `ds3231_get_time()` take `ds3231_time_format_t`
  instead of `bool *is_pm`. `tm_hour` is now always 0-23; AM/PM conversion is done by the driver.

### Fixed
- `ds3231_set_time()` and the 32 kHz output functions no longer clear alarm flags
  that are set while the status register is being updated.

## [0.3.0] - 2026-10-20

### Added
- Square wave output: `ds3231_squarewave_set_freq()`, `ds3231_squarewave_get_freq()`,
  `ds3231_squarewave_enable()`, `ds3231_squarewave_disable()`.
- Square wave on battery: `ds3231_squarewave_battery_enable()`, `ds3231_squarewave_battery_disable()`.
- 32 kHz output: `ds3231_squarewave_32khz_enable()`, `ds3231_squarewave_32khz_disable()`.

## [0.2.0] - 2026-10-19

### Added
- `ds3231_get_temperature()`.
- `ds3231_get_aging()` and `ds3231_set_aging()`.

## [0.1.1] - 2026-10-18

### Added
- README.
- GitHub Actions workflow that uploads the component to the ESP Component Registry on tag.

### Fixed
- NULL checks for arguments and range check for `tm_hour`.

## [0.1.0] - 2026-10-18

### Added
- First release: read and set time, 12/24-hour format, oscillator stop flag,
  oscillator control on battery.
- Examples `basic_12h` and `basic_24h`.

[Unreleased]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.6.1...v1.0.0
[0.6.1]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.6.0...v0.6.1
[0.6.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.5.0...v0.6.0
[0.5.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.4.0...v0.5.0
[0.4.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.3.0...v0.4.0
[0.3.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.1.1...v0.2.0
[0.1.1]: https://github.com/antonholovchenko35/esp-idf-ds3231/compare/v0.1.0...v0.1.1
[0.1.0]: https://github.com/antonholovchenko35/esp-idf-ds3231/releases/tag/v0.1.0
