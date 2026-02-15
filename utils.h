/**
 * @file utils.h
 * @brief Helper functions for the FocusClock application.
 */

#pragma once

#include <string>

/**
 * @brief Parses a hex color string into RGBA double values.
 *
 * Supports #RGB, #RGBA, #RRGGBB, and #RRGGBBAA formats.
 *
 * @param color_str The input hex string (e.g., "#FF0000").
 * @param r Output Red component (0.0 - 1.0).
 * @param g Output Green component (0.0 - 1.0).
 * @param b Output Blue component (0.0 - 1.0).
 * @param a Output Alpha component (0.0 - 1.0).
 * @return true if parsing was successful, false otherwise.
 */
bool parse_color(const std::string &color_str, double &r, double &g, double &b,
                 double &a);

