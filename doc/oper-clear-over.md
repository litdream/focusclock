What is operator OVER and CLEAR?
+  // 2. Set operator back to OVER (standard alpha blending) for drawing text.
   cr->set_operator(Cairo::Context::Operator::OVER);


✦ In UI programming and vector graphics (like the Cairo library used here), these are called Compositing Operators. They define how new "paint" (the
  source) interacts with what is already on the canvas (the destination).


  1. Operator::CLEAR
  Think of this as an eraser.
   - What it does: It ignores the color you are using and simply sets the target pixels to be completely transparent ($0\%$ opacity).
   - In `focusclock`: It is used at the start of on_draw to "wipe the slate clean." Without this, the previous second's time would stay on the screen,
     and the new time would be drawn right on top of it, creating a messy overlap.


  2. Operator::OVER
  This is the standard "layering" mode (often called Alpha Blending).
   - What it does: It places the new source over the destination. If your new paint is semi-transparent, you'll see some of the background through it.
     If it’s opaque, it completely covers what's underneath.
   - In `focusclock`: After clearing the background, the code switches back to OVER so that when it draws the text (the time and date), it actually
     shows up on the now-transparent canvas.


  Summary Analogy
   * `CLEAR`: Wiping a whiteboard clean with an eraser.
   * `OVER`: Writing on that clean whiteboard with a marker.


  In the code you shared:


   1 // 1. Erase everything currently visible in the window
   2 cr->set_operator(Cairo::Context::Operator::CLEAR);
   3 cr->paint();
   4
   5 // 2. Switch back to "normal drawing mode" so we can see the text
   6 cr->set_operator(Cairo::Context::Operator::OVER);



