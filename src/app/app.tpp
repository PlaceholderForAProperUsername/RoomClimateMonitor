/**
* @file app.h
 * @brief The application to display the measurement data.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 09.12.2026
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

#ifndef ROOMCLIMATEMONITOR_APP_TPP
#define ROOMCLIMATEMONITOR_APP_TPP

#include "app.h"
#include "graphics.h"


namespace app {
    /**
     * @addtogroup app
     * @{
     */

    template <DisplayTypeConcept DisplayType>
    void display_init(const DisplayType& display) {

    }

    /** @} */
}

#endif // ROOMCLIMATEMONITOR_APP_TPP
