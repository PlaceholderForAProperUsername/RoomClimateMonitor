/**
 * @file uart.tpp
 * @brief Template implementation of the RP2040 UART module.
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

#ifndef RP2040_HARDWARE_UART_TPP
#define RP2040_HARDWARE_UART_TPP

#include "include/rp2040/hardware/uart.h"
#include "rp2040/system/resets.h"

namespace rp2040::hardware::uart {
    /**
     * @addtogroup rp2040_uart
     * @{
     */

    template <std::uintptr_t base>
    UartType<base>& UartType<base>::get_instance() {
        static UartType<base> instance;
        return instance;
    }

    template <std::uintptr_t base>
    void UartType<base>::init() {
        if (m_flags.test(std::to_underlying(Flags::initialized))) {
            return;
        }

        if constexpr (base == address::uart0) {
            system::resets::Resets::get_instance().reset<system::resets::Subsystems::uart0>();
        } else {
            system::resets::Resets::get_instance().reset<system::resets::Subsystems::uart1>();
        }

        m_flags.reset();
        m_flags.set(std::to_underlying(Flags::initialized));
    }

    template <std::uintptr_t base>
    void UartType<base>::deinit() {
        if constexpr (base == address::uart0) {
            system::resets::Resets::get_instance().disable<system::resets::Subsystems::uart0>();
        } else {
            system::resets::Resets::get_instance().disable<system::resets::Subsystems::uart1>();
        }

        m_flags.reset();
    }

    template <std::uintptr_t base>
    status::Status UartType<base>::configure(const UartConfig& config) {
        if (!m_flags.test(std::to_underlying(Flags::initialized))) {
            return status::Status::ERROR_INIT;
        }

        const auto word_length = static_cast<std::uint32_t>(config.word_length);
        const auto parity = static_cast<std::uint32_t>(config.parity);
        const auto stop_bits = static_cast<std::uint32_t>(config.stop_bits);
        if (config.baud_rate == 0U || config.peripheral_clock_hz == 0U ||
            word_length > static_cast<std::uint32_t>(WordLength::eight) || parity > static_cast<std::uint32_t>(Parity::odd) ||
            stop_bits > static_cast<std::uint32_t>(StopBits::two) ||
            static_cast<std::uint64_t>(config.peripheral_clock_hz) < (static_cast<std::uint64_t>(config.baud_rate) * 16U)) {
            return status::Status::ERROR_PARAM;
        }

        const std::uint64_t divisor_x64 =
            (static_cast<std::uint64_t>(config.peripheral_clock_hz) * 4U + config.baud_rate / 2U) / config.baud_rate;
        const std::uint64_t integer_divisor = divisor_x64 / 64U;
        const std::uint64_t fractional_divisor = divisor_x64 % 64U;
        if (integer_divisor == 0U || integer_divisor > 0xFFFFU) {
            return status::Status::ERROR_PARAM;
        }

        while (Registers::Fr::Busy::Register::read() & Registers::Fr::Busy::mask) {}
        Registers::Cr::UartEnable::Register::template Bits<typename Registers::Cr::UartEnable>::clear();

        Registers::Ibrd::Divisor::Register::template Bits<typename Registers::Ibrd::Divisor>::set(static_cast<std::uint32_t>(integer_divisor));
        Registers::Fbrd::Divisor::Register::template Bits<typename Registers::Fbrd::Divisor>::set(static_cast<std::uint32_t>(fractional_divisor));
        Registers::LcrH::WordLength::Register::template Bits<typename Registers::LcrH::WordLength>::set(word_length);

        if (config.fifo_enabled) {
            Registers::LcrH::FifoEnable::Register::template Bits<typename Registers::LcrH::FifoEnable>::set(1U);
        } else {
            Registers::LcrH::FifoEnable::Register::template Bits<typename Registers::LcrH::FifoEnable>::clear();
        }
        if (config.stop_bits == StopBits::two) {
            Registers::LcrH::TwoStopBits::Register::template Bits<typename Registers::LcrH::TwoStopBits>::set(1U);
        } else {
            Registers::LcrH::TwoStopBits::Register::template Bits<typename Registers::LcrH::TwoStopBits>::clear();
        }
        if (config.parity == Parity::none) {
            Registers::LcrH::ParityEnable::Register::template Bits<typename Registers::LcrH::ParityEnable>::clear();
            Registers::LcrH::EvenParity::Register::template Bits<typename Registers::LcrH::EvenParity>::clear();
        } else {
            Registers::LcrH::ParityEnable::Register::template Bits<typename Registers::LcrH::ParityEnable>::set(1U);
            if (config.parity == Parity::even) {
                Registers::LcrH::EvenParity::Register::template Bits<typename Registers::LcrH::EvenParity>::set(1U);
            } else {
                Registers::LcrH::EvenParity::Register::template Bits<typename Registers::LcrH::EvenParity>::clear();
            }
        }
        Registers::LcrH::BreakEnable::Register::template Bits<typename Registers::LcrH::BreakEnable>::clear();
        Registers::LcrH::StickParity::Register::template Bits<typename Registers::LcrH::StickParity>::clear();

        Registers::Cr::TxEnable::Register::template Bits<typename Registers::Cr::TxEnable>::set(1U);
        Registers::Cr::RxEnable::Register::template Bits<typename Registers::Cr::RxEnable>::set(1U);
        Registers::Cr::UartEnable::Register::template Bits<typename Registers::Cr::UartEnable>::set(1U);

        m_flags.set(std::to_underlying(Flags::configured));
        return status::Status::OK;
    }

    template <std::uintptr_t base>
    status::Status UartType<base>::write_blocking(const std::span<const std::uint8_t> data) {
        if (!m_flags.test(std::to_underlying(Flags::configured))) {
            return status::Status::ERROR_INIT;
        }

        for (const std::uint8_t byte : data) {
            while (Registers::Fr::TxFifoFull::Register::read() & Registers::Fr::TxFifoFull::mask) {}
            *reinterpret_cast<volatile std::uint32_t*>(Registers::Dr::addr) = byte;
        }
        while (Registers::Fr::Busy::Register::read() & Registers::Fr::Busy::mask) {}
        return status::Status::OK;
    }

    template <std::uintptr_t base>
    status::Status UartType<base>::write_blocking(const std::string_view data) {
        if (data.empty()) {
            return write_blocking(std::span<const std::uint8_t> {});
        }

        const auto bytes = std::span<const std::uint8_t> {
            reinterpret_cast<const std::uint8_t*>(data.data()), data.size()
        };
        return write_blocking(bytes);
    }

    template <std::uintptr_t base>
    status::Status UartType<base>::read_blocking(const std::span<std::uint8_t> data) {
        if (!m_flags.test(std::to_underlying(Flags::configured))) {
            return status::Status::ERROR_INIT;
        }

        bool receive_error = false;
        for (std::uint8_t& byte : data) {
            while (Registers::Fr::RxFifoEmpty::Register::read() & Registers::Fr::RxFifoEmpty::mask) {}
            const std::uint32_t received = Registers::Dr::Register::read();
            byte = static_cast<std::uint8_t>(received & 0xFFU);
            receive_error = receive_error || ((received & 0xF00U) != 0U);
        }
        return receive_error ? status::Status::ERROR_STATE : status::Status::OK;
    }

    /** @} */ // rp2040_uart
}

#endif // RP2040_HARDWARE_UART_TPP