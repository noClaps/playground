#include <ptrcheck.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(const int argc, const char **__counted_by(argc) argv) {
  bool is_int = false;
  bool coin = false;
  double min = 0.0;
  double max = 1.0;

  const char *pos[2] = {};
  size_t n = 0;

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
      printf("Usage: %s [-i] [min|max] [max]\n"
             "       %s --coin\n"
             "\n"
             "A command line tool to generate random numbers.\n"
             "\n"
             "Arguments:\n"
             "  [min|max]   The minimum value for the random number generator. "
             "If only one\n"
             "              argument is provided, it is set to be the max. "
             "(default: 0.0)\n"
             "  [max]       The maximum value for the random number generator. "
             "(default: 1.0)\n"
             "\n"
             "Options:\n"
             "  -i          Should the output be an integer?\n"
             "  -c, --coin  Flip a coin instead of generating a number.\n"
             "  -h, --help  Show help information.\n",
             argv[0], argv[0]);
      return 0;
    }
    if (strcmp(argv[i], "-i") == 0) {
      is_int = true;
      continue;
    }
    if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--coin") == 0) {
      coin = true;
      continue;
    }

    if (n == 2) {
      fprintf(stderr,
              "Unexpected argument: %s\n"
              "See %s --help for more information.\n",
              argv[i], argv[0]);
      return 1;
    }
    pos[n] = argv[i];
    n++;
  }

  if (is_int && coin) {
    fprintf(stderr, "-i and --coin cannot both be active at the same time\n");
    return 1;
  } else if (coin && n > 0) {
    fprintf(stderr, "Cannot pass arguments with --coin\n");
    return 1;
  }

  if (n == 1) {
    max = atof(pos[0]);
  } else if (n == 2) {
    min = atof(pos[0]);
    max = atof(pos[1]);
  }
  if (min > max) {
    double temp = max;
    max = min;
    min = temp;
  }

  if (coin) {
    uint32_t rand = arc4random_uniform(2);
    printf("%s\n", rand == 0 ? "Heads" : "Tails");
    return 0;
  }
  if (is_int) {
    int64_t imin = (int64_t)min;
    int64_t imax = (int64_t)max;
    int64_t rand = imin + arc4random_uniform(imax + 1 - imin);
    printf("%lld\n", rand);
    return 0;
  }
  double rand = (double)arc4random() / UINT32_MAX * (max - min) + min;
  printf("%f\n", rand);
}
