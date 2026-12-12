/**
 * @file clocks.cpp
 * @brief Configures the clocks of the RP2040.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 25.07.2026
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


#include "include/config/clocks.h"
#include "rp2040/system/clocks.h"
#include "rp2040/system/xosc.h"
#include "rp2040/system/pll.h"

namespace config {
    /**
     * @addtogroup config_clocks
     * @{
     */

    status::Status config_clocks() {
        rp2040::system::xosc::XOSC::enable();
        constexpr rp2040::system::clocks::Ref::Config ref_conf {rp2040::system::clocks::Ref::Src::xosc, 12'000'000};
        rp2040::system::clocks::Ref::Clock::get_instance().configure<ref_conf>();
        // sets the system clock to the reference clock to have the system clock in a properly configured state in case of a software reset
        // otherwise the system clock may still be set to pll_sys, which would lock the system up when configuring pll_sys
        constexpr rp2040::system::clocks::Sys::Config sys_ref_conf {rp2040::system::clocks::Sys::Src::clk_ref, 12'000'000};
        rp2040::system::clocks::Sys::Clock::get_instance().configure<sys_ref_conf>();

        rp2040::system::pll::PllSys::get_instance().init();
        constexpr rp2040::system::pll::PllConfigType config {1U, 6U, 2U, 125U};
        if (!rp2040::system::pll::PllSys::get_instance().set_frequency<config>().has_value()) {
            return status::Status::ERROR_INIT;
        }
        constexpr rp2040::system::clocks::Sys::Config sys_pll_conf {rp2040::system::clocks::Sys::Src::pll_sys, 125'000'000};
        rp2040::system::clocks::Sys::Clock::get_instance().configure<sys_pll_conf>();

        constexpr rp2040::system::clocks::Peri::Config peri_conf {rp2040::system::clocks::Peri::Src::clk_sys, 125'000'000};
        rp2040::system::clocks::Peri::Clock::get_instance().configure<peri_conf>();

        return status::Status::OK;
    }

    /** @} */
}