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
#include "rp2040/hardware/timer.h"
#include "rp2040/hardware/watchdog.h"
#include "rp2040/system/gpio.h"

#ifdef DEBUG
#include "rp2040/hardware/uart.h"
#endif


namespace config {
    /**
     * @addtogroup config_hardware
     * @{
     */

    /**
     * @brief Configuration parameters for I2C0.
     */
    namespace i2c0 {
        constexpr auto sda {rp2040::system::gpio::Pins::gpio4};
        constexpr auto scl {rp2040::system::gpio::Pins::gpio5};

        constexpr rp2040::hardware::i2c::MasterConfig config {
            rp2040::hardware::i2c::SpeedMode::fast,
            rp2040::hardware::i2c::AddressMode::addr_7bits,
            125'000'000
        };
    }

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

#ifdef DEBUG
    namespace uart0 {
        constexpr auto tx {rp2040::system::gpio::Pins::gpio0};
        constexpr auto rx {rp2040::system::gpio::Pins::gpio1};

        constexpr rp2040::hardware::uart::UartConfig config {
            115'200,
            125'000'000,
            rp2040::hardware::uart::WordLength::eight,
            rp2040::hardware::uart::Parity::none,
            rp2040::hardware::uart::StopBits::one,
            true
        };
    }
#endif

    /**
     * @brief Configuration parameters and GPIO pins used by the ST7789 display.
     */
    namespace st7789 {
        constexpr auto data_command {rp2040::system::gpio::Pins::gpio16};
        constexpr auto chip_select {rp2040::system::gpio::Pins::gpio17};
        constexpr std::uint16_t width {240U};
        constexpr std::uint16_t height {240U};
    }

    /**
     * @brief Configures the hardware of the RP2040.
     *
     * This function configures the following hardware of the RP2040:
     * - GPIO
     * - SPI0
     * - I2C0
     * - Timer module
     *
     * @return int An integer to indicate which operation failed.
     * @retval 0 No error.
     * @retval <0 An error occurred. The error is iterated over the operations and thus indicates which operation failed.
     */
    int config_hardware();

    /** @} */
}

#endif //ROOMCLIMATEMONITOR_CONFIG_HARDWARE_H
