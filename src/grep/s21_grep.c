#include "s21_grep.h"

flags parse_flags(patterns* pattern, int argc, char** argv) {
  flags flag = {0};

  int option = 0;
  while ((option = getopt_long(argc, argv, "e:ivclnhsf:o", 0, 0)) != -1) {
    switch (option) {
      case 'e':
        flag.e = 1;
        add_pattern(pattern, optarg);
        break;
      case 'i':
        flag.i = REG_ICASE;
        break;
      case 'v':
        flag.v = 1;
        break;
      case 'c':
        flag.c = 1;
        break;
      case 'l':
        flag.l = 1;
        break;
      case 'n':
        flag.n = 1;
        break;
      case 'h':
        flag.h = 1;
        break;
      case 's':
        flag.s = 1;
        break;
      case 'f':
        flag.f = 1;
        flag_f(pattern, optarg);
        break;
      case 'o':
        flag.o = 1;
        break;
      default:
        fprintf(stderr,
                "Usage: ./s21_grep [-ivclnhso] [-e TEMPLATE] [-f FILENAME] "
                "[FILENAME]\n");
        exit(1);
    }
  }
  if (!flag.f && !flag.e &&
      argv[optind] != NULL) {  // next non-flag argument is pattern
    add_pattern(pattern, argv[optind]);
    optind++;
  }
  return flag;
}

int check_count_files(int argc, int optind) {
  int count = 0;
  while (optind + count < argc) {
    count++;
  }
  return count;
}

void add_pattern(patterns* pattern, char* template) {
  if (pattern != NULL) {
    (pattern->pattern_num)++;
    if (pattern->pattern_num == 1) {
      pattern->pattern = calloc(pattern->pattern_num, sizeof(char*));
    } else {
      pattern->pattern =
          realloc(pattern->pattern, sizeof(char*) * pattern->pattern_num);
    }
    pattern->pattern[(pattern->pattern_num) - 1] =
        calloc(strlen(template) + 1, sizeof(char));  // +1 for null terminator
    strcpy(pattern->pattern[pattern->pattern_num - 1], template);
  }
}

void free_patterns(patterns* pattern) {
  for (int i = 0; i < pattern->pattern_num; i++) {
    free(pattern->pattern[i]);
  }
  free(pattern->pattern);
}

void flag_f(patterns* pattern, char* filename) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "./s21_grep: %s: No such file or directory\n", filename);
    exit(1);
  }

  char* line = NULL;
  size_t length = 0;
  while (getline(&line, &length, file) != -1) {
    if (line) {
      if (line[strlen(line) - 1] == '\n') line[strlen(line) - 1] = '\0';
    }
    add_pattern(pattern, line);
  }

  free(line);
  fclose(file);
}

void flag_o(char* line, patterns pattern, int count_files, flags* flag,
            char* filename, int line_num) {
  int offset = 0;
  int opening = 0;
  int ending = 0;
  int count_matches;
  do {
    count_matches = 0;
    for (int i = 0; i < pattern.pattern_num; i++) {
      regex_t regex;
      regmatch_t pmatch;
      regcomp(&regex, pattern.pattern[i], REG_EXTENDED | flag->i);
      if (regexec(&regex, line + offset, 1, &pmatch, 0) == 0) {
        count_matches++;
        if (count_matches == 1 || (opening > pmatch.rm_so) ||
            (opening == pmatch.rm_so && ending < pmatch.rm_eo)) {
          opening = pmatch.rm_so;
          ending = pmatch.rm_eo;
        }
      }
      regfree(&regex);
    }
    if (count_matches) {
      if (!flag->h && (count_files > 1)) printf("%s:", filename);
      if (flag->n) printf("%d:", line_num);
      printf("%.*s\n", (ending - opening), line + offset + opening);
    }
    offset += ending;
  } while (count_matches);
}

void flag_v(flags* flag, int count_files, int line_num, char* filename,
            char* line) {
  if ((count_files > 1) && !flag->h && !flag->c && !flag->l && !flag->o)
    printf("%s:", filename);
  if (flag->n && !flag->l && !flag->c && !flag->o) printf("%d:", line_num);
  if (!flag->l && !flag->c && !flag->o) printf("%s", line);
}

void flag_c(flags* flag, int line_matches, int count_files, char* filename) {
  if (flag->l && line_matches) printf("%s\n", filename);
  if ((count_files > 1) && !flag->h && !flag->l) printf("%s:", filename);
  if (!flag->l) printf("%d\n", line_matches);
}

void grep(FILE* file, char* filename, patterns pattern, flags* flag,
          int count_files) {
  regex_t regex;
  char* line = NULL;
  size_t length = 0;
  regmatch_t pmatch = {0};
  int line_matches = 0;
  int line_num = 1;
  while (getline(&line, &length, file) != -1) {
    int pattern_v = 0;
    for (int i = 0; i < pattern.pattern_num; i++) {
      if (regcomp(&regex, pattern.pattern[i], REG_EXTENDED | flag->i) == 0) {
        int has_match = 0;
        int result = regexec(&regex, line, 1, &pmatch, 0);
        if (strchr(line, '\n') == NULL) strcat(line, "\n");
        if (result == 0 && flag->v) pattern_v = 1;
        if (result == 0 && !flag->v) has_match = 1;
        if (has_match && !flag->c && !flag->l && !flag->v) {
          if (!flag->o) {
            if (!flag->h && (count_files > 1)) printf("%s:", filename);
            if (flag->n) printf("%d:", line_num);
            printf("%s", line);
          } else {
            flag_o(line, pattern, count_files, flag, filename, line_num);
          }
        }
        if (strcmp(line, "\n") != 0) {
          line_matches += has_match;
        }
        regfree(&regex);
        if (has_match) break;
      }
    }

    if (!pattern_v && flag->v) {
      line_matches++;
      flag_v(flag, count_files, line_num, filename, line);
    }
    line_num++;
  }
  free(line);

  if (flag->c) {
    flag_c(flag, line_matches, count_files, filename);
  }
  if (flag->l && !flag->c && line_matches) printf("%s\n", filename);
}

void open_file(char** argv, patterns pattern, flags flag, int count_files) {
  FILE* file = fopen(argv[optind], "r");
  if (file) {
    if (pattern.pattern_num) {
      grep(file, argv[optind], pattern, &flag, count_files);
      fclose(file);
    }
  } else if (!flag.s) {
    fprintf(stderr, "./s21_grep: %s: No such file or directory\n",
            argv[optind]);
  }
}

int main(int argc, char** argv) {
  patterns pattern = {NULL, 0};
  flags flag = parse_flags(&pattern, argc, argv);
  int count_files = check_count_files(argc, optind);
  while (argv[optind] != NULL) {
    open_file(argv, pattern, flag, count_files);
    optind++;
  }
  free_patterns(&pattern);
  return 0;
}