/**
 * @file uart.h
 * @brief The UART module of the RP2040.
 * @author Thorsten Hoffmeister
 * @version 0.1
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

#ifndef RP2040_HARDWARE_UART_H
#define RP2040_HARDWARE_UART_H

#include <bitset>
#include <span>
#include <string_view>
#include <utility>

#include "status.h"
#include "uart_def.h"

namespace rp2040::hardware::uart {
    /**
     * @addtogroup rp2040_uart
     * @{
     */

    /** @brief UART serial-format and baud-rate configuration. */
    struct UartConfig {
        std::uint32_t baud_rate;
        std::uint32_t peripheral_clock_hz;
        WordLength word_length;
        Parity parity;
        StopBits stop_bits;
        bool fifo_enabled;

        constexpr UartConfig(const std::uint32_t baud_rate, const std::uint32_t peripheral_clock_hz,
            const WordLength word_length = WordLength::eight, const Parity parity = Parity::none,
            const StopBits stop_bits = StopBits::one, const bool fifo_enabled = true) :
        baud_rate(baud_rate), peripheral_clock_hz(peripheral_clock_hz), word_length(word_length), parity(parity),
        stop_bits(stop_bits), fifo_enabled(fifo_enabled) {}
    };

    /** @brief The RP2040 UART controller. */
    template <std::uintptr_t base>
    class UartType {
        static_assert((base == address::uart0) || (base == address::uart1), "Wrong UART base address!");

    public:
        /** @brief Gets the singleton instance. */
        static UartType& get_instance();

        /** @brief Releases the UART controller from reset. */
        void init();

        /** @brief Holds the UART controller in reset. */
        void deinit();

        /**
         * @brief Configures baud rate, framing, and FIFO operation.
         * @return `OK` on success, `ERROR_INIT` before `init`, or `ERROR_PARAM` for an invalid/unrepresentable setting.
         */
        status::Status configure(const UartConfig& config);

        /**
         * @brief Writes all bytes in the span and waits for the transmitter to become idle.
         * @return `OK` on success or `ERROR_INIT` before successful configuration.
         */
        status::Status write_blocking(std::span<const std::uint8_t> data);

        /**
         * @brief Writes all characters in the string view and waits for the transmitter to become idle.
         * @return `OK` on success or `ERROR_INIT` before successful configuration.
         */
        status::Status write_blocking(std::string_view data);

        /**
         * @brief Reads all bytes in the span, waiting until each byte is available.
         * @return `OK` on success, `ERROR_INIT` before successful configuration, or `ERROR_STATE` if any received byte
         * has an associated UART receive error.
         */
        status::Status read_blocking(std::span<std::uint8_t> data);

    private:
        using Registers = UartRegMap<base>;

        UartType() : m_flags(0) {}

        enum class Flags : std::uint32_t {
            initialized = 0U,
            configured = 1U,
            number_of_flags
        };

        std::bitset<std::to_underlying(Flags::number_of_flags)> m_flags;
    };

    using UART0 = UartType<address::uart0>; /**< @brief UART0 controller. */
    using UART1 = UartType<address::uart1>; /**< @brief UART1 controller. */

    /** @} */ // rp2040_uart
}

#include "../../../uart.tpp"

#endif // RP2040_HARDWARE_UART_H