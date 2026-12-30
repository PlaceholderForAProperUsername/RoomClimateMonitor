/**
 * @file app.h
 * @brief The application to display the measurement data.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 09.12.2026
 *
 *
 * @copyright (C) 2026  Thorsten Hoffmeister
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef ROOMCLIMATEMONITOR_APP_H
#define ROOMCLIMATEMONITOR_APP_H

#include "status.h"
#include "st7789.h"

namespace app {
    /**
     * @addtogroup app
     * @{
     */

    /**
     * @brief Display type concept.
     *
     * @tparam DisplayType Display type.
     */
    template <typename DisplayType>
    concept DisplayTypeConcept = requires(DisplayType display, std::uint16_t coordinate, std::span<std::uint8_t> dummy_graphic, std::uint16_t color_16bit, std::uint8_t color_8bit) {
        { display.draw_pixel_16bit(coordinate, coordinate, color_16bit) } -> std::same_as<status::Status>;
        { display.draw_rectangle_16bit(coordinate, coordinate, coordinate, coordinate, color_16bit)  } -> std::same_as<status::Status>;
        { display.draw_monocolor_16bit(coordinate, coordinate, coordinate, coordinate, dummy_graphic, color_16bit) } -> std::same_as<status::Status>;
        { display.draw_bicolor_16bit(coordinate, coordinate, coordinate, coordinate, dummy_graphic, color_16bit, color_16bit) } -> std::same_as<status::Status>;
        { display.fill_screen_16bit(color_16bit) } -> std::same_as<status::Status>;
        { DisplayType::convert_rgb_to_rgb565(color_8bit, color_8bit, color_8bit) } -> std::same_as<std::uint16_t>;
        { display.get_dimensions() } -> std::same_as<std::pair<std::uint16_t, std::uint16_t>>;
    };

    /**
     * @brief The Weekday enum.
     *
     * Starting from Sunday to be in line with the RTC of the RP2040.
     */
    enum class Weekday : size_t {
        Sunday = 0,
        Monday = 1,
        Tuesday = 2,
        Wednesday = 3,
        Thursday = 4,
        Friday = 5,
        Saturday = 6,
        number_of_weekdays
    };

    enum class Month : size_t {
        January = 0,
        February = 1,
        March = 2,
        April = 3,
        May = 4,
        June = 5,
        July = 6,
        August = 7,
        September = 8,
        October = 9,
        November = 10,
        December = 11,
        number_of_months
    };

    /**
     * @brief Initialize the display.
     *
     * The display is initialized by drawing the base layout of the graphical elements of the application.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @return status::Status The status code.
     * @retval status::Status::OK The display was initialized successfully.
     * @retval status::Status::ERROR_PARAM An invalid parameter was used.
     * @retval Other error codes may be propagated from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_init(DisplayType& display);

    /**
     * @brief Shows the TVOC (total volatile organic compounds) level on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param tvoc_ppb The TVOC level in parts per billion.
     * @return status::Status The status code.
     * @retval status::Status::OK The display was initialized successfully.
     * @retval status::Status::ERROR_PARAM An invalid parameter was used.
     * @retval Other error codes may be propagated from draw_monocolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_tvoc(DisplayType& display, std::uint16_t tvoc_ppb);

    /**
     * @brief Shows the eCO2 (equivalent carbon dioxide) level on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param co2_ppm The CO2 level in parts per million.
     * @return status::Status The status code.
     * @retval status::Status::OK The display was initialized successfully.
     * @retval status::Status::ERROR_PARAM An invalid parameter was used.
     * @retval Other error codes may be propagated from draw_monocolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_co2(DisplayType& display, std::uint16_t co2_ppm);

    /**
     * @brief Shows the day on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param day The day as an integer (1-31).
     * @return status::Status The status code.
     * @retval status::Status::OK The day was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid day was specified.
     * @retval Other error codes may be propagated from draw_bicolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_day(DisplayType& display, std::uint8_t day);

    /**
     * @brief Shows the weekday on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param weekday The weekday to display.
     * @return status::Status The status code.
     * @retval status::Status::OK The weekday was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid weekday was specified.
     * @retval Other error codes may be propagated from draw_bicolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_weekday(DisplayType& display, Weekday weekday);

    /**
     * @brief Shows the month on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param month The month to display.
     * @return status::Status The status code.
     * @retval status::Status::OK The month was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid month was specified.
     * @retval Other error codes may be propagated from draw_bicolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_month(DisplayType& display, Month month);

    /**
     * @brief Shows the year on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param year The year to display.
     * @return status::Status The status code.
     * @retval status::Status::OK The year was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid year was specified.
     * @retval Other error codes may be propagated from draw_bicolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_year(DisplayType& display, std::uint16_t year);

    /**
     * @brief Shows the humidity on the display.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param humidity_percent The humidity in percent to display.
     * @return status::Status The status code.
     * @retval status::Status::OK The humidity was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid humidity percent was specified. Valid values are 0-100.
     * @retval status::Status::ERROR_GENERIC An error occurred while drawing the digits of the humidity value.
     * @retval Other error codes may be propagated from draw_monocolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_humidity(DisplayType& display, std::uint8_t humidity_percent);

    /**
     * @brief Shows the temperature value and adjust the thermometer.
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param temperature_celsius The temperature in °C in integer format. The temperature value is in the format IIFF, with I = integer part and F = fractional part
     * @return status::Status The status code
     * @retval status::Status::OK The temperature was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid temperature value was specified.
     * @retval Other error codes may be propagated from draw_bicolor_16bit and draw_rectangle_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_temperature(DisplayType& display, std::int32_t temperature_celsius);

    /**
     *
     * @tparam DisplayType The type of display to use.
     * @param display The display to use.
     * @param pressure_hpa The atmospheric pressure in hPa.
     * @return status::Status The status code
     * @retval status::Status::OK The pressure was displayed successfully.
     * @retval status::Status::ERROR_PARAM An invalid pressure value was specified.
     * @retval Other error codes may be propagated from draw_bicolor_16bit and draw_rectangle_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_pressure(DisplayType& display, std::uint32_t pressure_hpa);

    /** @} */
}

#include "../app.tpp"

#endif //ROOMCLIMATEMONITOR_APP_H
