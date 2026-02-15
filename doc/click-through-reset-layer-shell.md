 > Why layer-shell requires resetting click through?   code here: +
    #if FOCUSCLOCK_HAS_LAYER_SHELL
   +      /*
   +       * Layer Shell specific: Re-apply click-through if using layer shell.
   +       * Sometimes the order of operations matters in Wayland.
   +       */
          if (opts.layer != GTK_LAYER_SHELL_LAYER_ENTRY_NUMBER) {
            auto surface = window->get_surface();
            auto empty_region = Cairo::Region::create();

✦ The reason for "resetting" or re-applying the click-through in the Layer Shell block is due to how Wayland and GTK4 handle surface creation and window
  mapping.


  Here is the technical breakdown:


  1. The Timing Problem (Race Condition)
  In GTK4, a GdkSurface (the thing we call set_input_region on) isn't always fully "realized" or configured correctly until the window is actually
  shown.
   * In the first block (Line 321), the code tries to set the region on the surface.
   * Then, window->show() is called.


  2. Layer Shell "Takes Over"
  When gtk4-layer-shell is active, it significantly alters how the window is "mapped" to the screen.
   * Standard GTK windows are usually managed by the XDG Shell protocol.
   * Layer Shell windows use the Layer Shell protocol.


  When you call window->show(), the Layer Shell library often has to perform a series of back-and-forth negotiations with the Wayland compositor to
  place the window in the correct "layer" (Background, Top, etc.). During this negotiation, the compositor might re-initialize certain properties of the
  surface, which can sometimes overwrite the input region back to its default (full window size).


  3. The "Double-Tap" Strategy
  The comment "Sometimes the order of operations matters in Wayland" is a developer's way of saying:
  > "I set it once, but then the window appeared, and the system might have reset it. So I'm setting it again immediately after showing the window to
  make absolutely sure it sticks."


  4. The opts.layer Check
  The specific check if (opts.layer != GTK_LAYER_SHELL_LAYER_ENTRY_NUMBER) suggests that if the user did pick a specific layer (meaning they are using
  Layer Shell), the developer wants to be extra safe and force the click-through property one last time after the Layer Shell has done its setup.


  In summary: It's a "belt and suspenders" approach to fix a known quirk where Wayland might reset the "click-through" state during the window's initial
  appearance on a specific layer.

