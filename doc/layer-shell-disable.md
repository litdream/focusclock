> Why layer-shell is disabled?

+/*
+ * Layer Shell is a Wayland protocol that allows applications to render
+ * at specific layers of the desktop (e.g., background, overlay).
+ * This is essential for desktop widgets like clocks or panels.
+ */
 #ifndef FOCUSCLOCK_HAS_LAYER_SHELL
 #define FOCUSCLOCK_HAS_LAYER_SHELL 0
 #endif




✦ The code you're seeing is a fallback mechanism. It doesn't necessarily mean it's disabled; it means "if the build system didn't tell us otherwise,
  assume it's disabled."

  Here is why it's structured that way:


  1. The Build System (CMake) decides first
  In CMakeLists.txt, the logic is:
   - It checks if the gtk4-layer-shell-0 library is installed on your system.
   - If it finds it, it sets FOCUSCLOCK_HAS_LAYER_SHELL=1.
   - If it does not find it, it sets FOCUSCLOCK_HAS_LAYER_SHELL=0.
   - It then passes this value to the compiler using -DFOCUSCLOCK_HAS_LAYER_SHELL=....


  2. The Code's Safety Net (main.cc)
  In main.cc, you see:


   1 #ifndef FOCUSCLOCK_HAS_LAYER_SHELL
   2 #define FOCUSCLOCK_HAS_LAYER_SHELL 0
   3 #endif
  This is there so the code still compiles even if you (or another build system) forget to define the macro. It prevents "undefined symbol" errors by
  defaulting to 0.


  Why might it be 0 for you?
  If you are seeing the "building without layer-shell support" warning during cmake .., it's because:
   1. Missing Library: You don't have libgtk4-layer-shell-dev installed.
   2. Wrong Environment: You are on X11 instead of Wayland (Layer Shell only works on Wayland).
   3. Manual Override: Someone ran cmake with -DFOCUSCLOCK_ENABLE_LAYER_SHELL=OFF.


  To enable it, make sure you have the library installed:


   1 sudo apt install libgtk4-layer-shell-dev
  Then delete your CMakeCache.txt and run cmake again.

