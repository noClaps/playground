#include <ctype.h>
#include <ptrcheck.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

char *generate_password(uint64_t length, const char *separator) {
  char *password = calloc(length + 1, sizeof(char));

  for (uint64_t i = 0; i < length; i++) {
    if (i % 6 == 0 && i != length - 1 && i > 0) {
      strlcat(password, separator, length + 1);
      i += strlen(separator) - 1;
      continue;
    }

    uint64_t rand_int = arc4random_uniform(length);
    uint64_t now = time(NULL) * rand_int;

    char *__null_terminated now_str;
    asprintf(&now_str, "%llu", now);

    char *__null_terminated salt;
    asprintf(&salt, "%02x", arc4random_uniform(256));

    const char *__null_terminated buf = crypt(now_str, salt);

    char *hash = calloc(128, sizeof(char));
    strlcpy(hash, buf, 128);
    size_t hash_len = strlen(__unsafe_null_terminated_from_indexable(hash));

    uint64_t rand_index = arc4random_uniform(hash_len);
    password[i] = hash[rand_index];
  }

  for (uint64_t i = 0; i < length; i++) {

    uint64_t rand_index = arc4random_uniform(length > 1 ? length : 1);
    char rand_char = password[rand_index];
    password[rand_index] =
        islower(rand_char) ? toupper(rand_char) : tolower(rand_char);
  }

  return password;
}

int main(const int argc, const char **__counted_by(argc) argv) {
  const char *__null_terminated separator = "-";
  uint64_t length = 0;
  bool got_length = false;

  bool skip = false;

  for (int i = 1; i < argc; i++) {
    if (skip) {
      skip = false;
      continue;
    }
    if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
      printf("Usage: %s <length> [-s <separator>]\n"
             "\n"
             "A command line tool to generate passwords of a given length\n"
             "\n"
             "Arguments:\n"
             "  <length>    The length of the password to generate.\n"
             "\n"
             "Options:\n"
             "  -s          The separator for blocks in the password (default: "
             "-)\n"
             "  -h, --help  Show help information.\n",
             argv[0]);
      return 0;
    }
    if (strcmp(argv[i], "-s") == 0) {
      separator = argv[i + 1];
      skip = true;
      continue;
    }
    if (got_length) {
      fprintf(stderr,
              "Unexpected argument: %s\n"
              "See %s --help for more information.\n",
              argv[i], argv[0]);
      return 1;
    }
    length = atoll(argv[i]);
    got_length = true;
    continue;
  }

  if (!got_length) {
    fprintf(stderr,
            "Missing required argument: <length>\n"
            "See %s --help for more information\n",
            argv[0]);
    return 1;
  }

  char *password = generate_password(length, separator);
  printf("%s", password);
}
