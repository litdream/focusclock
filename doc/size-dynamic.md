This code looks COOL!!   Is it really resizing font until it fits to the size we allocated?
How does it work?

+  /*
+   * 5. Dynamic Font Scaling.
+   * If the font size isn't cached, we calculate a size that fits well within
+   * the available width and height of the widget.
+   */
+  if (m_cached_font_size == 0) {
+    // Basic math to fit two lines of text (date and time)
+    double font_size = (height * 0.8) / (1.1 + m_config.date_font_scale);
     cr->set_font_size(font_size);

+    // Measure the text width to ensure it doesn't overflow horizontally.
+    Cairo::TextExtents time_ext;
+    cr->get_text_extents(time_buf, time_ext);

+    double scale_w = (width * 0.8) / time_ext.width;
+    if (scale_w < 1.0) {
+      font_size *= scale_w; // Shrink if too wide
     }



✦ Yes, exactly! It is a "responsive" approach to typography. Instead of hardcoding a font size (like 24pt), the code tries to fill as much of the window
  as possible without cutting anything off.


  Here is the step-by-step breakdown of how it works:


  1. Height-First Calculation


   1 double font_size = (height * 0.8) / (1.1 + m_config.date_font_scale);
  First, it looks at how tall the window is (height). It wants the text to take up roughly 80% of that height. It calculates an initial size that leaves
  room for two lines: the "Time" line and the smaller "Date" line (controlled by date_font_scale).


  2. The "Measure" Step (Crucial!)


   1 Cairo::TextExtents time_ext;
   2 cr->get_text_extents(time_buf, time_ext);
  This is the magic part. The code asks Cairo: "If I were to draw '23:59:59' at this font size, how many pixels wide would it actually be?" It doesn't
  draw it yet; it just gets the measurements (time_ext).

  3. Horizontal Scaling (The "Shrink to Fit")


   1 double scale_w = (width * 0.8) / time_ext.width;
   2 if (scale_w < 1.0) {
   3   font_size *= scale_w; // Shrink if too wide
   4 }
  If the window is very narrow (like a thin vertical rectangle), the font might be too wide even if the height is okay.
   * It checks: "Is the measured width bigger than 80% of the window width?"
   * If scale_w is less than 1.0 (e.g., 0.5), it means the text is twice as wide as we want.
   * It then multiplies the font_size by that scale to shrink the text until it fits horizontally.

  4. Caching for Performance


   1 if (m_cached_font_size == 0) { ... }
  Measuring text is a bit "expensive" for the computer to do every single time (especially 60 times a minute). So, it calculates this size once and
  saves it in m_cached_font_size.
   * If you resize the window, the code (elsewhere) sets this back to 0 so it can re-calculate for the new size.


  Summary
  This logic ensures that whether you make the clock window a tiny square or a giant widescreen rectangle, the time will always be as big as possible
  while staying centered and fully visible!



