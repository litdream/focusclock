/**
 * @file clock.h
 * @brief Definition of the Clock custom widget.
 */

#pragma once // Ensures this file is included only once during compilation

#include "clock_config.h"
#include <cairomm/context.h> // C++ wrapper for the Cairo graphics context
#include <gtkmm/drawingarea.h> // Base class for custom-drawn widgets

/**
 * @class Clock
 * @brief A custom GTK widget that draws a clock using Cairo.
 *
 * Inheriting from Gtk::DrawingArea allows us to override the drawing behavior
 * and create our own custom UI element.
 */
class Clock : public Gtk::DrawingArea {
public:
  /**
   * @brief Constructor for the Clock widget.
   *
   * @param config Configuration object containing font and color settings.
   *
   * 'explicit' prevents accidental implicit conversions from ClockConfig to Clock.
   */
  explicit Clock(const ClockConfig &config = ClockConfig());

  /**
   * @brief Virtual destructor.
   *
   * Marked 'default' because we don't need any custom cleanup logic.
   */
  virtual ~Clock() = default;

  // Configuration setters
  void set_font_family(const std::string &family);
  void set_font_size(double size);
  void set_text_color(double r, double g, double b, double a);

  // Configuration getters
  const std::string &font_family() const { return m_config.font_family; }
  double font_size() const { return m_config.font_size; }

  /**
   * @brief Returns the calculated width of the widget.
   *
   * 'inline' suggests the compiler to replace the function call with the function body
   * for performance (minor optimization).
   */
  inline int get_width() const { return m_cached_width; }
  inline int get_height() const { return m_cached_height; }

protected:
  /**
   * @brief The drawing callback.
   *
   * This is called by GTK whenever the widget needs to be (re)drawn.
   *
   * @param cr The Cairo context used for drawing.
   * @param width The current width of the drawing area.
   * @param height The current height of the drawing area.
   */
  void on_draw(const Cairo::RefPtr<Cairo::Context> &cr, int width, int height);

  /**
   * @brief Timer callback.
   *
   * Called every second to trigger a redraw.
   *
   * @return true to keep the timer running, false to stop it.
   */
  bool on_timeout();

private:
  /**
   * @brief Calculates the required size for the window based on font settings.
   */
  void calculate_window_size(int &width, int &height);

  /**
   * @brief Sets the time for the next expected update (the next second).
   */
  void calculate_next_update();

  /**
   * @brief Clears cached size and font information and requests a redraw.
   */
  void invalidate_cache();

  ClockConfig m_config; // Current configuration
  time_t m_next_update; // When to update next (in seconds since epoch)

  /*
   * Caching helps avoid expensive recalculations (like text measurement)
   * on every frame if nothing has changed.
   */
  Cairo::TextExtents m_text_extents; // Cairo structure for text metrics
  bool m_size_calculated = false;   // Flag to track if size is known
  int m_cached_width = 0;           // Cached width in pixels
  int m_cached_height = 0;          // Cached height in pixels
  double m_cached_font_size = 0;    // Cached font size
};

