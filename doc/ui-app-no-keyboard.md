ℹ Conversation shared to /tmp/what-is-layer-shell.md
 > This looks like,  my clock will not respond to Keyboard event?   (Later, as commented and even more un-interactive, like mouse-pass-through??  )  +
   // 4. Set keyboard mode. NONE means the window won't steal focus.
        gtk_layer_set_keyboard_mode(window->gobj(),
                                    GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);

✦ You are exactly right. By setting the keyboard mode to NONE, you are telling the system: "This window is purely visual; never give it focus."


  Here is what that means for your clock:


  1. No Keyboard Interaction
  If you try to type while your mouse is over the clock, or even if you click on it, the keyboard focus will stay on your terminal or editor.
   * The downside: You cannot use keyboard shortcuts (like Ctrl+Q to quit or Esc to close) directly on the clock window.
   * The upside: You can't accidentally "type into the clock." It won't interrupt your work if you happen to click it while typing.


  2. Mouse Interaction vs. Pass-Through
  It's important to distinguish between Focus and Interaction:
   * With `KEYBOARD_MODE_NONE`: You can still click buttons on the clock or drag it (if programmed). The mouse still "sees" the window.
   * Mouse Pass-Through (Extreme Un-interactivity): If the developer wanted the mouse to pass through as well, they would use a different call (setting
     an empty input region).


  3. Why do this?
  For a "Focus Clock," this is usually the desired behavior for a "Zen" mode:
   * It acts like a Ghost Window.
   * It exists on a layer above your code, but as far as your keyboard is concerned, the clock isn't even there.
   * You can keep typing in your IDE "through" the visual of the clock.


  If you want to change this (e.g., you want to be able to click it and type a new timer value), you would change it to:
  GTK_LAYER_SHELL_KEYBOARD_MODE_ON_DEMAND
  This allows the window to take focus only when you specifically click an input field inside it.




==========

# Wayland Layer Shell: Keyboard Interaction

In the `focusclock` project, the following code snippet is used to configure how the window handles keyboard focus:

```cpp
// Set keyboard mode. NONE means the window won't steal focus.
gtk_layer_set_keyboard_mode(window->gobj(), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);
```

## What it means for the application
By setting the keyboard mode to `NONE`, the window becomes "non-interactive" for the keyboard:
- **No Keyboard Focus:** The window will never steal focus from other applications. Even if you click on the clock, your keyboard input continues to go to the previous window (e.g., your IDE or terminal).
- **No Shortcuts:** Standard keyboard shortcuts (like `Ctrl+Q` or `Esc`) will not work on the window because it never receives keyboard events.
- **"Ghost" Behavior:** This is ideal for desktop widgets like clocks or panels that should be visible but not interfere with the user's typing flow.

## Mouse Interaction vs. Focus
It is important to note that `KEYBOARD_MODE_NONE` only affects the keyboard.
- **Mouse Clicks:** The window can still receive mouse events (clicks, drags) unless specific "input region" masks are set to allow mouse pass-through.
- **On-Demand Focus:** If interaction is needed (e.g., for an input field), the mode would typically be changed to `GTK_LAYER_SHELL_KEYBOARD_MODE_ON_DEMAND`.
