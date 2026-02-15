 > I understand this comment, but how this code makes "click-through?   code here:   +      /*
   +       * Input Region:
   +       * By setting an empty input region, we make the window "click-through".
   +       * This means users can click on things *behind* the clock.
   +       */
          if (auto surface = window->get_surface()) {
            surface->set_input_region(Cairo::Region::create());



✦ This code tells the operating system (specifically the Wayland compositor) which parts of your window are "sensitive" to the mouse.            [0/261]

  Here is the breakdown of how it creates the "click-through" effect:


  1. What is an "Input Region"?
  Every window has two main boundaries:
   * Opaque Region: Where the window is visible.
   * Input Region: Where the window captures mouse clicks.


  By default, the Input Region is the same as the window size. If you click anywhere on the clock, the clock "catches" that click.


  2. What Cairo::Region::create() does
  In this code, Cairo::Region::create() creates a completely empty region (0 pixels wide, 0 pixels high). It’s essentially a mathematical "nothing."


  3. The "Hole" in the Window
  When you call surface->set_input_region(...) with that empty region, you are telling the system:
  > "None of the pixels in this window should respond to the mouse."


  4. The Result: Click-Through
  Because the Input Region is empty, the Wayland compositor doesn't find any "solid" surface to hit when you click. It behaves as if your window is
  invisible to the mouse.
   * Visuals: You still see the clock because the Opaque Region (drawing) is still there.
   * Physics: The mouse "falls through" the clock and hits whatever is directly behind it (like your code editor or a web browser button).


  Summary
   * Keyboard Mode `NONE`: Makes it "type-through."
   * Input Region `EMPTY`: Makes it "click-through."


  Combined, these two settings make the clock a pure visual overlay—it’s there for your eyes, but it doesn't exist for your mouse or keyboard.



