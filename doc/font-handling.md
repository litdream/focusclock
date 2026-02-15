What is the expected format for `m_config.font_family`?   X11 font has comlex font name  (xfontsel, or something?)
And, how do I get this exact font name?   OR!!  Is it even a String??

+  /*
+   * 4. Select Font.
+   */
   cr->select_font_face(m_config.font_family, Cairo::ToyFontFace::Slant::NORMAL,
                        Cairo::ToyFontFace::Weight::BOLD);


✦ In focusclock, m_config.font_family is indeed a `std::string`.


  Because this project uses the Cairo library on Linux, it uses Fontconfig to find fonts, not the old-fashioned, complex X11 font strings you might see
  in xfontsel.


  1. What is the format?
  It is simply the Family Name of the font.
   * Good Examples: "Arial", "Helvetica", "Monospace", "Sans", "Ubuntu".
   * Not used: You don't need the complex string like -misc-fixed-medium-r-normal--13-120-75-75-c-70-iso8859-1.


  2. How do you get the exact name?
  Since Cairo uses Fontconfig, the easiest way to find valid names on your system is using the command line tool fc-list.


  Run this in your terminal to see all installed font families:
   1 fc-list : family


  If you are looking for a specific font (e.g., "Ubuntu"), you can filter it:


   1 fc-list : family | grep -i ubuntu

  3. How the code uses it
  The line you pointed out:


   1 cr->select_font_face(m_config.font_family, Cairo::ToyFontFace::Slant::NORMAL,
   2                      Cairo::ToyFontFace::Weight::BOLD);
  tells Cairo: "Go find the font family named m_config.font_family, and specifically look for the Bold version of it."


  Summary for a beginner:
  Think of it like the font dropdown in a word processor (Word, Google Docs). The "Font Family" is just the name in that list (e.g. "Times New Roman").
  Cairo handles the technical work of finding the actual file on your disk.


