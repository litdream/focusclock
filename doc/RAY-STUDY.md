# Study FocusClock project

( Saving chat with "gemini-cli":   `/chat share <filename>` )

( Or, to save most recent chat Use this:
    "Save our last exchange to a file named 'note.md'."  )


New window Beginning prompt:
We are analyzing focusclock source code.  I am new to UI programming.  I ask detail code question.  We are opening utils.cc





- CMakeList.txt
  - version.h.in  -> version.h:  [here](version-h-i.md)
  - dependencies  -> [here](cmake-dependencies.md)
  - Later



- main.cc
  - Why LAYER-SHELL is disabled?    [here](layer-shell-diable.md)
  - What is LAYER-SHELL?   [here](what-is-layer-shell.md)
    - So, we used at the "TOP" layer,  not "OVERLAY" layer.
    - Wait...  Overlay layer??   in main.cc

  - Uninteractive Keyboard:   [here](ui-app-no-keyboard.md)
  - How click-through work?    [here](click-through.md)
  - Why click-through reset?   [here](click-through-reset-layer-shell.md)

- clock.cc
  - What is operator OVER and CLEAR?   [here](oper-clear-over.md)
  - font handling:    [here](font-handling.md)
  - Dynamically figure out size!!!    [here](size-dynamic.md)
  - Placing the lines:     [here](placing-clock.md)


