/**
 * @file clock.cc
 * @brief Implementation of the Clock custom widget.
 */

#include "clock.h"
#include <ctime>      // For time-related functions
#include <glibmm/main.h> // For Glib signals and timers

/**
 * @brief Constructor
 *
 * Initializes the drawing function and sets up a periodic timer.
 */
Clock::Clock(const ClockConfig &config) : m_config(config) {
  /*
   * set_draw_func() tells GTK which function to call when it needs to draw.
   * sigc::mem_fun(*this, &Clock::on_draw) creates a "functor" (callback)
   * that points to the 'on_draw' method of 'this' object instance.
   */
  set_draw_func(sigc::mem_fun(*this, &Clock::on_draw));

  // Initial size calculation. We need this to tell the window how big it should be.
  if (!m_size_calculated) {
    calculate_window_size(m_cached_width, m_cached_height);
    m_size_calculated = true;
  }

  /*
   * set_size_request() suggests a minimum size for the widget to the parent layout.
   */
  set_size_request(m_cached_width, m_cached_height);

  // Initialize the next update time.
  calculate_next_update();

  /*
   * Glib::signal_timeout().connect() sets up a recurring timer.
   * 1000 means "every 1000 milliseconds" (1 second).
   * It will call 'on_timeout' repeatedly.
   */
  Glib::signal_timeout().connect(sigc::mem_fun(*this, &Clock::on_timeout),
                                 1000);
}

/**
 * @brief Logic for when the next update should happen.
 */
void Clock::calculate_next_update() {
  time(&m_next_update);
  m_next_update += 1; // Aim for the start of the next second
}

/**
 * @brief The heart of the widget: Drawing logic.
 *
 * Cairo is a vector graphics library. You "paint" on a canvas (the Context).
 */
void Clock::on_draw(const Cairo::RefPtr<Cairo::Context> &cr, int width,
                    int height) {
  /*
   * 1. Clear the background.
   * Operator::CLEAR makes the targeted pixels fully transparent.
   */
  cr->set_operator(Cairo::Context::Operator::CLEAR);
  cr->paint(); // Fills the whole area with "clear"

  // 2. Set operator back to OVER (standard alpha blending) for drawing text.
  cr->set_operator(Cairo::Context::Operator::OVER);

  /*
   * 3. Get the current time.
   */
  time_t rawtime;
  time(&rawtime);
  struct tm *timeinfo = localtime(&rawtime);

  char date_buf[16];
  char time_buf[16];
  // Format: YYYY-MM-DD
  strftime(date_buf, sizeof(date_buf), "%Y-%m-%d", timeinfo);
  // Format: HH:MM:SS
  strftime(time_buf, sizeof(time_buf), "%H:%M:%S", timeinfo);

  /*
   * 4. Select Font.
   */
  cr->select_font_face(m_config.font_family, Cairo::ToyFontFace::Slant::NORMAL,
                       Cairo::ToyFontFace::Weight::BOLD);

  /*
   * 5. Dynamic Font Scaling.
   * If the font size isn't cached, we calculate a size that fits well within
   * the available width and height of the widget.
   */
  if (m_cached_font_size == 0) {
    // Basic math to fit two lines of text (date and time)
    double font_size = (height * 0.8) / (1.1 + m_config.date_font_scale);
    cr->set_font_size(font_size);

    // Measure the text width to ensure it doesn't overflow horizontally.
    Cairo::TextExtents time_ext;
    cr->get_text_extents(time_buf, time_ext);

    double scale_w = (width * 0.8) / time_ext.width;
    if (scale_w < 1.0) {
      font_size *= scale_w; // Shrink if too wide
    }

    m_cached_font_size = font_size;
  }

  // Calculate specific sizes for date and time lines.
  double time_font_size = m_cached_font_size;
  double date_font_size = m_cached_font_size * m_config.date_font_scale;
  double spacing = time_font_size * 0.1; // 10% spacing between lines

  /*
   * 6. Measure both lines of text.
   * TextExtents gives us width, height, and "bearings" (offsets from the baseline).
   */
  cr->set_font_size(date_font_size);
  Cairo::TextExtents date_ext;
  cr->get_text_extents(date_buf, date_ext);

  cr->set_font_size(time_font_size);
  Cairo::TextExtents time_ext;
  cr->get_text_extents(time_buf, time_ext);

  // 7. Calculate vertical centering.
  double total_h = date_ext.height + spacing + time_ext.height;
  double top_y = (height - total_h) / 2.0;

  /*
   * 8. Set the drawing color (Source).
   */
  cr->set_source_rgba(m_config.text_color[0], m_config.text_color[1],
                      m_config.text_color[2], m_config.text_color[3]);

  // 9. Draw the Date.
  cr->set_font_size(date_font_size);
  /*
   * move_to() sets the "cursor" position.
   * (width - date_ext.width) / 2.0 centers it horizontally.
   * -date_ext.y_bearing adjusts for the font baseline.
   */
  cr->move_to((width - date_ext.width) / 2.0, top_y - date_ext.y_bearing);
  cr->show_text(date_buf);

  // 10. Draw the Time.
  cr->set_font_size(time_font_size);
  cr->move_to((width - time_ext.width) / 2.0,
              top_y + date_ext.height + spacing - time_ext.y_bearing);
  cr->show_text(time_buf);
}

/**
 * @brief Measures text to determine the required widget size.
 */
void Clock::calculate_window_size(int &width, int &height) {
  /*
   * We create a tiny dummy surface just to perform measurements.
   * Cairo needs a context to measure text.
   */
  auto surface =
      Cairo::ImageSurface::create(Cairo::ImageSurface::Format::ARGB32, 1, 1);
  auto cr = Cairo::Context::create(surface);

  cr->select_font_face(m_config.font_family, Cairo::ToyFontFace::Slant::NORMAL,
                       Cairo::ToyFontFace::Weight::BOLD);

  // Measure Date (using a sample string "0000-00-00")
  cr->set_font_size(m_config.font_size * m_config.date_font_scale);
  Cairo::TextExtents date_ext;
  cr->get_text_extents("0000-00-00", date_ext);

  // Measure Time (using a sample string "00:00:00")
  cr->set_font_size(m_config.font_size);
  Cairo::TextExtents time_ext;
  cr->get_text_extents("00:00:00", time_ext);

  double spacing = m_config.font_size * 0.1;
  double total_width = std::max(date_ext.width, time_ext.width);
  double total_height = date_ext.height + spacing + time_ext.height;

  // Add padding around the text
  double padding = m_config.font_size * m_config.text_padding_ratio;
  width = total_width + padding * 2;
  height = total_height + padding * 2;

  // Ensure the window has some minimum dimensions
  width = std::max(width, 120);
  height = std::max(height, 60);
}

/**
 * @brief Triggered by the timer.
 */
bool Clock::on_timeout() {
  time_t now;
  time(&now);

  if (now >= m_next_update) {
    calculate_next_update();
  }

  /*
   * queue_draw() tells GTK that this widget is "dirty" and needs to be
   * repainted. This will eventually cause 'on_draw' to be called.
   */
  queue_draw();

  return true; // Return true so the timer continues
}

void Clock::set_font_family(const std::string &family) {
  if (m_config.font_family != family) {
    m_config.font_family = family;
    invalidate_cache();
  }
}

void Clock::set_font_size(double size) {
  if (m_config.font_size != size) {
    m_config.font_size = size;
    invalidate_cache();
  }
}

void Clock::set_text_color(double r, double g, double b, double a) {
  if (m_config.text_color[0] != r || m_config.text_color[1] != g ||
      m_config.text_color[2] != b || m_config.text_color[3] != a) {
    m_config.text_color[0] = r;
    m_config.text_color[1] = g;
    m_config.text_color[2] = b;
    m_config.text_color[3] = a;
    queue_draw();
  }
}

/**
 * @brief Resets all cached values.
 */
void Clock::invalidate_cache() {
  m_size_calculated = false;
  m_cached_font_size = 0;
  queue_draw();
}

