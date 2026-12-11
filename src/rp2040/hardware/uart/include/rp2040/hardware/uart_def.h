/**
 * @file uart_def.h
 * @brief Register definitions for the RP2040 UART module.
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

#ifndef RP2040_HARDWARE_UART_DEF_H
#define RP2040_HARDWARE_UART_DEF_H

#include <cstdint>

#include "rp2040/reg_access.h"

namespace rp2040::hardware::uart {
    /**
     * @addtogroup rp2040_uart
     * @{
     */

    /** @brief The number of data bits in a UART frame. */
    enum class WordLength : std::uint32_t {
        five = 0U,
        six = 1U,
        seven = 2U,
        eight = 3U,
    };

    /** @brief The parity setting for a UART frame. */
    enum class Parity : std::uint32_t {
        none = 0U,
        even = 1U,
        odd = 2U,
    };

    /** @brief The number of stop bits in a UART frame. */
    enum class StopBits : std::uint32_t {
        one = 0U,
        two = 1U,
    };

    /** @brief Base addresses of the RP2040 UART controllers. */
    namespace address {
        constexpr std::uintptr_t uart0 = 0x40034000U; /**< @brief UART0 base address. */
        constexpr std::uintptr_t uart1 = 0x40038000U; /**< @brief UART1 base address. */
    }

    /** @brief A register field with a contiguous value range. */
    template <typename Reg, std::uint32_t mask_, std::uint32_t position_>
    struct Field {
        using reg = Reg;
        using Register = Reg;
        using T = typename reg::RegType;
        using bit_access = typename reg::reg_access;

        static constexpr T position = position_;
        static constexpr T mask = mask_ << position;
        static constexpr T min_value = 0U;
        static constexpr T max_value = mask_;
        enum class value : T { val = 0U };
    };

    /** @brief Register map for one RP2040 UART controller. */
    template <std::uintptr_t base>
    struct UartRegMap {
        static_assert((base == address::uart0) || (base == address::uart1), "Wrong UART base address!");

        /** @brief Data register and receive error flags. */
        struct Dr {
            static constexpr std::uint32_t offset = 0x00U;
            static constexpr std::uintptr_t addr = base + offset;
            using Register = reg_access::Reg<addr, reg_access::access_tag::read, std::uint32_t>;
            using Data = Field<Register, 0xFFU, 0U>;
            using FramingError = Field<Register, 0x01U, 8U>;
            using ParityError = Field<Register, 0x01U, 9U>;
            using BreakError = Field<Register, 0x01U, 10U>;
            using OverrunError = Field<Register, 0x01U, 11U>;
        };

        /** @brief Flag register for FIFO and transmitter status. */
        struct Fr {
            static constexpr std::uint32_t offset = 0x18U;
            static constexpr std::uintptr_t addr = base + offset;
            using Register = reg_access::Reg<addr, reg_access::access_tag::read, std::uint32_t>;
            using Busy = Field<Register, 0x01U, 3U>;
            using RxFifoEmpty = Field<Register, 0x01U, 4U>;
            using TxFifoFull = Field<Register, 0x01U, 5U>;
        };

        /** @brief Integer baud-rate divisor register. */
        struct Ibrd {
            static constexpr std::uint32_t offset = 0x24U;
            static constexpr std::uintptr_t addr = base + offset;
            using Register = reg_access::Reg<addr, reg_access::access_tag::read_write, std::uint32_t>;
            using Divisor = Field<Register, 0xFFFFU, 0U>;
        };

        /** @brief Fractional baud-rate divisor register. */
        struct Fbrd {
            static constexpr std::uint32_t offset = 0x28U;
            static constexpr std::uintptr_t addr = base + offset;
            using Register = reg_access::Reg<addr, reg_access::access_tag::read_write, std::uint32_t>;
            using Divisor = Field<Register, 0x3FU, 0U>;
        };

        /** @brief Line-control register for serial framing and FIFO operation. */
        struct LcrH {
            static constexpr std::uint32_t offset = 0x2CU;
            static constexpr std::uintptr_t addr = base + offset;
            using Register = reg_access::Reg<addr, reg_access::access_tag::read_write, std::uint32_t>;
            using WordLength = Field<Register, 0x03U, 5U>;
            using FifoEnable = Field<Register, 0x01U, 4U>;
            using TwoStopBits = Field<Register, 0x01U, 3U>;
            using EvenParity = Field<Register, 0x01U, 2U>;
            using ParityEnable = Field<Register, 0x01U, 1U>;
            using BreakEnable = Field<Register, 0x01U, 0U>;
            using StickParity = Field<Register, 0x01U, 7U>;
        };

        /** @brief Control register for UART, transmitter, and receiver enables. */
        struct Cr {
            static constexpr std::uint32_t offset = 0x30U;
            static constexpr std::uintptr_t addr = base + offset;
            using Register = reg_access::Reg<addr, reg_access::access_tag::read_write, std::uint32_t>;
            using UartEnable = Field<Register, 0x01U, 0U>;
            using TxEnable = Field<Register, 0x01U, 8U>;
            using RxEnable = Field<Register, 0x01U, 9U>;
        };
    };

    /** @} */ // rp2040_uart
}

#endif // RP2040_HARDWARE_UART_DEF_H