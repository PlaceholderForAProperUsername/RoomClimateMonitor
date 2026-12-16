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
            constexpr std::uint16_t color {0xFFFF};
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
            constexpr std::uint16_t color {0x8719};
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
            constexpr std::uint16_t color {0x89F2};
            constexpr std::uint16_t start_x {38U};
            constexpr std::uint16_t start_y {207U};
            constexpr std::uint16_t width {17U};
            constexpr std::uint16_t height {19U};
            extern const std::array<std::uint8_t, 57> graphics;
        }
    }

    /**
     * @brief Contains graphics data for the eCO2 symbol.
     */
    namespace co2 {
        constexpr std::uint8_t x {4};
        constexpr std::uint8_t y {63};
        constexpr std::uint8_t width {34};
        constexpr std::uint8_t height {34};
        constexpr std::array<std::uint8_t, 170> graphics {
            0b00000000, 0b00000111, 0b11111000, 0b00000000, 0b00000000, // row 0
            0b00000000, 0b00111111, 0b11111111, 0b00000000, 0b00000000, // row 1
            0b00000000, 0b11111100, 0b00001111, 0b11000000, 0b00000000, // row 2
            0b00000001, 0b11100000, 0b00000001, 0b11100000, 0b00000000, // row 3
            0b00000011, 0b10000000, 0b00000000, 0b01110000, 0b00000000, // row 4
            0b00000111, 0b00000000, 0b00000000, 0b00111000, 0b00000000, // row 5
            0b00001100, 0b00000000, 0b00000000, 0b00001100, 0b00000000, // row 6
            0b00011100, 0b00000000, 0b00000000, 0b00001110, 0b00000000, // row 7
            0b00111000, 0b00000000, 0b00000000, 0b00000111, 0b00000000, // row 8
            0b00110000, 0b00000000, 0b00000000, 0b00000011, 0b00000000, // row 9
            0b01110000, 0b00000000, 0b00000000, 0b00000011, 0b10000000, // row 10
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 11
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 12
            0b11100000, 0b00000111, 0b10011100, 0b00000001, 0b11000000, // row 13
            0b11000000, 0b00001000, 0b00100010, 0b00000000, 0b11000000, // row 14
            0b11000001, 0b11001000, 0b00100010, 0b00000000, 0b11000000, // row 15
            0b11000010, 0b00101000, 0b00100010, 0b00000000, 0b11000000, // row 16
            0b11000011, 0b11101000, 0b00100010, 0b11000000, 0b11000000, // row 17
            0b11000010, 0b00001000, 0b00100010, 0b00100000, 0b11000000, // row 18
            0b11000001, 0b11100111, 0b10011100, 0b01100000, 0b11000000, // row 19
            0b11100000, 0b00000000, 0b00000000, 0b10000001, 0b11000000, // row 20
            0b01100000, 0b00000000, 0b00000000, 0b11100001, 0b10000000, // row 21
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 22
            0b01110000, 0b00000000, 0b00000000, 0b00000011, 0b10000000, // row 23
            0b00110000, 0b00000000, 0b00000000, 0b00000011, 0b00000000, // row 24
            0b00111000, 0b00000000, 0b00000000, 0b00000111, 0b00000000, // row 25
            0b00011100, 0b00000000, 0b00000000, 0b00001110, 0b00000000, // row 26
            0b00001100, 0b00000000, 0b00000000, 0b00001100, 0b00000000, // row 27
            0b00000111, 0b00000000, 0b00000000, 0b00111000, 0b00000000, // row 28
            0b00000011, 0b10000000, 0b00000000, 0b01110000, 0b00000000, // row 29
            0b00000001, 0b11100000, 0b00000001, 0b11100000, 0b00000000, // row 30
            0b00000000, 0b11111100, 0b00001111, 0b11000000, 0b00000000, // row 31
            0b00000000, 0b00111111, 0b11111111, 0b00000000, 0b00000000, // row 32
            0b00000000, 0b00000111, 0b11111000, 0b00000000, 0b00000000, // row 33
        };
    }

    /**
     * @brief Graphics and parameters of the TVOC symbol.
     */
    namespace tvoc {
        constexpr std::uint8_t x {44};
        constexpr std::uint8_t y {63};
        constexpr std::uint8_t width {34};
        constexpr std::uint8_t height {34};
        constexpr std::uint16_t color {0x0006};

        constexpr std::array<std::uint8_t, 170> graphics {
            0b00000000, 0b00000111, 0b11111000, 0b00000000, 0b00000000, // row 0
            0b00000000, 0b00111111, 0b11111111, 0b00000000, 0b00000000, // row 1
            0b00000000, 0b11111100, 0b00001111, 0b11000000, 0b00000000, // row 2
            0b00000001, 0b11100000, 0b00000001, 0b11100000, 0b00000000, // row 3
            0b00000011, 0b10000000, 0b00000000, 0b01110000, 0b00000000, // row 4
            0b00000111, 0b00000000, 0b00000000, 0b00111000, 0b00000000, // row 5
            0b00001100, 0b00000000, 0b00000000, 0b00001100, 0b00000000, // row 6
            0b00011100, 0b00000000, 0b00000000, 0b00001110, 0b00000000, // row 7
            0b00111000, 0b00000000, 0b00000000, 0b00000111, 0b00000000, // row 8
            0b00110000, 0b00000000, 0b00000000, 0b00000011, 0b00000000, // row 9
            0b01110000, 0b00000000, 0b00000000, 0b00000011, 0b10000000, // row 10
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 11
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 12
            0b11100011, 0b11101000, 0b10011100, 0b01111001, 0b11000000, // row 13
            0b11000000, 0b10001000, 0b10100010, 0b10000000, 0b11000000, // row 14
            0b11000000, 0b10001000, 0b10100010, 0b10000000, 0b11000000, // row 15
            0b11000000, 0b10001000, 0b10100010, 0b10000000, 0b11000000, // row 16
            0b11000000, 0b10001000, 0b10100010, 0b10000000, 0b11000000, // row 17
            0b11000000, 0b10000101, 0b00100010, 0b10000000, 0b11000000, // row 18
            0b11000000, 0b10000010, 0b00011100, 0b01111000, 0b11000000, // row 19
            0b11100000, 0b00000000, 0b00000000, 0b00000001, 0b11000000, // row 20
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 21
            0b01100000, 0b00000000, 0b00000000, 0b00000001, 0b10000000, // row 22
            0b01110000, 0b00000000, 0b00000000, 0b00000011, 0b10000000, // row 23
            0b00110000, 0b00000000, 0b00000000, 0b00000011, 0b00000000, // row 24
            0b00111000, 0b00000000, 0b00000000, 0b00000111, 0b00000000, // row 25
            0b00011100, 0b00000000, 0b00000000, 0b00001110, 0b00000000, // row 26
            0b00001100, 0b00000000, 0b00000000, 0b00001100, 0b00000000, // row 27
            0b00000111, 0b00000000, 0b00000000, 0b00111000, 0b00000000, // row 28
            0b00000011, 0b10000000, 0b00000000, 0b01110000, 0b00000000, // row 29
            0b00000001, 0b11100000, 0b00000001, 0b11100000, 0b00000000, // row 30
            0b00000000, 0b11111100, 0b00001111, 0b11000000, 0b00000000, // row 31
            0b00000000, 0b00111111, 0b11111111, 0b00000000, 0b00000000, // row 32
            0b00000000, 0b00000111, 0b11111000, 0b00000000, 0b00000000, // row 33
        };
    }
    /**@}*/
}

#endif //ROOMCLIMATEMONITOR_GRAPHICS_H
