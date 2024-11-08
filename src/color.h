#ifndef __COLOR_H__
#define __COLOR_H__

/** Boolean telling if the console should print colored strings. */
#ifndef COLOR_PRINTING_ENABLED
  #define COLOR_PRINTING_ENABLED 0
#endif

/** Enumeration defining the possible colors in the game */
enum color_t {
  BLACK      = 0,
  WHITE      = 1,
  ORANGE     = 2,
  PINK       = 3,
  VIOLET     = 4,
  YELLOW     = 5,
  BLUE       = 6,
  BROWN      = 7,
  GREEN      = 8,
  RED        = 9,
  SHINY      = 10,
  MAX_COLORS = 11,
};

/** Returns the string that shall be printed to switch the color of
    the text to `c`. Every character printed *after* that string will
    have color `c`. More details can be found in
    https://en.wikipedia.org/wiki/ANSI_escape_code

    Example:
    printf("%s azur %s normal ", color_start(BLUE), color_stop());
    prints " azur " in blue, then " normal " in the usual style. */
const char* color_start(enum color_t c){
  switch(c){
  case BLACK : return "\x1b[30m" ;
  case WHITE : return "\x1b[97m" ;
  case ORANGE : return "\x1b[38;5;214m" ;
  case PINK : return "\x1b[38;5;213m" ;
  case VIOLET : return "\x1b[35m" ;
  case YELLOW : return "\x1b[93m" ;
  case BLUE : return "\x1b[34m" ;
  case BROWN : return "\x1b[38;5;130m" ;
  case GREEN : return "\x1b[32m" ;
  case RED : return "\x1b[31m" ;
  case SHINY : return "\x1b[1;93m" ;
  default : return "\x1b[0m" ;
  }
}

/** Returns the string that shall be printed to reset the color of the
    text. Every character printed *after* that string will have the
    standard text color (cf. example above). */
const char* color_stop();

/** Returns a string that describes the color `c`. */
const char* color_to_string(enum color_t c){
  switch(c){
  case BLACK : return "BLack" ;
  case WHITE : return "White" ;
  case ORANGE : return "Orange" ;
  case PINK : return "Pink" ;
  case VIOLET : return "Violet" ;
  case YELLOW : return "Yellow" ;
  case BLUE : return "Blue" ;
  case BROWN : return "Brown" ;
  case GREEN : return "Green" ;
  case RED : return "Red" ;
  case SHINY : return "Shiny" ;
  default: return "Unknown Color"; 
  }
}

#endif // __COLOR_H__
