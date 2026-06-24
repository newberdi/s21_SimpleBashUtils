#ifndef S21_GREP_H
#define S21_GREP_H

#define _GNU_SOURCE

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct patterns {
  char** pattern;
  int pattern_num;
} patterns;

typedef struct flags {
  int e, i, v, c, l, n, h, s, f, o;
} flags;

void open_file(char** argv, patterns pattern, flags flag, int count_files);
int check_count_files(int argc, int optind);
void add_pattern(patterns* pattern, char* template);
void free_patterns(patterns* pattern);
flags parse_flags(patterns* pattern, int argc, char** argv);
void grep(FILE* file, char* filename, patterns pattern, flags* flag,
          int count_files);
void flag_o(char* line, patterns pattern, int count_files, flags* flag,
            char* filename, int line_num);
void flag_f(patterns* pattern, char* filename);
void flag_v(flags* flag, int count_files, int line_num, char* filename,
            char* line);
void flag_c(flags* flag, int line_matches, int count_files, char* filename);

#endif