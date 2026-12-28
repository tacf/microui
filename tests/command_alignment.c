/*
 *
 * Ensure proper aligment of command list(mu_stack).
 *
 * On 64bit machine rect cmd is already misaligned 4bytes instead of 8.
 * Additionally mu_label can have arbitrary lenght of text so it can make the
 * stack go misaligned. This is mainly because of the use of char[1] which gets
 * resized. We could go with a pointer here but there's also the off chance that
 * the stack itself starts misaligned. Thus the solution implemented handles
 * both cases.
 *
 * The downside of the fix is that base.size is now the bytes rounded(aligned).
 * So this is a difference that can be seen by the callers as they pass one size
 * and receive a possibly bigger (aligned) one.
 */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MICROUI_IMPLEMENTATION
#include "../microui.h"

struct probe {
  char c;
  mu_Command cmd;
};
#define ALIGNMENT offsetof(struct probe, cmd)

static int text_width(mu_Font font, const char *text, int len) {
  (void) font;
  return 8 * (len < 0 ? (int) strlen(text) : len);
}

static int text_height(mu_Font font) {
  (void) font;
  return 16;
}

int main(void) {
  static const char *names[] = { "?", "jump", "clip", "rect", "text", "icon" };
  mu_Context *ctx            = malloc(sizeof(*ctx));
  mu_Command *cmd            = NULL;

  int i, total = 0, labels = 0, misaligned = 0;
  int width = -1, checked = 1;
  size_t base;
  char label[33];

  if (!ctx)
    return 1;

  mu_init(ctx);
  ctx->text_width  = text_width;
  ctx->text_height = text_height;

  mu_begin(ctx);
  if (mu_begin_window(ctx, "Alignment", mu_rect(0, 0, 400, 2000))) {
    mu_layout_row(ctx, 1, &width, 0);

    for (i = 1; i <= 32; i++) {
      memset(label, 'a', i);
      label[i] = '\0';

      mu_label(ctx, label);
      mu_checkbox(ctx, label, &checked);
    }

    mu_end_window(ctx);
  }
  mu_end(ctx);

  base = (size_t) ctx->command_list.items % ALIGNMENT;
  printf("required alignment %d, command list starts at offset %d\n",
    (int) ALIGNMENT, (int) base);

  while (mu_next_command(ctx, &cmd)) {
    size_t offset = (size_t) cmd % ALIGNMENT;
    int type;

    /* memcpy, so that this check does not depend on the alignment */
    memcpy(&type, cmd, sizeof(type));
    total++;

    if (offset) {

      if (misaligned++ < 8) {
        printf("misaligned %s command at %p, offset %d\n", names[type],
          (void *) cmd, (int) offset);
      }

    } else if (type == MU_COMMAND_TEXT && cmd->text.str[0] == 'a') {
      labels++;
    }
  }

  printf("%d of %d commands are misaligned\n", misaligned, total);
  free(ctx);

  if (base || misaligned)
    return 1;

  if (labels != 64) {
    printf("expected 64 labels, found %d\n", labels);
    return 1;
  }

  return 0;
}
