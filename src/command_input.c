#include <stdio.h>
#include <termios.h>

/*

NEXT STEPS: add a temp buffer that is updated as characters are taken in, account for backspaces and arrow movements, dont return too early, maybe reference actual fgets implementation?

then set s to that buffer

/*

fgets() reads in at most one less than size characters from stream and stores them into the buffer pointed to by s.  Reading stops after an EOF or a newline.  If a newline is read, it is
       stored into the buffer.  A terminating null byte ('\0') is stored after the last character in the buffer.

RETURN VALUE
       fgets() returns s on success, and NULL on error or when end of file occurs while no characters have been read.

*/

char *smart_fgets(char *s, int size) {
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

  while (i < size) {
    c = getchar();

    // is this an escape sequence?
    if (c == 0x1b) {
      // "throw away" next two characters which specify escape sequence
      c2 = getchar();
      c3 = getchar();
           /* if (c2 == 0x5b) {
              switch (c3) {
              case 0x41:
                printf("Up\n");
                break;
              case 0x42:
                printf("Down\n");
                break;
              case 0x43:
                printf("Right\n");
                break;
              case 0x44:
                printf("Left\n");
                break;
              default:
                break;
              }
            };*/
      continue;
    }

    // if backspace
    if (c == 0x7f) {
      // go one char left
      printf("\b");
      // overwrite the char with whitespace
      printf(" ");
      // go back to "now removed char position"
      printf("\b");
      continue;
    }

    if (c == '\n') {
      break;
    }

    printf("%c", c);
    s[i] = c;
    i++;
  }

  tcsetattr(0, TCSANOW, &oldtio);

  return s;
}


/*
void arrowparse() {
    char c;
    char c2;
    char c3;
    static struct termios oldtio, newtio;
    tcgetattr(0, &oldtio);
    newtio = oldtio;
    newtio.c_lflag &= ~ICANON;
    newtio.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newtio);

    printf("Give text:\n");
    fflush(stdout);
    while (1) {
        c = getchar();

        // is this an escape sequence?
        if (c == 0x1b) {
            // "throw away" next two characters which specify escape sequence
            c2 = getchar();
            c3 = getchar();
            if (c2 == 0x5b) {
              switch (c3) {
              case 0x41:
                printf("Up\n");
                break;
              case 0x42:
                printf("Down\n");
                break;
              case 0x43:
                printf("Right\n");
                break;
              case 0x44:
                printf("Left\n");
                break;
              default:
                break;
              }
            };
            continue;
        }

        // if backspace

            c3 = getchar();
            if (c2 == 0x5b) {
              switch (c3) {
              case 0x41:
                printf("Up\n");
                break;
              case 0x42:
                printf("Down\n");
                break;
              case 0x43:
                printf("Right\n");
                break;
              case 0x44:
                printf("Left\n");
                break;
              default:
                break;
              }
            };
            continue;
        }

        // if backspace
        if (c == 0x7f) {
            // go one char left
            printf("\b");
            // overwrite the char with whitespace
            printf(" ");
            // go back to "now removed char position"
            printf("\b");
            continue;
        }

        if (c == 'q') {
            break;
        }
        printf("%c", c);
    }
    printf("\n");
    tcsetattr(0, TCSANOW, &oldtio);

    return 0;
}
*/
