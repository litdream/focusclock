How does this code placing date line, and time line?
This app use 2 line output on graphic:

+  // 9. Draw the Date.
+  cr->set_font_size(date_font_size);
+  /*
+   * move_to() sets the "cursor" position.
+   * (width - date_ext.width) / 2.0 centers it horizontally.
+   * -date_ext.y_bearing adjusts for the font baseline.
+   */
+  cr->move_to((width - date_ext.width) / 2.0, top_y - date_ext.y_bearing);
+  cr->show_text(date_buf);
+
+  // 10. Draw the Time.
+  cr->set_font_size(time_font_size);
+  cr->move_to((width - time_ext.width) / 2.0,
+              top_y + date_ext.height + spacing - time_ext.y_bearing);
+  cr->show_text(time_buf);
 }


  Here is how the math breaks down:


  1. Horizontal Centering (The X Coordinate)
  This is used for both lines:
  x = (width - text_width) / 2.0
   * If the window is 200px wide and your text is 120px wide, you have 80px of "empty space."
   * Dividing that by 2 gives you 40px of padding on the left, which perfectly centers the text.


  2. Vertical Positioning (The Y Coordinate)
  Cairo's move_to(x, y) doesn't point to the top-left of the letter; it points to the Baseline.

  The Date Line (Top Line):


   1 cr->move_to(..., top_y - date_ext.y_bearing);
   * top_y: This is the target "top edge" of your text block (calculated earlier to center everything vertically).
   * - date_ext.y_bearing: In Cairo, y_bearing is usually a negative number representing the distance from the baseline up to the top of the letter. By
     subtracting a negative (which adds it), you are pushing the baseline down just enough so that the top of the letters starts exactly at top_y.


  The Time Line (Bottom Line):


   1 cr->move_to(..., top_y + date_ext.height + spacing - time_ext.y_bearing);
  To place the second line, the code calculates the Y position by adding:
   1. top_y: The very top of the whole block.
   2. date_ext.height: The height of the first line.
   3. spacing: The small gap between lines.
   4. - time_ext.y_bearing: Again, adjusting for the baseline so the top of the "Time" letters starts exactly after the spacing.


  Visual Summary
  Imagine a box containing both lines:
   1. `top_y`: The top edge of the box.
   2. Date: Sits at the top of the box.
   3. Gap: spacing pixels of empty air.
   4. Time: Sits right under the gap.
   5. Bottom: The bottom edge of the box is top_y + total_h.


  By calculating top_y = (height - total_h) / 2.0, the code ensures this entire "box" of text is perfectly centered in the window.


