/**
 * @file utils.cc
 * @brief Implementation of helper functions.
 */

#include "utils.h"
#include <sstream> // For string streams used in parsing

/**
 * @brief Parses a hex color string into RGBA double values.
 */
bool parse_color(const std::string &color_str, double &r, double &g, double &b,
                 double &a) {
  if (color_str.empty())
    return false;

  std::string hex = color_str;
  // Remove leading '#' if present
  if (hex[0] == '#')
    hex = hex.substr(1);

  /*
   * We use std::stringstream to convert the hex string into a numerical value.
   * std::hex tells the stream to interpret the characters as hexadecimal.
   */
  unsigned int color;
  std::istringstream iss(hex);
  if (!(iss >> std::hex >> color)) {
    return false;
  }

  /*
   * Depending on the length of the hex string, we extract 4-bit or 8-bit components.
   * We divide by 15.0 (for 4-bit) or 255.0 (for 8-bit) to get a 0.0 to 1.0 range.
   */
  switch (hex.length()) {
  case 3: // RGB (e.g., #F00 -> Red)
    r = ((color >> 8) & 0xF) / 15.0;
    g = ((color >> 4) & 0xF) / 15.0;
    b = (color & 0xF) / 15.0;
    a = 1.0;
    break;
  case 4: // RGBA (e.g., #F008 -> Semi-transparent Red)
    r = ((color >> 12) & 0xF) / 15.0;
    g = ((color >> 8) & 0xF) / 15.0;
    b = ((color >> 4) & 0xF) / 15.0;
    a = (color & 0xF) / 15.0;
    break;
  case 6: // RRGGBB (e.g., #FF0000)
    r = ((color >> 16) & 0xFF) / 255.0;
    g = ((color >> 8) & 0xFF) / 255.0;
    b = (color & 0xFF) / 255.0;
    a = 1.0;
    break;
  case 8: // RRGGBBAA (e.g., #FF000080)
    r = ((color >> 24) & 0xFF) / 255.0;
    g = ((color >> 16) & 0xFF) / 255.0;
    b = ((color >> 8) & 0xFF) / 255.0;
    a = (color & 0xFF) / 255.0;
    break;
  default:
    // Invalid hex string length
    return false;
  }
  return true;
}

