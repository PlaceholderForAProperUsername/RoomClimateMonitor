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

#include <array>

#include "app.h"
#include "graphics.h"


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

        display.draw_monocolor_16bit(graphics::water_drop::outline::x, graphics::water_drop::outline::y, graphics::water_drop::outline::width, graphics::water_drop::outline::height, graphics::water_drop::outline::graphics, graphics::water_drop::outline::color);

        display_co2(display, 400);
        display_tvoc(display, 0);
        return status::Status::OK;
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_tvoc(DisplayType& display, std::uint16_t tvoc_ppb) {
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
        return display.draw_monocolor_16bit(graphics::iaq::tvoc::x, graphics::iaq::tvoc::y, graphics::iaq::tvoc::width, graphics::iaq::tvoc::height, graphics::iaq::tvoc::graphics, std::to_underlying(tvoc_level_color));
    }

    template <DisplayTypeConcept DisplayType>
    status::Status display_co2(DisplayType& display, std::uint16_t co2_ppm) {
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
        return display.draw_monocolor_16bit(graphics::iaq::co2::x, graphics::iaq::co2::y, graphics::iaq::co2::width, graphics::iaq::co2::height, graphics::iaq::co2::graphics, std::to_underlying(tvoc_level_color));
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_thermometer(DisplayType& display) {
        auto outline_color = graphics::thermometer::outline::color;
        display.draw_monocolor_16bit(graphics::thermometer::outline::start_x, graphics::thermometer::outline::start_y, graphics::thermometer::outline::width, graphics::thermometer::outline::height, graphics::thermometer::outline::graphics, outline_color);
        auto filling_color = graphics::thermometer::filling_bottom::color;
        display.draw_monocolor_16bit(graphics::thermometer::filling_bottom::start_x, graphics::thermometer::filling_bottom::start_y, graphics::thermometer::filling_bottom::width, graphics::thermometer::filling_bottom::height, graphics::thermometer::filling_bottom::graphics, filling_color);
        auto background_filling_color = graphics::thermometer::background_filling_bottom::color;
        display.draw_monocolor_16bit(graphics::thermometer::background_filling_bottom::start_x, graphics::thermometer::background_filling_bottom::start_y, graphics::thermometer::background_filling_bottom::width, graphics::thermometer::background_filling_bottom::height, graphics::thermometer::background_filling_bottom::graphics, background_filling_color);
        constexpr std::uint16_t tube_offset_x {42U};
        constexpr std::uint16_t tube_offset_y {140U};
        constexpr std::uint16_t tube_width {9U};
        constexpr std::uint16_t tube_height {67U};
        display.draw_rectangle_16bit(tube_offset_x, tube_offset_y, tube_width, tube_height, background_filling_color);
        constexpr std::uint16_t tube_top_bar_offset_x {45U};
        constexpr std::uint16_t tube_top_bar_offset_y {137U};
        constexpr std::uint16_t tube_top_bar_width {3U};
        constexpr std::uint16_t tube_top_bar_height {1U};
        display.draw_rectangle_16bit(tube_top_bar_offset_x, tube_top_bar_offset_y, tube_top_bar_width, tube_top_bar_height, background_filling_color);
        constexpr std::uint16_t tube_mid_bar_offset_x {43U};
        constexpr std::uint16_t tube_mid_bar_offset_y {138U};
        constexpr std::uint16_t tube_mid_bar_width {7U};
        constexpr std::uint16_t tube_mid_bar_height {2U};
        display.draw_rectangle_16bit(tube_mid_bar_offset_x, tube_mid_bar_offset_y, tube_mid_bar_width, tube_mid_bar_height, background_filling_color);
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_frame(DisplayType& display) {
        constexpr std::uint16_t frame_thickness {2U};
        constexpr size_t number_of_lines {12U};
        // the order of the coordinates is horizontal lines first, top to bottom, than vertical lines left to right.
        std::array<std::uint16_t, number_of_lines> x_coordinates {0, 0, 82, 0, 91, 0, 0, 40, 80, 89, 140, 238};
        std::array<std::uint16_t, number_of_lines> y_coordinates {0, 59, 79, 99, 165, 238, 0, 61, 61, 101, 101, 0};
        std::array<std::uint16_t, number_of_lines> width {240, 240, 156, 240, 49, 240, frame_thickness, frame_thickness, frame_thickness, frame_thickness, frame_thickness, frame_thickness};
        std::array<std::uint16_t, number_of_lines> height {frame_thickness, frame_thickness, frame_thickness, frame_thickness, frame_thickness, frame_thickness, 240, 38, 38, 137, 137, 240};
        for (size_t i {0}; i < number_of_lines; ++i) {
            constexpr std::uint16_t frame_color {0xFFFF};
            display.draw_rectangle_16bit(x_coordinates[i], y_coordinates[i], width[i], height[i], frame_color);
        }
    }



    /** @} */
}

#endif // ROOMCLIMATEMONITOR_APP_TPP
