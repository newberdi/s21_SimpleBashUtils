#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int b;  // (GNU: --number-nonblank) numbers only non-empty lines
  int E;  // -e implies -v (GNU only: -E, without implying -v) + display
          // end-of-line characters as $
  int n;  // (GNU: --number) number all output lines
  int s;  // (GNU: --squeeze-blank) squeeze multiple adjacent blank lines
  int T;  // -t implies -v (GNU: -T, without implying -v) + display tabs as ^I
  int v;  // shows an ASCII ("printable") representation of unprintable and
          // non-ASCII characters
} Flags;

void parse_arguments(int argc, char *argv[], Flags *flags);
void output(Flags flags, int argc, char *argv[]);

#endif