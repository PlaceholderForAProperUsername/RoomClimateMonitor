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
     */
    template <DisplayTypeConcept DisplayType>
    void draw_thermometer(DisplayType& display);


    template <DisplayTypeConcept DisplayType>
    void display_init(DisplayType& display) {
        // clear screen
        std::uint16_t color_black {0};
        display.fill_screen_16bit(color_black);

        draw_thermometer(display);
    }

    template <DisplayTypeConcept DisplayType>
    void draw_thermometer(DisplayType& display) {
        auto outline_color = DisplayType::convert_rgb_to_rgb565(graphics::thermometer::outline::color::red, graphics::thermometer::outline::color::green, graphics::thermometer::outline::color::blue);
        display.draw_monocolor_16bit(graphics::thermometer::outline::start_x, graphics::thermometer::outline::start_y, graphics::thermometer::outline::width, graphics::thermometer::outline::height, graphics::thermometer::outline::graphics, outline_color);
        auto filling_color = DisplayType::convert_rgb_to_rgb565(graphics::thermometer::filling_bottom::color::red, graphics::thermometer::filling_bottom::color::green, graphics::thermometer::filling_bottom::color::blue);
        display.draw_monocolor_16bit(graphics::thermometer::filling_bottom::start_x, graphics::thermometer::filling_bottom::start_y, graphics::thermometer::filling_bottom::width, graphics::thermometer::filling_bottom::height, graphics::thermometer::filling_bottom::graphics, filling_color);
        auto background_filling_color = DisplayType::convert_rgb_to_rgb565(graphics::thermometer::background_filling_bottom::color::red, graphics::thermometer::background_filling_bottom::color::green, graphics::thermometer::background_filling_bottom::color::blue);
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

    /** @} */
}

#endif // ROOMCLIMATEMONITOR_APP_TPP
