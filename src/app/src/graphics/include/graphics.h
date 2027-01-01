/**
* @file graphics.h
 * @brief The graphical elements of the application.
 * @author Thorsten Hoffmeister
 * @version 0.1
 * @date 11.12.2026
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

#ifndef ROOMCLIMATEMONITOR_GRAPHICS_H
#define ROOMCLIMATEMONITOR_GRAPHICS_H

#include <array>
#include <cstdint>

#include "st7789.h"

namespace graphics {
    /**
     * @addtogroup graphics
     * @{
     */

    /**
     * @brief Digits with a height of 20 pixels.
     *
     * These digits are shared between the temperature and pressure value display.
     */
    namespace digits_20 {
        constexpr std::uint16_t height {20};
        constexpr std::uint16_t width {10};
        constexpr std::uint16_t digit_color {0xFFFF};
        constexpr std::uint16_t background_color {0x0000};

        extern const std::array<std::array<std::uint8_t, 40>, 10> digits;
    }

    namespace temperature {
        /**
         * @brief Contains graphics data for thermometer display.
         */
        namespace thermometer {
            /**
             * @brief Contains graphics data for thermometer outline with marks.
             */
            namespace outline {
                constexpr std::uint16_t color {0xFFFF};
                constexpr st7789::Coordinates coordinates { 14, 135, 64, 95 };
                extern const std::array<std::uint8_t, 760> graphics;
            }

            /**
             * @brief Contains graphics data for thermometer background filling bottom.
             */
            namespace background_filling_bottom {
                constexpr std::uint16_t color {0x8719};
                constexpr st7789::Coordinates coordinates { 36, 203, 21, 25 };
                extern const std::array<std::uint8_t, 75> graphics;
            }

            /**
             * @brief Parameters to fill the thermometer tube with the background color.
             *
             * The tube is rectangle, therefore no graphics data is needed, as there is a function to draw a rectangle.
             */
            namespace background_filling_tube {
                constexpr std::uint16_t color {0x8719};
                constexpr st7789::Coordinates coordinates { 42, 140, 9, 63 };
            }

            /**
             * @brief Graphics and parameters to draw the thermometer tip with the background color.
             */
            namespace background_filling_top {
                constexpr st7789::Coordinates coordinates { 43, 137, 7, 3 };
                constexpr std::uint16_t color {0x8719};

                extern const std::array<std::uint8_t, 3> graphics;
            }

            /**
             * @brief Parameters to fill the thermometer measurement tube.
             */
            namespace filling_tube {
                constexpr st7789::Coordinates coordinates { 44, 143, 5, 60 };
                constexpr std::uint16_t bg_color {0x8719};
                constexpr std::uint16_t fg_color {0x89F2};
            }

            /**
             * @brief Contains graphics data for the red thermometer bulb filling.
             */
            namespace filling_bottom {
                constexpr std::uint16_t color {0x89F2};
                constexpr st7789::Coordinates coordinates { 36, 203, 21, 25 };
                extern const std::array<std::uint8_t, 75> graphics;
            }
        }

        /**
         * @brief Graphics data and parameters to display the temperature value.
         */
        namespace value {
            /**
             * @brief Graphics and parameters to display the temperature unit °C.
             */
            namespace unit {
                constexpr st7789::Coordinates coordinates { 65, 108, 18, 20 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 60> graphics;
            }

            /**
             * @brief Parameters to display the decimal dot.
             */
            namespace decimal_dot {
                constexpr st7789::Coordinates coordinates { 47, 126, 2, 2 };
                constexpr std::uint16_t color {0xFFFF};
            }

            /**
             * @brief Parameters to display the minus sign.
             *
             * The minus sign is a rectangle and there is a dedicated function to draw rectangles, therefore no need to
             * store graphics information.
             */
            namespace minus_sign {
                constexpr st7789::Coordinates coordinates { 8, 117, 10, 2 };
                constexpr std::uint16_t color {0xFFFF};
            }

            /**
             * @brief Parameters to display the digits.
             *
             * The digit font used is @see digits_20
             */
            namespace digits {
                constexpr std::array<st7789::Coordinates, 3> coordinates {{
                    st7789::Coordinates{ 21, 108, digits_20::width, digits_20::height },     // tens
                    st7789::Coordinates{ 34, 108, digits_20::width, digits_20::height },     // ones
                    st7789::Coordinates{ 52, 108, digits_20::width, digits_20::height }      // decimal
                }};
                constexpr std::uint16_t color {0xFFFF};
            }
        }
    }

    /**
     * @brief Contains graphics and parameters for the indoor air quality display.
     */
    namespace iaq {
        /**
         * @brief The IAQ level.
         *
         * The values are the index of the corresponding color array @see iaq_level_colors.
         */
        enum class IaqLevel : std::uint16_t
        {
            excellent = 0x4424U,
            good = 0x40AFU,
            moderate = 0x47FFU,
            poor = 0xC0FCU,
            very_poor = 0x06F2U,
        };
        /**
         * @brief Contains graphics data for the eCO2 symbol.
         */
        namespace co2 {
            constexpr st7789::Coordinates coordinates {4U, 63U, 34U, 34U};

            extern const std::array<std::uint8_t, 170> graphics;
        }

        /**
         * @brief Graphics and parameters of the TVOC symbol.
         */
        namespace tvoc {
            constexpr st7789::Coordinates coordinates {44U, 63U, 34U, 34U};

            extern const std::array<std::uint8_t, 170> graphics;
        }
    }

    /**
     * @brief Graphics and parameters to display the humidity.
     */
    namespace humidity {
        /**
         * @brief Graphics and parameters to draw the water drop to display humidity.
         */
        namespace water_drop {
            namespace outline {
                constexpr std::uint16_t color {0xFFFF};
                constexpr st7789::Coordinates coordinates {93U, 104U, 45U, 59U};

                extern const std::array<std::uint8_t, 354> graphics;
            }

            namespace filling {
                constexpr std::uint16_t filling_color {0x9101};
                constexpr std::uint16_t empty_color {0x0000};
                constexpr st7789::Coordinates coordinates { 96, 111, 39, 50 };
                constexpr size_t bytes_per_row {5U};

                extern const std::array<std::uint8_t, 250> graphics;
            }
        }

        /**
         * @brief Graphics and parameters the digits to display the humidity value.
         */
        namespace digits_14 {
            constexpr std::uint16_t width {6U};
            constexpr std::uint16_t height {14U};

            extern const std::array<std::array<std::uint8_t, 14>, 10> digits;
        }

        /**
         * @brief Parameters to display the humidity value.
         */
        namespace value {
            constexpr std::uint16_t color {0xFFFF};
            constexpr std::array<st7789::Coordinates, 3> coordinates {{
                st7789::Coordinates {100U, 138U, digits_14::width, digits_14::height},  // hundreds
                st7789::Coordinates {107U, 138U, digits_14::width, digits_14::height},  // tens
                st7789::Coordinates {114U, 138U, digits_14::width, digits_14::height}   // ones
            }};
        }

        /**
         * @brief Graphics and parameters the unit of the humidity value.
         */
        namespace unit {
            constexpr st7789::Coordinates coordinates { 121, 138, 8, 14 };
            constexpr std::uint16_t color {0xFFFF};

            extern const std::array<std::uint8_t, 14> graphics;
        }
    }

    /**
     * @brief Contains graphics and parameters to display the illuminance and color temperature.
     */
    namespace light {
        /**
         * @brief The digits used to display the illuminance and color temperature values.
         */
        namespace digits_16 {
            constexpr std::uint16_t height {16};
            constexpr std::uint16_t width {7};

            extern const std::array<std::array<std::uint8_t, 16>, 10> digits;
        }

        /**
         * @brief Contains graphics and parameters for illuminance value.
         */
        namespace illuminance {
            /**
             * @brief Parameters for illuminance value.
             *
             * The graphics for the digits is located in the digits_16 namespace.
             */
            namespace values {
                constexpr std::uint16_t color {0xFFFF};
                constexpr std::array<st7789::Coordinates, 4> coordinates {{
                    st7789::Coordinates {94U, 203U, digits_16::width, digits_16::height},   // thousands
                    st7789::Coordinates {102U, 203U, digits_16::width, digits_16::height},  // hundreds
                    st7789::Coordinates {110U, 203U, digits_16::width, digits_16::height},  // tens
                    st7789::Coordinates {118U, 203U, digits_16::width, digits_16::height}   // ones
                }};
            }

            /**
             * @brief Graphics and parameters for illuminance value.
             */
            namespace unit {
                constexpr st7789::Coordinates coordinates { 126, 203, 12, 16 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 32> graphics;
            }
        }

        /**
         * @brief Graphics and parameters for color temperature value.
         */
        namespace color_temp {
            /**
             * @brief Parameters for color temperature value.
             *
             * The graphics for the digits is located in the digits_16 namespace.
             */
            namespace values {
                constexpr std::uint16_t color {0xFFFF};
                constexpr std::array<st7789::Coordinates, 4> coordinates {{
                    st7789::Coordinates {96U, 220U, digits_16::width, digits_16::height},   // thousands
                    st7789::Coordinates {104U, 220U, digits_16::width, digits_16::height},  // hundreds
                    st7789::Coordinates {112U, 220U, digits_16::width, digits_16::height},  // tens
                    st7789::Coordinates {120U, 220U, digits_16::width, digits_16::height}   // ones
                }};
            }

            /**
             * @brief Graphics and parameters for color temperature unit.
             */
            namespace unit {
                constexpr st7789::Coordinates coordinates { 128, 220, 7, 16 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 16> graphics;
            }
        }

        /**
         * @brief Graphics and parameters to display the sun symbol.
         */
        namespace sun {
            constexpr st7789::Coordinates coordinates {99U, 168U, 34U, 34U};

            extern const std::array<std::uint8_t, 170> graphics;
        }
    }

    /**
     * @brief Contains graphics and parameters to display the pressure graph and value.
     */
    namespace pressure {
        /**
         * @brief Contains graphics and parameters to display the pressure graph.
         */
        namespace graph {
            /**
             * @brief Contains graphics and parameters to display the pressure deviation markings and values.
             */
            namespace pressure_markings {
                constexpr st7789::Coordinates coordinates { 149, 139, 7, 89 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 89> graphics;
            }

            /**
             * @brief Contains graphics and parameters to display the hPa unit symbol.
             */
            namespace hpa {
                constexpr st7789::Coordinates coordinates { 145, 128, 11, 5 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 10> graphics;
            }

            /**
             * @brief Contains graphics and parameters to display the hours markings and values.
             */
            namespace hours {
                constexpr st7789::Coordinates coordinates { 162, 229, 73, 5 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 50> graphics;
            }

            /**
             * @brief Contains graphics and parameters to display the hour separators.
             */
            namespace hour_separators {
                constexpr st7789::Coordinates coordinates_first_separator { 176, 143, 1, 81 };
                constexpr st7789::Coordinates coordinates_second_separator { 191, 143, 1, 81 };
                constexpr st7789::Coordinates coordinates_third_separator { 206, 143, 1, 81 };
                constexpr st7789::Coordinates coordinates_fourth_separator { 221, 143, 1, 81 };
                constexpr std::array<st7789::Coordinates, 4> coordinates {
                    coordinates_first_separator,
                    coordinates_second_separator,
                    coordinates_third_separator,
                    coordinates_fourth_separator
                };
                constexpr std::uint16_t color {0x96B5};

                extern const std::array<std::uint8_t, 81> graphics;
            }

            namespace pressure_value_blocks {
                constexpr auto num_hours {5U}; // number of hours at which the pressure value history is displayed
                constexpr std::array<size_t, num_hours> hours {24U, 12U, 6U, 3U, 1U};
                constexpr std::array<std::uint16_t, num_hours> x {
                    165U,       // 24 hours
                    180U,       // 12 hours
                    195U,       // 6 hours
                    210U,       // 3 hours
                    225U        // 1 hour
                };
                constexpr std::uint16_t y_zero {183U};
                constexpr std::uint16_t y_offset_first_marking {5U}; // offset from y_zero to first marking
                constexpr std::uint16_t y_offset_marking {7U}; // offset from previous marking to next marking (top to top)
                constexpr std::uint16_t width {7U};
                constexpr std::uint16_t height {5U};

                constexpr std::uint16_t color_positive {0x0006};
                constexpr std::uint16_t color_negative {0xA6F9};
                constexpr std::uint16_t color_background {0x0000};
            }
        }
        namespace value {
            namespace unit {
                constexpr st7789::Coordinates coordinates { 197, 104, 34, 20 };
                constexpr std::uint16_t color {0xFFFF};

                extern const std::array<std::uint8_t, 100> graphics;
            }

            /**
             * @brief Containing the coordinates of the digits.
             *
             * The digits itself are in namespace font, as those digit share the font with the temperature display.
             */
            namespace digits {
                constexpr std::array<st7789::Coordinates, 4> coordinates {
                    st7789::Coordinates { 149, 104, digits_20::width, digits_20::height },  // thousands hPa
                    st7789::Coordinates { 161, 104, digits_20::width, digits_20::height },  // hundreds hPa
                    st7789::Coordinates { 173, 104, digits_20::width, digits_20::height },  // tens hPa
                    st7789::Coordinates { 185, 104, digits_20::width, digits_20::height }   // ones hPa
                };
            }
        }
    }

    namespace calendar {
        namespace digits_12 {
            constexpr std::uint16_t width {6U};
            constexpr std::uint16_t height {12U};

            extern const std::array<std::array<std::uint8_t, 12>, 10> digits;
        }

        namespace day {
            constexpr std::uint16_t fg_color {0xFFFF};
            constexpr std::uint16_t bg_color {0x0000};

            enum class DigitPosition : size_t {
                tenth = 0U,
                ones = 1U
            };

            constexpr std::array<st7789::Coordinates, 2> coordinates {{
                st7789::Coordinates {85U, 64U, digits_12::width, digits_12::height},  // tens
                st7789::Coordinates {92U, 64U, digits_12::width, digits_12::height}   // ones
            }};
        }

        namespace weekday {
            constexpr std::uint16_t fg_color_active {0x0000};
            constexpr std::uint16_t bg_color_active {0xFFFF};
            constexpr std::uint16_t fg_color_inactive {0x0842};
            constexpr std::uint16_t bg_color_inactive {0x18C6};

            constexpr size_t number_of_weekdays {7U};

            constexpr std::array<st7789::Coordinates, number_of_weekdays> coordinates {
                st7789::Coordinates { 219, 61, 19, 18  },   // Sun
                st7789::Coordinates { 102, 61, 18, 18  },   // Mon
                st7789::Coordinates { 121, 61, 19, 18  },   // Tue
                st7789::Coordinates { 141, 61, 18, 18  },   // Wed
                st7789::Coordinates { 160, 61, 19, 18  },   // Thu
                st7789::Coordinates { 180, 61, 19, 18  },   // Fri
                st7789::Coordinates { 200, 61, 18, 18  },   // Sat
            };

            extern const std::array<std::array<std::uint8_t, 54>, number_of_weekdays> graphics;
        }

        namespace month {
            constexpr std::uint16_t fg_color_active {0x0000};
            constexpr std::uint16_t bg_color_active {0xFFFF};
            constexpr std::uint16_t fg_color_inactive {0x0842};
            constexpr std::uint16_t bg_color_inactive {0x18C6};

            constexpr size_t number_of_months {12U};

            constexpr std::array<st7789::Coordinates, number_of_months> coordinates {
                st7789::Coordinates { 114, 81, 9, 18  },    // Jan
                st7789::Coordinates { 124, 81, 10, 18  },   // Feb
                st7789::Coordinates { 135, 81, 9, 18  },    // Mar
                st7789::Coordinates { 145, 81, 10, 18  },   // Apr
                st7789::Coordinates { 156, 81, 9, 18  },    // May
                st7789::Coordinates { 166, 81, 10, 18  },   // Jun
                st7789::Coordinates { 177, 81, 9, 18  },    // Jul
                st7789::Coordinates { 187, 81, 9, 18  },    // Aug
                st7789::Coordinates { 197, 81, 10, 18  },   // Sep
                st7789::Coordinates { 208, 81, 9, 18  },    // Oct
                st7789::Coordinates { 218, 81, 10, 18  },   // Nov
                st7789::Coordinates { 229, 81, 9, 18  }     // Dec
            };

            extern const std::array<std::array<std::uint8_t, 36>, number_of_months> graphics;
        }

        namespace year {
            constexpr std::uint16_t fg_color {0xFFFF};
            constexpr std::uint16_t bg_color {0x0000};

            enum class DigitPosition : size_t {
                thousands = 0U,
                hundreds = 1U,
                tenth = 2U,
                ones = 3U
            };

            constexpr std::array<st7789::Coordinates, 4> coordinates {{
                st7789::Coordinates {84U, 84U, digits_12::width, digits_12::height},  // thousands
                st7789::Coordinates {91U, 84U, digits_12::width, digits_12::height},  // hundreds
                st7789::Coordinates {98U, 84U, digits_12::width, digits_12::height},  // tens
                st7789::Coordinates {105U, 84U, digits_12::width, digits_12::height}   // ones
            }};
        }
    }

    /**@}*/
}

#endif //ROOMCLIMATEMONITOR_GRAPHICS_H
