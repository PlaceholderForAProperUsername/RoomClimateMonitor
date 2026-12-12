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

#include "bh1745.h"
#include "bme280.h"
#include "st7789.h"
#include "rp2040/hardware/i2c.h"
#include "rp2040/hardware/spi.h"
#include "rp2040/hardware/timer.h"
#include "rp2040/system/gpio.h"

namespace config {
    /**
     * @addtogroup config_peripherals
     * @{
     */

    // prevent naming conflicts with config::bh1745
    namespace bh1745_sensor = ::bh1745;

    /**
     * @brief Configuration parameters for the BH1745 sensor.
     */
    namespace bh1745 {
        constexpr auto i2c_address {bh1745_sensor::I2cAddress::standard};
        using I2cController = rp2040::hardware::i2c::I2C0;

        constexpr bh1745_sensor::Config config {
            .time = bh1745_sensor::MeasurementTime::msec_640,
            .gain = bh1745_sensor::AdcGain::gain_x1,
        };
    }

    // prevent naming conflicts with config::bme280
    namespace bme280_sensor = ::bme280;
    /**
     * @brief Configuration parameters for the BME280 sensor.
     */
    namespace bme280 {
        constexpr auto i2c_address {bme280_sensor::I2cAddress::standard};
        using I2cController = rp2040::hardware::i2c::I2C0;

        constexpr bme280_sensor::Config config {
            .temperature = bme280_sensor::OversamplingFactor::factor_1,
            .humidity = bme280_sensor::OversamplingFactor::factor_1,
            .pressure = bme280_sensor::OversamplingFactor::factor_1,
            .filter_coefficient = bme280_sensor::FilterCoefficient::disabled,
            .time_ms = bme280_sensor::StandbyTime::ms_1000,
            .mode = bme280_sensor::MeasurementMode::normal,
        };
    }

    /**
     * @brief Configuration parameters for the SGP30 sensor.
     */
    namespace sgp30 {
        using I2cController = rp2040::hardware::i2c::I2C0;
        using Timer = rp2040::hardware::timer::Timer;
    }

    /**
     * @brief Configuration parameters and GPIO pins used by the ST7789 display.
     */
    namespace st7789 {
        using SpiController = rp2040::hardware::spi::Spi0;
        using Timer = rp2040::hardware::timer::Timer;
        using Gpio = rp2040::system::gpio::GPIO;
        using Pins = rp2040::system::gpio::Pins;
        constexpr auto data_command {rp2040::system::gpio::Pins::gpio16};
        constexpr auto chip_select {rp2040::system::gpio::Pins::gpio17};
        constexpr std::uint16_t width {240U};
        constexpr std::uint16_t height {240U};
    }


    /** @} */
}

#endif //ROOMCLIMATEMONITOR_CONFIG_PERIPHERALS_H
