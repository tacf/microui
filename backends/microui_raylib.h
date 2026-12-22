/*
** microui backend for raylib
**
** In exactly one C file, next to MICROUI_IMPLEMENTATION:
**   #define MICROUI_RAYLIB_IMPLEMENTATION
**   #include "microui_raylib.h"
*/

#ifndef MICROUI_RAYLIB_H
#define MICROUI_RAYLIB_H

#include <raylib.h>
#include "microui.h"

void mu_raylib_init(mu_Context *ctx);    /* call after InitWindow() and mu_init() */
void mu_raylib_shutdown(void);
void mu_raylib_input(mu_Context *ctx);   /* call once per frame, before mu_begin() */
void mu_raylib_render(mu_Context *ctx);  /* call between BeginDrawing() and EndDrawing() */

#endif /* MICROUI_RAYLIB_H */


#ifdef MICROUI_RAYLIB_IMPLEMENTATION

#include "microui_atlas.h"

static Texture2D mu_raylib_atlas;


void mu_raylib_init(mu_Context *ctx) {
  static unsigned char pixels[ATLAS_WIDTH * ATLAS_HEIGHT * 4];
  mu_atlas_rgba(pixels);
  Image img = {
    .data = pixels, .width = ATLAS_WIDTH, .height = ATLAS_HEIGHT,
    .mipmaps = 1, .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
  };
  mu_raylib_atlas = LoadTextureFromImage(img);
  ctx->text_width = mu_atlas_text_width;
  ctx->text_height = mu_atlas_text_height;
}


void mu_raylib_shutdown(void) {
  UnloadTexture(mu_raylib_atlas);
}


void mu_raylib_input(mu_Context *ctx) {
  static const struct { int rl, mu; } buttons[] = {
    { MOUSE_BUTTON_LEFT,   MU_MOUSE_LEFT   },
    { MOUSE_BUTTON_RIGHT,  MU_MOUSE_RIGHT  },
    { MOUSE_BUTTON_MIDDLE, MU_MOUSE_MIDDLE },
  };
  static const struct { int rl, mu; } keys[] = {
    { KEY_LEFT_SHIFT,   MU_KEY_SHIFT     },
    { KEY_RIGHT_SHIFT,  MU_KEY_SHIFT     },
    { KEY_LEFT_CONTROL, MU_KEY_CTRL      },
    { KEY_RIGHT_CONTROL, MU_KEY_CTRL     },
    { KEY_LEFT_ALT,     MU_KEY_ALT       },
    { KEY_RIGHT_ALT,    MU_KEY_ALT       },
    { KEY_ENTER,        MU_KEY_RETURN    },
    { KEY_BACKSPACE,    MU_KEY_BACKSPACE },
  };

  int x = GetMouseX(), y = GetMouseY();
  mu_input_mousemove(ctx, x, y);

  float wheel = GetMouseWheelMoveV().y;
  if (wheel != 0) { mu_input_scroll(ctx, 0, wheel * -30); }

  for (int i = 0; i < (int) (sizeof(buttons) / sizeof(*buttons)); i++) {
    if (IsMouseButtonPressed(buttons[i].rl))  { mu_input_mousedown(ctx, x, y, buttons[i].mu); }
    if (IsMouseButtonReleased(buttons[i].rl)) { mu_input_mouseup(ctx, x, y, buttons[i].mu); }
  }

  for (int i = 0; i < (int) (sizeof(keys) / sizeof(*keys)); i++) {
    if (IsKeyPressed(keys[i].rl) || IsKeyPressedRepeat(keys[i].rl)) {
      mu_input_keydown(ctx, keys[i].mu);
    }
    if (IsKeyReleased(keys[i].rl)) { mu_input_keyup(ctx, keys[i].mu); }
  }

  for (int cp = GetCharPressed(); cp; cp = GetCharPressed()) {
    mu_atlas_input_codepoint(ctx, cp);
  }
}


static void mu_raylib_quad(mu_Rect src, int x, int y, mu_Color c) {
  Rectangle r = { src.x, src.y, src.w, src.h };
  DrawTextureRec(mu_raylib_atlas, r, (Vector2) { x, y }, (Color) { c.r, c.g, c.b, c.a });
}


void mu_raylib_render(mu_Context *ctx) {
  mu_Command *cmd = NULL;
  while (mu_next_command(ctx, &cmd)) {
    switch (cmd->type) {
      case MU_COMMAND_TEXT: {
        int x = cmd->text.pos.x;
        for (const char *p = cmd->text.str; *p; p++) {
          mu_Rect src = mu_atlas_glyph(*p);
          mu_raylib_quad(src, x, cmd->text.pos.y, cmd->text.color);
          x += src.w;
        }
        break;
      }
      case MU_COMMAND_RECT: {
        mu_Rect r = cmd->rect.rect;
        mu_Color c = cmd->rect.color;
        DrawRectangle(r.x, r.y, r.w, r.h, (Color) { c.r, c.g, c.b, c.a });
        break;
      }
      case MU_COMMAND_ICON: {
        mu_Rect src = atlas[cmd->icon.id];
        mu_Rect r = cmd->icon.rect;
        mu_raylib_quad(src, r.x + (r.w - src.w) / 2, r.y + (r.h - src.h) / 2, cmd->icon.color);
        break;
      }
      case MU_COMMAND_CLIP: {
        mu_Rect r = cmd->clip.rect;
        EndScissorMode();
        BeginScissorMode(r.x, r.y, mu_min(r.w, GetScreenWidth()), mu_min(r.h, GetScreenHeight()));
        break;
      }
    }
  }
  EndScissorMode();
}

#endif /* MICROUI_RAYLIB_IMPLEMENTATION */
