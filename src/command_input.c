#include <stdio.h>
#include <termios.h>
#include <string.h>

#include "dynarrs.h"

CharArr deluxe_input() {
  CharArr result = charArrInit(2);

  char c;
  char c2;
  char c3;

  static struct termios oldtio, newtio;
  tcgetattr(0, &oldtio);
  newtio = oldtio;
  newtio.c_lflag &= ~ICANON;
  newtio.c_lflag &= ~ECHO;
  tcsetattr(0, TCSANOW, &newtio);

  int i = 0;
  int m = 0;

  while (1) {
    c = getchar();

    // is this an escape sequence?
    if (c == 0x1b) {
      // "throw away" next two characters which specify escape sequence
      c2 = getchar();
      c3 = getchar();
        if (c2 == 0x5b) {
          switch (c3) {
          // case 0x41:
          //  printf("Up\n");
          //  break;
          // case 0x42:
          //   printf("Down\n");
          //   break;
          case 0x43: //right
            if (i < m) {
              printf("\e[1C");
              i++;
            }
            break;
          case 0x44: //left
            if (i > 0) {
              printf("\e[1D");
              i--;
            }
            break;
          default:
            break;
          }
        }
      continue;
    }

    // backspace
    if (c == 0x7f) {
      printf("\b");
      printf(" ");
      printf("\b");
      i--;
      continue;
    }

    if ((c == 0x0A) || (c == 0x0D)) {
      charArrInsert(&result, m, '\n');
      charArrInsert(&result, m + 1, '\0');
      printf("\n");
      tcsetattr(0, TCSANOW, &oldtio);
      return result;
    }

    printf("%c", c);
    charArrInsert(&result, i, c);
    i++;
    if (i > m) m++;
  }

  tcsetattr(0, TCSANOW, &oldtio);
  return result;
}
