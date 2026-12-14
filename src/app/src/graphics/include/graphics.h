/**
* @file graphics.h
 * @brief The graphical elements of the application.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 11.12.2026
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

#ifndef ROOMCLIMATEMONITOR_GRAPHICS_H
#define ROOMCLIMATEMONITOR_GRAPHICS_H

#include <array>
#include <cstdint>

namespace graphics {
    /**
     * @addtogroup graphics
     * @{
     */

    /**
     * @brief Contains graphics data for thermometer display.
     */
    namespace thermometer {
        /**
         * @brief Contains graphics data for thermometer outline with marks.
         */
        namespace outline {
            namespace color {
                constexpr std::uint8_t red {0xFFU};
                constexpr std::uint8_t green {0xFFU};
                constexpr std::uint8_t blue {0xFFU};
            }
            constexpr std::uint16_t start_x {11U};
            constexpr std::uint16_t start_y {135U};
            constexpr std::uint16_t width {70U};
            constexpr std::uint16_t height {95U};
            extern const std::array<std::uint8_t, 855> graphics;
        }

        /**
         * @brief Contains graphics data for thermometer background filling bottom.
         */
        namespace background_filling_bottom {
            namespace color {
                constexpr std::uint8_t red {0x1EU};
                constexpr std::uint8_t green {0x30U};
                constexpr std::uint8_t blue {0x3EU};
            }
            constexpr std::uint16_t start_x {36U};
            constexpr std::uint16_t start_y {207U};
            constexpr std::uint16_t width {21U};
            constexpr std::uint16_t height {21U};
            extern const std::array<std::uint8_t, 63> graphics;
        }

        /**
         * @brief Contains graphics data for the red thermometer bulb filling.
         */
        namespace filling_bottom {
            namespace color {
                constexpr std::uint8_t red {0xF2U};
                constexpr std::uint8_t green {0x52U};
                constexpr std::uint8_t blue {0x4DU};
            }
            constexpr std::uint16_t start_x {38U};
            constexpr std::uint16_t start_y {207U};
            constexpr std::uint16_t width {17U};
            constexpr std::uint16_t height {19U};
            extern const std::array<std::uint8_t, 57> graphics;
        }
    }
    /**@}*/
}

#endif //ROOMCLIMATEMONITOR_GRAPHICS_H
