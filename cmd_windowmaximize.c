
#include "xdo_cmd.h"

int cmd_windowmaximize(context_t *context) {
  int ret = 0;
  int has_error = 0;

  char *cmd = *context->argv;
  const char *window_arg = "%1";

  unsigned long action = _NET_WM_STATE_ADD;
  bool x = true;
  bool y = true;

  static struct option longopts[] = {
    {"horz",   no_argument, NULL, 'x'},
    {"vert",   no_argument, NULL, 'y'},
    {"remove", no_argument, NULL, 'r'},
    {"toggle", no_argument, NULL, 't'},
    {"help",   no_argument, NULL, 'h'},
    {0, 0, 0, 0},
  };
  static const char *usage =
          "Usage: %s [options] [window=%1]\n"
            HELP_SEE_WINDOW_STACK
            "--horz - horizontal only\n"
            "--vert - vertical only\n"
            "--remove - unmaximize\n"
            "--toggle - toggle maximize\n";

  int c;
  while ((c = getopt_long_only(context->argc, context->argv, "+hxyrt",
                               longopts, NULL)) != -1) {
    switch (c) {
      case 'x':
        y = false;
        break;
      case 'y':
        x = false;
        break;
      case 'r':
        action = _NET_WM_STATE_REMOVE;
        break;
      case 't':
        action = _NET_WM_STATE_TOGGLE;
        break;
      case 'h':
        printf(usage, cmd);
        consume_args(context, context->argc);
        return EXIT_SUCCESS;
      default:
        fprintf(stderr, usage, cmd);
        return EXIT_FAILURE;
    }
  }

  consume_args(context, optind);

  if (!(x || y)) {
    fprintf(stderr, usage, cmd);
    return EXIT_FAILURE;
  }

  if (!window_get_arg(context, 0, 0, &window_arg)) {
    fprintf(stderr, usage, cmd);
    return EXIT_FAILURE;
  }

  window_each(context, window_arg, {
    ret = xdo_maximize_window(context->xdo, window, action, x, y);
    if (ret) {
      has_error = 1;
      fprintf(stderr, "xdo_maximize_window reported an error on window %ld\n",
              window);
    }
  }); /* window_each(...) */

  return has_error;
} /* int cmd_windowmaximize(context_t *) */
