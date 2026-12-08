/**
 * @file config_clocks.h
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

#ifndef ROOMCLIMATEMONITOR_CONFIG_CLOCKS_H
#define ROOMCLIMATEMONITOR_CONFIG_CLOCKS_H

#include "status.h"

namespace config {
    /**
     * @addtogroup config_clocks
     * @{
     */

    /**
     * @brief Configures the clocks and initializes the GPIO.
     *
     * @return status::Status The status code.
     * @retval status::Status::OK The clocks were configured successfully.
     * @retval status::Status::ERROR_INIT An error occurred.
     */
    status::Status config_clocks();

    /** @} */
}

#endif //ROOMCLIMATEMONITOR_CONFIG_CLOCKS_H
