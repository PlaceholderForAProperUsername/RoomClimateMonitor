/**
 * @file hardware.cpp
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

#include "include/config/hardware.h"

namespace config {
    /**
     * @addtogroup config_hardware
     * @{
     */

    int config_hardware() {
        // configure gpio
        rp2040::system::gpio::GPIO::get_instance().init();
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().configure_pin_i2c<i2c0::sda>(); status_code != status::Status::OK) {
            return -1;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().configure_pin_i2c<i2c0::scl>(); status_code != status::Status::OK) {
            return -2;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().set_function<st7789::data_command, rp2040::system::gpio::FuncSelect::sio>(); status_code != status::Status::OK) {
            return -3;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().set_function<st7789::chip_select, rp2040::system::gpio::FuncSelect::sio>(); status_code != status::Status::OK) {
            return -4;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().enable_output<st7789::data_command, true>(); status_code != status::Status::OK) {
            return -5;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().enable_output<st7789::chip_select, true>(); status_code != status::Status::OK) {
            return -6;
        }
#ifdef DEBUG
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().set_function<uart0::tx, rp2040::system::gpio::FuncSelect::uart>(); status_code != status::Status::OK) {
            return -7;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().set_function<uart0::rx, rp2040::system::gpio::FuncSelect::uart>(); status_code != status::Status::OK) {
            return -8;
        }

        // configure uart0
        rp2040::hardware::uart::UART0::get_instance().init();
        if (const auto status_code = rp2040::hardware::uart::UART0::get_instance().configure(uart0::config); status_code != status::Status::OK) {
            return -9;
        }
#endif

        // configure i2c0
        rp2040::hardware::i2c::I2C0::get_instance().init();
        if (const auto status_code = rp2040::hardware::i2c::I2C0::get_instance().configure<i2c0::config>(); status_code != status::Status::OK) {
            return -10;
        }

        // configure spi0
        rp2040::hardware::spi::Spi0::get_instance().init();
        if (const auto status_code = rp2040::hardware::spi::Spi0::get_instance().configure<spi0::config>(); status_code != status::Status::OK) {
            return -11;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().set_function<spi0::sclk, rp2040::system::gpio::FuncSelect::spi>(); status_code != status::Status::OK) {
            return -12;
        }
        if (const auto status_code = rp2040::system::gpio::GPIO::get_instance().set_function<spi0::mosi, rp2040::system::gpio::FuncSelect::spi>(); status_code != status::Status::OK) {
            return -13;
        }

        // start timer
        rp2040::hardware::watchdog::Watchdog::get_instance().start_tick_generator<>();
        rp2040::hardware::timer::Timer::get_instance().init();

        return 0;
    }

    /** @} */
}