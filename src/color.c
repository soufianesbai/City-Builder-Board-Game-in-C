#include <stdio.h>
#include "color.h"

// Function to get the escape sequence for the specified color.
// This function returns the escape sequence that, when printed, will change the text color in the terminal.
const char *color_start(enum color_t c)
{
  switch (c)
  {
  case BLACK:
    return "\x1b[90m"; // ANSI code for dark gray (commonly used for black)
  case WHITE:
    return "\x1b[97m"; // ANSI code for white text
  case ORANGE:
    return "\x1b[38;5;214m"; // ANSI code for orange (using 256-color mode)
  case PINK:
    return "\x1b[38;5;213m"; // ANSI code for pink (using 256-color mode)
  case VIOLET:
    return "\x1b[35m"; // ANSI code for violet (purple)
  case YELLOW:
    return "\x1b[93m"; // ANSI code for bright yellow
  case BLUE:
    return "\x1b[34m"; // ANSI code for blue
  case BROWN:
    return "\x1b[38;5;130m"; // ANSI code for brown (using 256-color mode)
  case GREEN:
    return "\x1b[32m"; // ANSI code for green
  case RED:
    return "\x1b[31m"; // ANSI code for red
  case SHINY:
    return "\x1b[1;93m"; // ANSI code for shiny yellow (brightened yellow)
  default:
    return "\x1b[0m"; // Default: reset to normal color (reset the terminal color)
  }
}

// Function to return the escape sequence to reset the text color to the default.
// It is typically used at the end of a colored output to return to the default terminal color.
const char *color_stop()
{
  return "\x1b[0m"; // ANSI reset code to stop the color effect and reset terminal color
}

// Function to convert the enum value of a color to a human-readable string.
// This function provides a textual representation of the color.
const char *color_to_string(enum color_t c)
{
  switch (c)
  {
  case BLACK:
    return "Black"; // Returns the string "Black"
  case WHITE:
    return "White"; // Returns the string "White"
  case ORANGE:
    return "Orange"; // Returns the string "Orange"
  case PINK:
    return "Pink"; // Returns the string "Pink"
  case VIOLET:
    return "Violet"; // Returns the string "Violet"
  case YELLOW:
    return "Yellow"; // Returns the string "Yellow"
  case BLUE:
    return "Blue"; // Returns the string "Blue"
  case BROWN:
    return "Brown"; // Returns the string "Brown"
  case GREEN:
    return "Green"; // Returns the string "Green"
  case RED:
    return "Red"; // Returns the string "Red"
  case SHINY:
    return "Shiny"; // Returns the string "Shiny"
  default:
    return "Unknown Color"; // If the color is not recognized, return "Unknown Color"
  }
}
