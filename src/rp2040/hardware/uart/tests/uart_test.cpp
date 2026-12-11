#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <sys/mman.h>

#include "rp2040/hardware/uart.h"

namespace {
    constexpr std::uintptr_t mapped_base = 0x40000000U;
    constexpr std::size_t mapped_size = 0x50000U;

    volatile std::uint32_t& register_at(const std::uintptr_t addr) {
        return *reinterpret_cast<volatile std::uint32_t*>(addr);
    }
}

int main() {
    void* const registers = mmap(reinterpret_cast<void*>(mapped_base), mapped_size, PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    assert(registers == reinterpret_cast<void*>(mapped_base));

    using namespace rp2040::hardware::uart;
    auto& uart0 = UART0::get_instance();
    auto& uart1 = UART1::get_instance();

    const UartConfig config {115'200U, 48'000'000U, WordLength::eight, Parity::even, StopBits::two, true};
    assert(uart0.configure(config) == status::Status::ERROR_INIT);
    uart0.init();
    assert(uart0.write_blocking(std::span<const std::uint8_t>{}) == status::Status::ERROR_INIT);
    assert(uart0.write_blocking(std::string_view{}) == status::Status::ERROR_INIT);
    assert(uart0.configure(config) == status::Status::OK);

    assert(register_at(address::uart0 + 0x24U) == 26U);
    assert(register_at(address::uart0 + 0x28U) == 3U);
    assert(register_at(address::uart0 + 0x2CU) == 0x7EU);
    assert(register_at(address::uart0 + 0x30U) == 0x301U);

    const std::uint32_t old_divisor = register_at(address::uart0 + 0x24U);
    const std::uint32_t old_fractional_divisor = register_at(address::uart0 + 0x28U);
    const std::uint32_t old_line_control = register_at(address::uart0 + 0x2CU);
    const std::uint32_t old_control = register_at(address::uart0 + 0x30U);
    assert(uart0.configure(UartConfig {0U, 48'000'000U}) == status::Status::ERROR_PARAM);
    assert(uart0.configure(UartConfig {115'200U, 1U}) == status::Status::ERROR_PARAM);
    assert(uart0.configure(UartConfig {1U, 48'000'000U}) == status::Status::ERROR_PARAM);
    assert(uart0.configure(UartConfig {115'200U, 48'000'000U, static_cast<WordLength>(4U), Parity::none,
        StopBits::one, true}) == status::Status::ERROR_PARAM);
    assert(register_at(address::uart0 + 0x24U) == old_divisor);
    assert(register_at(address::uart0 + 0x28U) == old_fractional_divisor);
    assert(register_at(address::uart0 + 0x2CU) == old_line_control);
    assert(register_at(address::uart0 + 0x30U) == old_control);

    assert(uart0.configure(UartConfig {19'200U, 48'000'000U, WordLength::five, Parity::none,
        StopBits::one, false}) == status::Status::OK);
    assert(register_at(address::uart0 + 0x24U) == 156U);
    assert(register_at(address::uart0 + 0x28U) == 16U);
    assert(register_at(address::uart0 + 0x2CU) == 0U);
    assert(register_at(address::uart0 + 0x30U) == 0x301U);

    register_at(address::uart0 + 0x18U) = 0U;
    const std::array<std::uint8_t, 1> tx_data {0xA5U};
    assert(uart0.write_blocking(tx_data) == status::Status::OK);
    assert(register_at(address::uart0) == 0xA5U);

    const char string_bytes[] {'!', 'A', '\0', static_cast<char>(0xE2U), 'Z'};
    assert(uart0.write_blocking(std::string_view {string_bytes + 1U, 3U}) == status::Status::OK);
    assert(register_at(address::uart0) == 0xE2U);
    assert(uart0.write_blocking(std::string_view{}) == status::Status::OK);
    assert(register_at(address::uart0) == 0xE2U);

    register_at(address::uart0 + 0x18U) = 0U;
    register_at(address::uart0) = 0x5AU;
    std::array<std::uint8_t, 1> rx_data {};
    assert(uart0.read_blocking(rx_data) == status::Status::OK);
    assert(rx_data[0] == 0x5AU);

    register_at(address::uart0 + 0x18U) = 0U;
    register_at(address::uart0) = (1U << 8U) | 0x33U;
    assert(uart0.read_blocking(rx_data) == status::Status::ERROR_STATE);
    assert(rx_data[0] == 0x33U);

    assert(uart1.configure(UartConfig {9'600U, 48'000'000U}) == status::Status::ERROR_INIT);
    uart1.init();
    assert(uart1.write_blocking(std::string_view {"x"}) == status::Status::ERROR_INIT);
    assert(uart1.configure(UartConfig {9'600U, 48'000'000U, WordLength::seven, Parity::odd,
        StopBits::one, false}) == status::Status::OK);
    assert(register_at(address::uart1 + 0x24U) == 312U);
    assert(register_at(address::uart1 + 0x28U) == 32U);
    assert(register_at(address::uart1 + 0x2CU) == 0x42U);
    assert(register_at(address::uart1 + 0x30U) == 0x301U);
    assert(uart1.write_blocking(std::string_view {"uart1"}) == status::Status::OK);
    assert(register_at(address::uart1) == '1');

    uart0.deinit();
    assert(uart0.configure(config) == status::Status::ERROR_INIT);
    assert(uart0.write_blocking(std::string_view {"x"}) == status::Status::ERROR_INIT);
    uart1.deinit();
    assert(uart1.write_blocking(std::string_view {"x"}) == status::Status::ERROR_INIT);

    assert(munmap(registers, mapped_size) == 0);
}