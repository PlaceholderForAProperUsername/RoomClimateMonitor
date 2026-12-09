/**
 * @file config_hardware.h
 * @brief Configures the hardware of the RP2040.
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

#ifndef ROOMCLIMATEMONITOR_CONFIG_HARDWARE_H
#define ROOMCLIMATEMONITOR_CONFIG_HARDWARE_H

#include "rp2040/hardware/i2c.h"
#include "rp2040/hardware/spi.h"
#include "rp2040/system/gpio.h"
#include "status.h"

namespace config {
    /**
     * @addtogroup config_hardware
     * @{
     */

    /**
     * @brief Configuration parameters for SPI0.
     */
    namespace spi0 {
        constexpr auto sclk {rp2040::system::gpio::Pins::gpio18};
        constexpr auto mosi {rp2040::system::gpio::Pins::gpio19};
        
        constexpr rp2040::hardware::spi::MasterConfig config {
            rp2040::hardware::spi::DataSize::data_8bits,
            0,
            2,
            rp2040::hardware::spi::FrameFormat::motorola
        };
    }

    /** @} */
}

#endif //ROOMCLIMATEMONITOR_CONFIG_HARDWARE_H
