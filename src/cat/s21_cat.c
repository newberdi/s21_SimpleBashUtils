#include "s21_cat.h"

void parse_arguments(int argc, char *argv[], Flags *flags) {
  struct option long_flags[] = {{"number-nonblank", no_argument, NULL, 'b'},
                                {"number", no_argument, NULL, 'n'},
                                {"squeeze-blank", no_argument, NULL, 's'},
                                {0, 0, 0, 0}};
  int opt;
  while ((opt = getopt_long(argc, argv, "beEnstTv", long_flags, 0)) != -1) {
    switch (opt) {
      case 't':
        flags->T = 1;
        flags->v = 1;
        break;
      case 'e':
        flags->E = 1;
        flags->v = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 'b':
        flags->b = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'E':
        flags->E = 1;
        break;
      case 'T':
        flags->T = 1;
        break;
      case '?':
        fprintf(stderr, "Try 'cat --help' for more information.\n");
        exit(1);
        break;
    }
  }
}

void output(Flags flags, int argc, char *argv[]) {
  char symbol;
  int lineNumber = 1;
  int printNumber = 1;
  int numOfEmptyLines = 0;
  FILE *file = NULL;
  for (int i = optind; i < argc; i++) {
    file = fopen(argv[i], "r");
    if (file == NULL) {
      fprintf(stderr, "cat: %s: No such file or directory\n", argv[i]);
      continue;
    }
    while ((symbol = fgetc(file)) != EOF) {
      if (printNumber) {
        if (flags.s && symbol == '\n')
          numOfEmptyLines++;
        else if (flags.s && symbol != '\n')
          numOfEmptyLines = 0;
        if (flags.s && numOfEmptyLines > 1) continue;
        if (!flags.b && flags.n) {
          printf("%6d\t", lineNumber);
          lineNumber++;
        }
        if (flags.b && symbol != '\n') {
          printf("%6d\t", lineNumber);
          lineNumber++;
        }
        printNumber = 0;
      }
      if (flags.v) {
        if (symbol < 0) {
          printf("M-");
          symbol = symbol & 0x7F;
        }
        if (symbol <= 31 && symbol != 9 && symbol != 10) {
          putchar('^');
          symbol += 64;
        } else if (symbol == 127) {
          putchar('^');
          symbol = '?';
        }
      }

      if ((flags.T) && symbol == '\t') {
        printf("^I");
        continue;
      }
      if ((flags.E) && ((symbol == '\n'))) {
        putchar('$');
      }
      if (symbol == '\n') printNumber = 1;
      putchar(symbol);
    }
    fclose(file);
  }
}

int main(int argc, char *argv[]) {
  Flags flags = {0};
  parse_arguments(argc, argv, &flags);
  output(flags, argc, argv);
  return 0;
}
