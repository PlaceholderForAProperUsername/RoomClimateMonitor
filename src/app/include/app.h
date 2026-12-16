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
     * @brief Initialize the display.
     *
     * The display is initialized by drawing the base layout of the graphical elements of the application.
     */
    template <DisplayTypeConcept DisplayType>
    status::Status display_init(DisplayType& display);


    /** @} */
}

#include "../app.tpp"

#endif //ROOMCLIMATEMONITOR_APP_H
