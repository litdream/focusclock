/**
 * @file clock_config.h
 * @brief Configuration structure for the Clock widget.
 */

#pragma once

#include <string>

/**
 * @struct ClockConfig
 * @brief Holds all visual settings for the clock.
 */
struct ClockConfig {
  // Font settings
  std::string font_family = "Sans"; // Name of the font to use
  double font_size = 32.0;          // Base size for the time line
  double date_font_scale = 0.6;     // Date size relative to time line (60%)
  double text_padding_ratio = 0.5;  // Padding around text relative to font size

  /**
   * @brief Text color in RGBA format (Red, Green, Blue, Alpha).
   *
   * Each component is a double between 0.0 and 1.0.
   * Default: White with 50% opacity.
   */
  double text_color[4] = {1.0, 1.0, 1.0, 0.5};
};

