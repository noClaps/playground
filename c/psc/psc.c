#include <ctype.h>
#include <math.h>
#include <ptrcheck.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int charset(const char *__counted_by(len) password, const size_t len) {
  int total_charset = 0;

  bool has_upper = false;
  bool has_lower = false;
  bool has_number = false;
  bool has_special = false;

  for (size_t i = 0; i < len; i++) {
    if (isupper(password[i])) {
      has_upper = true;
      continue;
    }
    if (islower(password[i])) {
      has_lower = true;
      continue;
    }
    if (isdigit(password[i])) {
      has_number = true;
      continue;
    }
    if (!isalnum(password[i])) {
      has_special = true;
      continue;
    }
  }

  if (has_upper) {
    printf("\x1b[32m✓ Has uppercase\x1b[0m\n");
    total_charset += 26;
  } else {
    printf("\x1b[31m✕ does not have uppercase\x1b[0m\n");
  }
  if (has_lower) {
    printf("\x1b[32m✓ Has lowercase\x1b[0m\n");
    total_charset += 26;
  } else {
    printf("\x1b[31m✕ does not have lowercase\x1b[0m\n");
  }
  if (has_number) {
    printf("\x1b[32m✓ Has numbers\x1b[0m\n");
    total_charset += 10;
  } else {
    printf("\x1b[31m✕ does not have numbers\x1b[0m\n");
  }
  if (has_special) {
    printf("\x1b[32m✓ Has special characters\x1b[0m\n");
    total_charset += 33;
  } else {
    printf("\x1b[31m✕ does not have special characters\x1b[0m\n");
  }

  return total_charset;
}

char *rating(const double entropy) {
  if (entropy < 20 || isnan(entropy))
    return "\x1b[31mVery weak\x1b[0m";
  if (entropy < 40)
    return "\x1b[35mWeak\x1b[0m";
  if (entropy < 60)
    return "\x1b[33mOkay\x1b[0m";
  if (entropy < 80)
    return "\x1b[32mStrong\x1b[0m";
  return "\x1b[34mVery strong\x1b[0m";
}

int main(const int argc, const char **__counted_by(argc) argv) {
  if (argc < 2) {
    fprintf(stderr,
            "Missing required argument: <password>\n"
            "See %s --help for more information\n",
            argv[0]);
    return 1;
  }

  for (int i = 1; i < argc; i++) {
    if (strncmp(argv[i], "-h", 3) == 0 || strncmp(argv[i], "--help", 7) == 0) {
      printf("Usage: %s <password>\n"
             "\n"
             "A command line tool to check the strength of a password.\n"
             "\n"
             "Arguments:\n"
             "  <password>    The password to check the strength of.\n"
             "\n"
             "Options:\n"
             "  -h, --help    Show help information.\n",
             argv[0]);
      return 0;
    }
  }

  const size_t password_len = strlen(argv[1]);
  const char *password = __null_terminated_to_indexable(argv[1]);

  const int total_charset = charset(password, password_len);
  const double entropy = password_len * log2(total_charset);
  const char *pwd_rating = rating(entropy);

  printf("Password entropy: %f\n"
         "Password rating: %s\n",
         entropy, pwd_rating);
}
