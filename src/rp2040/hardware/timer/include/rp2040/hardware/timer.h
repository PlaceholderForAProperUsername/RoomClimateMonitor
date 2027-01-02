/**
 * @file timer.h
 * @brief The Timer module of the RP2040.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 15.10.2026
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

#ifndef RP2040_HARDWARE_TIMER_H
#define RP2040_HARDWARE_TIMER_H

#include <bitset>
#include <expected>

#include "status.h"

#include "timer_def.h"

namespace rp2040::hardware::timer {
    /**
     * @addtogroup rp2040_timer
     * @{
     */

    /**
     * @brief The timer peripheral.
     *
     * In order to use the timer peripheral, the tick generator must be running. @see Watchdog
     * The timer expects the tick generator to generate a tick every 1us.
     *
     * @tparam base Base address of the timer peripheral.
     */
    template <std::uintptr_t base>
    class TimerType {
        static_assert(base == address::timer, "Invalid base address for TimerType!");
    public:
        /**
         * @brief Getter function to get the Singleton instance.
         *
         * @return TimerType& The singleton instance.
         */
        static TimerType& get_instance();

        /**
         * @brief Initializes the timer module.
         *
         * @pre None
         *
         * @post The timer module is ready to be configured.
         */
        void init();

        /**
         * @brief Deinitializes the timer module.
         *
         * @pre None
         *
         * @post The timer module is disabled.
         */
        void deinit();

        /**
         * @brief Gets the lower 32 bits of the timer value.
         *
         * @return std::expected<std::uint32_t, status::Status> The lower 32 bits of the timer or a status code in case of error.
         * @retval std::uint32_t The lower 32 bits of the timer.
         * @retval status::Status::ERROR_INIT The timer module was not initialized. @see init
         * @retval status::Status::ERROR_RESOURCE The tick generator is not running. @see Watchdog
         */
        std::expected<std::uint32_t, status::Status> get_time_32bit();

        /**
         * @brief Pauses the program.
         *
         * @param delay_us The delay in microseconds for up to 4'000'000'000 microseconds.
         * @return status::Status The status code
         * @retval status::Status::OK The function executed normally.
         * @retval status::Status::ERROR_INIT The timer module was not initialized. @see init
         * @retval status::Status::ERROR_RESOURCE The tick generator is not running. @see Watchdog
         * @retval status::Status::ERROR_PARAM A higher wait time than 4'000'000'000 microseconds was requested.
         */
        status::Status busy_wait_us_32(std::uint32_t delay_us);

        /**
         * @brief Pauses the program.
         *
         * @param delay_ms The delay in milliseconds for up to 4'000'000 milliseconds.
         * @return status::Status The status code
         * @retval status::Status::OK The function executed normally.
         * @retval status::Status::ERROR_INIT The timer module was not initialized. @see init
         * @retval status::Status::ERROR_RESOURCE The tick generator is not running. @see Watchdog
         * @retval status::Status::ERROR_PARAM A higher wait time than 4'000'000 milliseconds was requested.
         */
        status::Status busy_wait_ms_32(std::uint32_t delay_ms);

        /**
         * @brief Sets an alarm.
         *
         * @tparam alarm The alarm to be set.
         * @param delay_s The delay in seconds after which the alarm triggers. A maximum of 4'000 seconds is allowed.
         * @return status::Status The status code
         * @retval status::Status::OK The function executed normally.
         * @retval status::Status::ERROR_PARAM A higher wait time than 4'000 seconds was requested.
         */
        template <Alarms alarm>
        status::Status set_alarm_s_32(std::uint32_t delay_s);

        /**
         * @brief Clears an alarm.
         *
         * @tparam alarm The alarm to be cleared.
         */
        template <Alarms alarm>
        void clear_alarm();

    private:
        using Registers = TimerRegMap<base>;

        enum class Flags : std::uint8_t {
            initialized = 0U,
            number_of_flags
        };

        std::bitset<std::to_underlying(Flags::number_of_flags)> m_flags;

        TimerType() : m_flags(0) {};
    };

    using Timer = TimerType<address::timer>;

    /**@]*/
}

#include "../../../timer.tpp"

#endif // RP2040_HARDWARE_TIMER_H
