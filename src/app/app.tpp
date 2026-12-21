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

    /**
     * @brief Helper function for @see display_init to draw the outline of the pressure graph.
     *
     * @tparam DisplayType The type of the display.
     * @param display The display object.
     */
    template <DisplayTypeConcept DisplayType>
    void _draw_pressure_graph(DisplayType& display);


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

        display.draw_monocolor_16bit(graphics::water_drop::outline::coordinates, graphics::water_drop::outline::graphics, graphics::water_drop::outline::color);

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
        return display.draw_monocolor_16bit(graphics::iaq::tvoc::coordinates, graphics::iaq::tvoc::graphics, std::to_underlying(tvoc_level_color));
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
        return display.draw_monocolor_16bit(graphics::iaq::co2::coordinates, graphics::iaq::co2::graphics, std::to_underlying(tvoc_level_color));
    }

    template <DisplayTypeConcept DisplayType>
    void _draw_thermometer(DisplayType& display) {
        auto outline_color = graphics::thermometer::outline::color;
        display.draw_monocolor_16bit(graphics::thermometer::outline::coordinates, graphics::thermometer::outline::graphics, outline_color);
        auto filling_color = graphics::thermometer::filling_bottom::color;
        display.draw_monocolor_16bit(graphics::thermometer::filling_bottom::coordinates, graphics::thermometer::filling_bottom::graphics, filling_color);
        auto background_filling_color = graphics::thermometer::background_filling_bottom::color;
        display.draw_monocolor_16bit(graphics::thermometer::background_filling_bottom::coordinates, graphics::thermometer::background_filling_bottom::graphics, background_filling_color);

        constexpr st7789::Coordinates tube {42U, 140U, 9U, 67U};
        display.draw_rectangle_16bit(tube, background_filling_color);
        constexpr st7789::Coordinates tube_top_bar {45U, 137U, 3U, 1U};
        display.draw_rectangle_16bit(tube_top_bar, background_filling_color);
        constexpr st7789::Coordinates tube_mid_bar {43U, 138U, 7U, 2U};
        display.draw_rectangle_16bit(tube_mid_bar, background_filling_color);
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
        display.draw_monocolor_16bit(graphics::pressure::graph::hour_separators::coordinates_first_separator, graphics::pressure::graph::hour_separators::graphics, graphics::pressure::graph::hour_separators::color);
        display.draw_monocolor_16bit(graphics::pressure::graph::hour_separators::coordinates_second_separator, graphics::pressure::graph::hour_separators::graphics, graphics::pressure::graph::hour_separators::color);
        display.draw_monocolor_16bit(graphics::pressure::graph::hour_separators::coordinates_third_separator, graphics::pressure::graph::hour_separators::graphics, graphics::pressure::graph::hour_separators::color);
        display.draw_monocolor_16bit(graphics::pressure::graph::hour_separators::coordinates_fourth_separator, graphics::pressure::graph::hour_separators::graphics, graphics::pressure::graph::hour_separators::color);
    }

    /** @} */
}

#endif // ROOMCLIMATEMONITOR_APP_TPP
