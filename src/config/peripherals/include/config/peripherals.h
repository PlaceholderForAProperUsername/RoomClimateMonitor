/**
 * @file peripherals.h
 * @brief Holds the configuration parameters for the peripherals.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 08.12.2026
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

#ifndef ROOMCLIMATEMONITOR_CONFIG_PERIPHERALS_H
#define ROOMCLIMATEMONITOR_CONFIG_PERIPHERALS_H

#include <cstdint>

#include "rp2040/system/gpio.h"

namespace config {
    /**
     * @addtogroup config_peripherals
     * @{
     */

    /**
     * @brief Configuration parameters and GPIO pins used by the ST7789 display.
     */
    namespace st7789 {
        constexpr auto data_command {rp2040::system::gpio::Pins::gpio16};
        constexpr auto chip_select {rp2040::system::gpio::Pins::gpio17};
        constexpr std::uint16_t width {240U};
        constexpr std::uint16_t height {240U};
    }


    /** @} */
}

#endif //ROOMCLIMATEMONITOR_CONFIG_PERIPHERALS_H
