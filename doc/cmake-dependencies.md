
   * gtkmm-4.0:
       * Discovery: pkg_check_modules(gtkmm-4.0 REQUIRED IMPORTED_TARGET gtkmm-4.0) (Line 16)
       * Linking: target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::gtkmm-4.0) (Line 42)
   * gtk4-layer-shell-0 (Optional):
       * Discovery: pkg_check_modules(GTK4_LAYER_SHELL QUIET gtk4-layer-shell-0) (Line 22)
       * Linking: The if(FOCUSCLOCK_HAS_LAYER_SHELL) block (Lines 44–54) handles its include directories and libraries.


 > So, CMake use system library?  or does this download on its own?
✦ This project uses system libraries. It does not download them automatically.


  The CMakeLists.txt relies on pkg-config (via pkg_check_modules) to find the libraries already installed on your Linux system.


   * If gtkmm-4.0 is missing, cmake will fail with a "not found" error.
   * You would typically install these using your distribution's package manager (e.g., sudo apt install libgtkmm-4.0-dev on Ubuntu/Debian).


 > How aobut gtk4-layer-shell for `apt install` ?   what package?
✦ On Ubuntu and Debian-based systems, the package name for the development files of gtk4-layer-shell is:


   1 sudo apt install libgtk4-layer-shell-dev


  If you are on a different distribution:
   * Fedora: sudo dnf install gtk4-layer-shell-devel
   * Arch Linux: sudo pacman -S gtk4-layer-shell


----
So,
sudo apt install  libgtk4-layer-shell-dev  libgtkmm-4.0-dev




====

 > How about #include <cairo.h> ?   Where is cairo.h coming from,  and how is it related to dependencies (gtkmm, gtk4)?
✦ cairo.h comes from the Cairo graphics library, a 2D vector graphics library used by GTK for drawing.

  Here is how it relates to your dependencies:


  1. Where it comes from
  It is provided by the libcairo2-dev package (on Ubuntu/Debian). However, you don't see it explicitly in your CMakeLists.txt because it is a dependency
  of gtkmm/GTK.


  2. Why it's not in CMakeLists.txt
  When you use pkg_check_modules(gtkmm-4.0 ...), pkg-config automatically gathers all the necessary include paths and libraries for gtkmm and everything
  it depends on. Since gtkmm depends on cairomm (which depends on cairo), those paths are automatically added to your project.


  3. Relationship to GTK4 and gtkmm
   * GTK4: While GTK4 introduced a new rendering engine (GSK), it still uses Cairo for many drawing tasks, especially for custom widgets or complex
     shapes.
   * gtkmm: In the C++ world of gtkmm, you typically use Cairomm (the C++ wrapper for Cairo). When you want to draw something manually in a widget, you
     are usually provided with a Cairo::Context.
   * Legacy/Compatibility: Even if you use the C++ wrapper gtkmm, you might sometimes include <cairo.h> directly if you need to use specific C-style
     Cairo APIs that aren't fully wrapped or for low-level interoperability.


  In summary: You have it because you installed gtkmm-4.0. pkg-config handles the "behind the scenes" work of making sure your compiler can find
  cairo.h.


