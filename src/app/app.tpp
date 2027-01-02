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

#ifndef ROOMCLIMATEMONITOR_APP_TPP
#define ROOMCLIMATEMONITOR_APP_TPP

#include <algorithm>
#include <array>
#include <span>
#include <stdlib.h>

#include "app.h"
#include "graphics.h"
#include "rp2040/hardware/timer.h"

// Setting to true to immediately starting the update process of the history, if set to false, alarm1 needs to be manually started
static bool update_pressure_history {true};

extern "C" {
    inline void __attribute__((used)) TIMER_IRQ_1() {
        update_pressure_history = true;
        rp2040::hardware::timer::Timer::get_instance().clear_alarm<rp2040::hardware::timer::Alarms::alarm1>();
    }
}


namespace app {
    /**
     * @addtogroup app
     * @{
     */

    /**
     * @brief Helper function for @see display_init to draw the thermometer.
     *
     * @tparam DisplayType The type of the display.
     * @param display The display used to show the thermometer.
     */
    template <DisplayTypeConcept DisplayType>
    void _draw_thermometer(DisplayType& display);

    /**
     * @brief Helper function for @see display_init to draw the frame to visually separate the different elements.
     *
     * @tparam DisplayType The type of the display.
     * @param display The display used to show the thermometer.
     */
    template <DisplayTypeConcept DisplayType>
    void _draw_frame(DisplayType& display);

    /**
     * @brief Helper function for @see display_init to draw the outline of the pressure graph.
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     */
    template <DisplayTypeConcept DisplayType>
    void _draw_pressure_graph(DisplayType& display);

    /**
     * @brief Draws the basic layout of the calendar.
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     */
    template <DisplayTypeConcept DisplayType>
    void _draw_calendar(DisplayType& display);

    /**
     * @brief Draws the temperature value on the display.
     *
     * This function is called by @see display_temperature
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     * @param temperature_celsius The temperature in °C in integer format. The temperature value is in the format IIFF, with I = integer part and F = fractional part
     * @return status::Status The status code.
     * @retval status::Status::OK The temperature value was drawn successfully.
     * @retval Other error codes may be propagated from draw_rectangle_16bit and draw_bicolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status _draw_temperature_value(DisplayType& display, std::int32_t temperature_celsius);

    /**
     * @brief Updates the thermometer to display the temperature.
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     * @param temperature_celsius The temperature in °C in integer format. The temperature value is in the format IIFF, with I = integer part and F = fractional part
     * @return status::Status The status code.
     * @retval status::Status::OK The temperature value was drawn successfully.
     * @retval Other error codes may be propagated from draw_rectangle_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status _draw_thermometer_value(DisplayType& display, std::int32_t temperature_celsius);

    /**
     * @brief Draws the pressure value
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     * @param pressure_hpa The atmospheric pressure in hPa.
     * @return status::Status The status code
     * @retval status::Status::OK The pressure was displayed successfully.
     * @retval Other error codes may be propagated from draw_bicolor_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status _draw_pressure_value(DisplayType& display, std::uint32_t pressure_hpa);

    /**
     * @brief Draws the pressure difference on the graph
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     * @param pressure_hpa The atmospheric pressure in hPa.
     * @return status::Status The status code
     * @retval status::Status::OK The pressure difference was displayed successfully.
     * @retval Other error codes may be propagated from draw_rectangle_16bit from the underlying display driver.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status _draw_pressure_history(DisplayType& display, std::uint32_t pressure_hpa);


    template <DisplayTypeConcept DisplayType>
    status::Status display_init(DisplayType& display) {
        if (display.get_dimensions().first < 240 && display.get_dimensions().second < 240) {
            return status::Status::ERROR_PARAM;
        }
        // clear screen
        std::uint16_t color_black {0};
        display.fill_screen_16bit(color_black);

        _draw_frame(display);
        _draw_thermometer(display);
        _draw_pressure_graph(display);
        _draw_calendar(display);

        if (auto status_code = display.draw_monocolor_16bit(graphics::humidity::water_drop::outline::coordinates, graphics::humidity::water_drop::outline::graphics, graphics::humidity::water_drop::outline::color); status_code != status::Status::OK) {
            return status_code;
        }
        if (auto status_code = display.draw_monocolor_16bit(graphics::pressure::value::unit::coordinates, graphics::pressure::value::unit::graphics, graphics::pressure::value::unit::color); status_code != status::Status::OK) {
            return status_code;
        }
        if (auto status_code = display.draw_monocolor_16bit(graphics::temperature::value::unit::coordinates, graphics::temperature::value::unit::graphics, graphics::temperature::value::unit::color); status_code != status::Status::OK) {
            return status_code;
        }
        if (auto status_code = display.draw_rectangle_16bit(graphics::temperature::value::decimal_dot::coordinates, graphics::temperature::value::decimal_dot::color); status_code != status::Status::OK) {
            return status_code;
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_tvoc(DisplayType& display, const std::uint16_t tvoc_ppb) {
        if (display.get_dimensions().first < 240 && display.get_dimensions().second < 240) {
            return status::Status::ERROR_PARAM;
        }
        graphics::iaq::IaqLevel tvoc_level_color {};
        if (tvoc_ppb < 65) {
            tvoc_level_color = graphics::iaq::IaqLevel::excellent;
        } else if (tvoc_ppb < 220) {
            tvoc_level_color = graphics::iaq::IaqLevel::good;
        } else if (tvoc_ppb < 650) {
            tvoc_level_color = graphics::iaq::IaqLevel::moderate;
        } else if (tvoc_ppb < 2200) {
            tvoc_level_color = graphics::iaq::IaqLevel::poor;
        } else {
            tvoc_level_color = graphics::iaq::IaqLevel::very_poor;
        }
        return display.draw_monocolor_16bit(graphics::iaq::tvoc::coordinates, graphics::iaq::tvoc::graphics, std::to_underlying(tvoc_level_color));
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_co2(DisplayType& display, const std::uint16_t co2_ppm) {
        if (display.get_dimensions().first < 240 && display.get_dimensions().second < 240) {
            return status::Status::ERROR_PARAM;
        }
        graphics::iaq::IaqLevel tvoc_level_color {};
        if (co2_ppm < 600) {
            tvoc_level_color = graphics::iaq::IaqLevel::excellent;
        } else if (co2_ppm < 1000) {
            tvoc_level_color = graphics::iaq::IaqLevel::good;
        } else if (co2_ppm < 1500) {
            tvoc_level_color = graphics::iaq::IaqLevel::moderate;
        } else if (co2_ppm < 2000) {
            tvoc_level_color = graphics::iaq::IaqLevel::poor;
        } else {
            tvoc_level_color = graphics::iaq::IaqLevel::very_poor;
        }
        return display.draw_monocolor_16bit(graphics::iaq::co2::coordinates, graphics::iaq::co2::graphics, std::to_underlying(tvoc_level_color));
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_day(DisplayType& display, const std::uint8_t day) {
        if ((day < 1) || (day > 31)) {
            return status::Status::ERROR_PARAM;
        }

        const size_t tenth_digit {day / 10U};
        if (auto status_code = display.draw_bicolor_16bit(graphics::calendar::day::coordinates[std::to_underlying(graphics::calendar::day::DigitPosition::tenth)], graphics::calendar::digits_12::digits[tenth_digit], graphics::calendar::day::fg_color, graphics::calendar::day::bg_color); status_code != status::Status::OK) {
            return status_code;
        }

        const size_t ones_digit {day % 10U};
        if (auto status_code = display.draw_bicolor_16bit(graphics::calendar::day::coordinates[std::to_underlying(graphics::calendar::day::DigitPosition::ones)], graphics::calendar::digits_12::digits[ones_digit], graphics::calendar::day::fg_color, graphics::calendar::day::bg_color); status_code != status::Status::OK) {
            return status_code;
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_weekday(DisplayType& display, const Weekday weekday) {
        if (weekday >= Weekday::number_of_weekdays ) {
            return status::Status::ERROR_PARAM;
        }
        for (auto day {0U}; day < std::to_underlying(Weekday::number_of_weekdays); ++day) {
            std::uint16_t fg_color;
            std::uint16_t bg_color;
            if (day == std::to_underlying(weekday)) {
                fg_color = graphics::calendar::weekday::fg_color_active;
                bg_color = graphics::calendar::weekday::bg_color_active;
            } else {
                fg_color = graphics::calendar::weekday::fg_color_inactive;
                bg_color = graphics::calendar::weekday::bg_color_inactive;
            }
            if (auto status_code = display.draw_bicolor_16bit(graphics::calendar::weekday::coordinates[day], graphics::calendar::weekday::graphics[day], fg_color, bg_color); status_code != status::Status::OK) {
                return status_code;
            }
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_month(DisplayType& display, const Month month) {
        if (month >= Month::number_of_months ) {
            return status::Status::ERROR_PARAM;
        }

        for (auto m {0U}; m < std::to_underlying(Month::number_of_months); ++m) {
            std::uint16_t fg_color;
            std::uint16_t bg_color;
            if (m == std::to_underlying(month)) {
                fg_color = graphics::calendar::month::fg_color_active;
                bg_color = graphics::calendar::month::bg_color_active;
            } else {
                fg_color = graphics::calendar::month::fg_color_inactive;
                bg_color = graphics::calendar::month::bg_color_inactive;
            }
            if (auto status_code = display.draw_bicolor_16bit(graphics::calendar::month::coordinates[m], graphics::calendar::month::graphics[m], fg_color, bg_color); status_code != status::Status::OK) {
                return status_code;
            }
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_year(DisplayType& display, std::uint16_t year) {
        if (year < 2026 || year > 2100) { // this line was written in 2026, therefore an earlier year is not possible and a year later than 2100 is unrealistic
            return status::Status::ERROR_PARAM;
        }
        constexpr size_t num_digits {4U};
        size_t digit_divisor {1000U}; // used to get the current digit
        for (size_t digit_pos {0U}; digit_pos < num_digits; ++digit_pos) {
            const size_t digit = year / digit_divisor;
            year %= digit_divisor;
            digit_divisor /= 10U;
            if (auto status_code = display.draw_bicolor_16bit(graphics::calendar::year::coordinates[digit_pos], graphics::calendar::digits_12::digits[digit], graphics::calendar::year::fg_color, graphics::calendar::year::bg_color); status_code != status::Status::OK) {
                return status_code;
            }
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_humidity(DisplayType& display, std::uint8_t humidity_percent) {
        if (humidity_percent > 100) {
            return status::Status::ERROR_PARAM;
        }
        namespace water_drop_filling = graphics::humidity::water_drop::filling;
        const std::span<const std::uint8_t> graphics_span {water_drop_filling::graphics};
        const size_t fill_level {humidity_percent / 2U}; // every row in the graphic correspond to 2 percent, meaning 50% humidity equals to 25 rows of filling.
        const size_t empty_level {water_drop_filling::coordinates.height - fill_level};
        // first section of the graphics area is used to display the empty portion of the water drop and the rest is used to display the filled portion of the water drop. The separator idx is therefore equal to the number of elements in the first half
        const size_t separator_idx {empty_level * water_drop_filling::bytes_per_row};
        if (empty_level > 0) {
            auto graphics_empty = graphics_span.subspan(0, separator_idx );
            display.draw_monocolor_16bit(water_drop_filling::coordinates.x, water_drop_filling::coordinates.y, water_drop_filling::coordinates.width, empty_level, graphics_empty, water_drop_filling::empty_color);
        }
        const size_t num_elements_filled {water_drop_filling::graphics.size() - separator_idx};
        if (fill_level > 0) {
            auto graphics_filled = graphics_span.subspan(separator_idx, num_elements_filled); // separator idx is equal to the elements in the empty part
            display.draw_monocolor_16bit(water_drop_filling::coordinates.x, water_drop_filling::coordinates.y + empty_level, water_drop_filling::coordinates.width, fill_level, graphics_filled, water_drop_filling::filling_color);
        }

        bool non_zero_digit_encountered {false}; // used to check if the tenth digit should be drawn if the tenth digit is zero
        if (humidity_percent == 100) { // only draw hundreds digit if relevant, no leading zeros
            non_zero_digit_encountered = true;
            humidity_percent = 0; // no need to calculate the hundreds, as 100 is the only legitimate value in the hundreds and therefore the remaining digits are 0
            display.draw_monocolor_16bit(graphics::humidity::value::coordinates[0], graphics::humidity::digits_14::digits[1], graphics::humidity::value::color);
        }
        if (humidity_percent >= 10 || non_zero_digit_encountered) { // check so no leading zero is drawn
            const size_t digit {humidity_percent / 10U};
            humidity_percent -= (10U * digit); // RP2040 has no div/mod assembly instruction
            display.draw_monocolor_16bit(graphics::humidity::value::coordinates[1], graphics::humidity::digits_14::digits[digit], graphics::humidity::value::color);
        }
        if (humidity_percent >= 10) {
            return status::Status::ERROR_GENERIC; // humidity should be a single digit at this point
        }
        if (auto status_code = display.draw_monocolor_16bit(graphics::humidity::value::coordinates[2], graphics::humidity::digits_14::digits[humidity_percent], graphics::humidity::value::color); status_code != status::Status::OK) {
            return status_code;
        }
        if (auto status_code = display.draw_monocolor_16bit(graphics::humidity::unit::coordinates, graphics::humidity::unit::graphics, graphics::humidity::unit::color); status_code != status::Status::OK) {
            return status_code;
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_temperature(DisplayType& display, std::int32_t temperature_celsius) {
        // only double-digit temperatures can be displayed, given the format the temperature is expected in, the maximum value is 9999 (representing 99.99 °C) and the minimum value is -9999 (representing -99.99°C)
        if (temperature_celsius > 9999 || temperature_celsius < -9999) {
            return status::Status::ERROR_PARAM;
        }
        if (auto status_code = _draw_temperature_value(display, temperature_celsius); status_code != status::Status::OK) {
            return status_code;
        }
        if (auto status_code = _draw_thermometer_value(display, temperature_celsius); status_code != status::Status::OK) {
            return status_code;
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_pressure(DisplayType& display, std::uint32_t pressure_hpa) {
        if (pressure_hpa > 1'100 || pressure_hpa < 900) { // typical values with generous error margin
            return status::Status::ERROR_PARAM;
        }
        if (auto status_code = _draw_pressure_value(display, pressure_hpa); status_code != status::Status::OK) {
            return status_code;
        }
        if (auto status_code = _draw_pressure_history(display, pressure_hpa); status_code != status::Status::OK) {
            return status_code;
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_thermometer(DisplayType& display) {
        auto outline_color = graphics::temperature::thermometer::outline::color;
        display.draw_monocolor_16bit(graphics::temperature::thermometer::outline::coordinates, graphics::temperature::thermometer::outline::graphics, outline_color);
        auto filling_color = graphics::temperature::thermometer::filling_bottom::color;
        display.draw_monocolor_16bit(graphics::temperature::thermometer::filling_bottom::coordinates, graphics::temperature::thermometer::filling_bottom::graphics, filling_color);
        auto background_filling_color = graphics::temperature::thermometer::background_filling_bottom::color;
        display.draw_monocolor_16bit(graphics::temperature::thermometer::background_filling_bottom::coordinates, graphics::temperature::thermometer::background_filling_bottom::graphics, background_filling_color);

        display.draw_rectangle_16bit(graphics::temperature::thermometer::background_filling_tube::coordinates, background_filling_color);
        display.draw_monocolor_16bit(graphics::temperature::thermometer::background_filling_top::coordinates, graphics::temperature::thermometer::background_filling_top::graphics, background_filling_color);
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_frame(DisplayType& display) {
        constexpr std::uint16_t frame_thickness {2U};
        constexpr size_t number_of_lines {12U};
        // the order of the coordinates is horizontal lines first, top to bottom, than vertical lines left to right.
        constexpr std::array<st7789::Coordinates, number_of_lines> coordinates {
            st7789::Coordinates{0U, 0U, 240U, frame_thickness},
            st7789::Coordinates{0U, 59U, 240U, frame_thickness},
            st7789::Coordinates{82U, 79U, 156U, frame_thickness},
            st7789::Coordinates{0U, 99U, 240U, frame_thickness},
            st7789::Coordinates{91U, 165U, 49U, frame_thickness},
            st7789::Coordinates{0U, 238U, 240U, frame_thickness},
            st7789::Coordinates{0U, 0U, frame_thickness, 240U},
            st7789::Coordinates{40U, 61U, frame_thickness, 38U},
            st7789::Coordinates{80U, 61U, frame_thickness, 38U},
            st7789::Coordinates{89U, 101U, frame_thickness, 137U},
            st7789::Coordinates{140U, 101U, frame_thickness, 137U},
            st7789::Coordinates{238U, 0U, frame_thickness, 240U}
        };
        for (auto coordinate : coordinates) {
            constexpr std::uint16_t frame_color {0xFFFF};
            display.draw_rectangle_16bit(coordinate, frame_color);
        }
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_pressure_graph(DisplayType& display) {
        constexpr std::uint16_t graph_color {0xFFFFU};
        constexpr st7789::Coordinates axis_vertical {160U, 141U, 2U, 85U};
        display.draw_rectangle_16bit(axis_vertical, graph_color);
        constexpr st7789::Coordinates axis_horizontal {160U, 183U, 74U, 1U};
        display.draw_rectangle_16bit(axis_horizontal, graph_color);

        display.draw_monocolor_16bit(graphics::pressure::graph::pressure_markings::coordinates, graphics::pressure::graph::pressure_markings::graphics, graphics::pressure::graph::pressure_markings::color);
        display.draw_monocolor_16bit(graphics::pressure::graph::hpa::coordinates, graphics::pressure::graph::hpa::graphics, graphics::pressure::graph::hpa::color);
        display.draw_monocolor_16bit(graphics::pressure::graph::hours::coordinates, graphics::pressure::graph::hours::graphics, graphics::pressure::graph::hours::color);
        for (const auto coordinate : graphics::pressure::graph::hour_separators::coordinates) {
            display.draw_monocolor_16bit(coordinate, graphics::pressure::graph::hour_separators::graphics, graphics::pressure::graph::hour_separators::color);
        }
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_calendar(DisplayType& display) {
        constexpr std::uint16_t separator_color {0xFFFFU};
        constexpr std::uint16_t separator_thickness {1U};
        constexpr std::uint16_t separator_length {18U};
        constexpr std::array<std::uint16_t, 7> weekday_separator_x { 101U, 120U, 140U, 159U, 179U, 199U, 218U };
        for (const auto x : weekday_separator_x) {
            constexpr std::uint16_t weekday_separator_y {61U};
            display.draw_rectangle_16bit(x, weekday_separator_y, separator_thickness, separator_length, separator_color);
        }
        constexpr std::array<std::uint16_t, 12> month_separator_x { 113U, 123U, 134U, 144U, 155U, 165U, 176U, 186U, 196U, 207U, 217U, 228U };
        for (const auto x : month_separator_x) {
            constexpr std::uint16_t month_separator_y {81U};
            display.draw_rectangle_16bit(x, month_separator_y, separator_thickness, separator_length, separator_color);
        }

        for (auto i {0U}; i < graphics::calendar::weekday::number_of_weekdays; ++i) {
            display.draw_bicolor_16bit(graphics::calendar::weekday::coordinates[i], graphics::calendar::weekday::graphics[i], graphics::calendar::weekday::fg_color_inactive, graphics::calendar::weekday::bg_color_inactive);
        }
        for (auto i {0U}; i < graphics::calendar::month::number_of_months; ++i) {
            display.draw_bicolor_16bit(graphics::calendar::month::coordinates[i], graphics::calendar::month::graphics[i], graphics::calendar::month::fg_color_inactive, graphics::calendar::month::bg_color_inactive);
        }

        display_day(display, 01);
        display_year(display, 2026);
    }

    template <DisplayTypeConcept DisplayType>
    status::Status _draw_temperature_value(DisplayType& display, std::int32_t temperature_celsius) {
        temperature_celsius = temperature_celsius  / 10; // only 1 decimal fraction value will be displayed

        // draw minus sign if below 0 or clear the area
        if (temperature_celsius < 0) {
            if (auto status_code = display.draw_rectangle_16bit(graphics::temperature::value::minus_sign::coordinates, graphics::temperature::value::minus_sign::color); status_code != status::Status::OK) {
                return status_code;
            }
            temperature_celsius *= (-1); // further processing need the absolute value
        } else {
            if (auto status_code = display.draw_rectangle_16bit(graphics::temperature::value::minus_sign::coordinates, 0x0000); status_code != status::Status::OK) {
                return status_code;
            }
        }

        auto divisor {100};
        for (auto digit_num {0U}; digit_num < 3; ++digit_num) {
            const auto digit {temperature_celsius / divisor};
            temperature_celsius = temperature_celsius % divisor;
            divisor /= 10;
            if (auto status_code = display.draw_bicolor_16bit(graphics::temperature::value::digits::coordinates[digit_num], graphics::digits_20::digits[digit], graphics::digits_20::digit_color, graphics::digits_20::background_color); status_code != status::Status::OK) {
                return status_code;
            }
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status _draw_thermometer_value(DisplayType& display, std::int32_t temperature_celsius) {
        constexpr auto rows_per_celsius {2}; // one row of the thermometer equals 0.5 °C
        constexpr auto divisor {100};
        constexpr auto min_degree_celsius {1000}; // the thermometer only displays a minimum value of 10 °C, a room should not be cooler under normal circumstances.
        constexpr auto max_degree_celsius {4000}; // the thermometer only displays a maximum value of 40 °C.
        std::uint16_t fill_level {0U};
        if (temperature_celsius > max_degree_celsius) {
            temperature_celsius = max_degree_celsius;
        }
        if (temperature_celsius >= min_degree_celsius) {
            fill_level = ((temperature_celsius - min_degree_celsius) * rows_per_celsius) / divisor;
        }
        const std::uint16_t empty_height {static_cast<std::uint16_t>(graphics::temperature::thermometer::filling_tube::coordinates.height - fill_level)};
        const st7789::Coordinates empty_tube_coords {
            graphics::temperature::thermometer::filling_tube::coordinates.x,
            graphics::temperature::thermometer::filling_tube::coordinates.y,
            graphics::temperature::thermometer::filling_tube::coordinates.width,
            empty_height
        };
        if (auto status_code = display.draw_rectangle_16bit(empty_tube_coords, graphics::temperature::thermometer::filling_tube::bg_color); status_code != status::Status::OK) {
            return status_code;
        }
        const st7789::Coordinates filled_tube_coords {
            graphics::temperature::thermometer::filling_tube::coordinates.x,
            static_cast<std::uint16_t>(graphics::temperature::thermometer::filling_tube::coordinates.y + empty_height),
            graphics::temperature::thermometer::filling_tube::coordinates.width,
            fill_level
        };
        if (auto status_code = display.draw_rectangle_16bit(filled_tube_coords, graphics::temperature::thermometer::filling_tube::fg_color); status_code != status::Status::OK) {
            return status_code;
        }

        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status _draw_pressure_value(DisplayType& display, std::uint32_t pressure_hpa) {
        auto divisor {1000U};
        for (size_t digit_num {0U}; digit_num < graphics::pressure::value::digits::coordinates.size(); ++digit_num) {
            const auto digit {pressure_hpa / divisor};
            pressure_hpa = pressure_hpa % divisor;
            divisor /= 10;
            if (digit_num == 0 && digit == 0) {
                continue; // skip leading zero
            }
            if (auto status_code = display.draw_bicolor_16bit(graphics::pressure::value::digits::coordinates[digit_num], graphics::digits_20::digits[digit], graphics::digits_20::digit_color, graphics::digits_20::background_color); status_code != status::Status::OK) {
                return status_code;
            }
        }
        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status _draw_pressure_history(DisplayType& display, const std::uint32_t pressure_hpa) {
        static std::array<std::uint32_t, 25> pressure_per_hour {};
        if (update_pressure_history) {
            // the rp2040 has no div/mod hardware instructions, therefore the entries of the array are moved instead of using a circular buffer
            for (auto idx {pressure_per_hour.size() - 1}; idx > 0; --idx) {
                pressure_per_hour[idx] = pressure_per_hour[idx - 1];
            }
            pressure_per_hour[0] = pressure_hpa;

            update_pressure_history = false;
            constexpr std::uint32_t sec_per_hour {3'600U};
            rp2040::hardware::timer::Timer::get_instance().set_alarm_s_32<rp2040::hardware::timer::Alarms::alarm1>(sec_per_hour);
        }
        namespace press_blocks = graphics::pressure::graph::pressure_value_blocks;
        for (auto i {0U}; i < press_blocks::num_hours; ++i) {
            // check if history value exists
            if (pressure_per_hour[press_blocks::hours[i]] == 0) {
                continue;
            }
            const int pressure_difference {static_cast<int>(pressure_per_hour[press_blocks::hours[i]] - pressure_hpa)};
            // slight difference in handling the positive and negative differences makes it easier to handle them in separate loops
            for (auto press_diff {-6}; press_diff < 0; ++press_diff) {
                std::uint16_t color;
                if (pressure_difference <= press_diff) {
                    color = press_blocks::color_negative;
                } else {
                    color = press_blocks::color_background;
                }
                const auto y {press_blocks::y_zero + press_blocks::y_offset_first_marking + (std::abs(press_diff + 1) * press_blocks::y_offset_marking)};
                if (auto status_code = display.draw_rectangle_16bit(graphics::pressure::graph::pressure_value_blocks::x[i], y, press_blocks::width, press_blocks::height, color); status_code != status::Status::OK) {
                    return status_code;
                }
            }
            for (auto press_diff {1}; press_diff <= 6; ++press_diff) {
                std::uint16_t color;
                if (pressure_difference >= press_diff) {
                    color = press_blocks::color_positive;
                } else {
                    color = press_blocks::color_background;
                }
                const auto y {press_blocks::y_zero - press_blocks::y_offset_first_marking - ((press_diff - 1) * press_blocks::y_offset_marking) - press_blocks::height};
                if (auto status_code = display.draw_rectangle_16bit(graphics::pressure::graph::pressure_value_blocks::x[i], y, press_blocks::width, press_blocks::height, color); status_code != status::Status::OK) {
                    return status_code;
                }
            }
        }

        return status::Status::OK;
    }

    /** @} */
}

#endif // ROOMCLIMATEMONITOR_APP_TPP
