/*
** microui backend for sokol (sokol_app, sokol_gfx and sokol_gl)
**
** Include the sokol headers first, then in exactly one C file,
** next to MICROUI_IMPLEMENTATION:
**   #define MICROUI_SOKOL_IMPLEMENTATION
**   #include "microui_sokol.h"
*/

#ifndef MICROUI_SOKOL_H
#define MICROUI_SOKOL_H

#include "microui.h"

void mu_sokol_init(mu_Context *ctx);     /* call after sg_setup(), sgl_setup() and mu_init() */
void mu_sokol_shutdown(void);            /* call before sgl_shutdown() */
void mu_sokol_event(mu_Context *ctx, const sapp_event *e);
/* records sokol_gl commands, follow with sgl_draw() inside a pass */
void mu_sokol_render(mu_Context *ctx, int width, int height);

#endif /* MICROUI_SOKOL_H */


#ifdef MICROUI_SOKOL_IMPLEMENTATION

#include "microui_atlas.h"

static struct {
  sg_image image;
  sg_view view;
  sg_sampler sampler;
  sgl_pipeline pipeline;
} mu_sokol;


void mu_sokol_init(mu_Context *ctx) {
  static unsigned char pixels[ATLAS_WIDTH * ATLAS_HEIGHT * 4];
  mu_atlas_rgba(pixels);
  mu_sokol.image = sg_make_image(&(sg_image_desc) {
    .width = ATLAS_WIDTH,
    .height = ATLAS_HEIGHT,
    .data = SG_RANGE(pixels)
  });
  mu_sokol.view = sg_make_view(&(sg_view_desc) { .texture.image = mu_sokol.image });
  mu_sokol.sampler = sg_make_sampler(&(sg_sampler_desc) {
    .min_filter = SG_FILTER_NEAREST,
    .mag_filter = SG_FILTER_NEAREST
  });
  mu_sokol.pipeline = sgl_make_pipeline(&(sg_pipeline_desc) {
    .colors[0].blend = {
      .enabled = true,
      .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
      .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA
    }
  });
  ctx->text_width = mu_atlas_text_width;
  ctx->text_height = mu_atlas_text_height;
}


void mu_sokol_shutdown(void) {
  sgl_destroy_pipeline(mu_sokol.pipeline);
  sg_destroy_sampler(mu_sokol.sampler);
  sg_destroy_view(mu_sokol.view);
  sg_destroy_image(mu_sokol.image);
}


static int mu_sokol_key(sapp_keycode key) {
  switch (key) {
    case SAPP_KEYCODE_LEFT_SHIFT:   case SAPP_KEYCODE_RIGHT_SHIFT:   return MU_KEY_SHIFT;
    case SAPP_KEYCODE_LEFT_CONTROL: case SAPP_KEYCODE_RIGHT_CONTROL: return MU_KEY_CTRL;
    case SAPP_KEYCODE_LEFT_ALT:     case SAPP_KEYCODE_RIGHT_ALT:     return MU_KEY_ALT;
    case SAPP_KEYCODE_ENTER:                                         return MU_KEY_RETURN;
    case SAPP_KEYCODE_BACKSPACE:                                     return MU_KEY_BACKSPACE;
    default:                                                         return 0;
  }
}


void mu_sokol_event(mu_Context *ctx, const sapp_event *e) {
  int b = e->mouse_button == SAPP_MOUSEBUTTON_LEFT   ? MU_MOUSE_LEFT
        : e->mouse_button == SAPP_MOUSEBUTTON_RIGHT  ? MU_MOUSE_RIGHT
        : e->mouse_button == SAPP_MOUSEBUTTON_MIDDLE ? MU_MOUSE_MIDDLE : 0;

  switch (e->type) {
    case SAPP_EVENTTYPE_MOUSE_MOVE:
      mu_input_mousemove(ctx, e->mouse_x, e->mouse_y);
      break;
    case SAPP_EVENTTYPE_MOUSE_DOWN:
      if (b) { mu_input_mousedown(ctx, e->mouse_x, e->mouse_y, b); }
      break;
    case SAPP_EVENTTYPE_MOUSE_UP:
      if (b) { mu_input_mouseup(ctx, e->mouse_x, e->mouse_y, b); }
      break;
    case SAPP_EVENTTYPE_MOUSE_SCROLL:
      mu_input_scroll(ctx, 0, e->scroll_y * -30);
      break;
    case SAPP_EVENTTYPE_KEY_DOWN:
      if (mu_sokol_key(e->key_code)) { mu_input_keydown(ctx, mu_sokol_key(e->key_code)); }
      break;
    case SAPP_EVENTTYPE_KEY_UP:
      if (mu_sokol_key(e->key_code)) { mu_input_keyup(ctx, mu_sokol_key(e->key_code)); }
      break;
    case SAPP_EVENTTYPE_CHAR:
      /* skip control characters and shortcuts */
      if (e->char_code >= 32 && e->char_code != 127
          && !(e->modifiers & (SAPP_MODIFIER_CTRL | SAPP_MODIFIER_SUPER))) {
        mu_atlas_input_codepoint(ctx, e->char_code);
      }
      break;
    default:
      break;
  }
}


static void mu_sokol_quad(mu_Rect dst, mu_Rect src, mu_Color c) {
  float u0 = src.x / (float) ATLAS_WIDTH;
  float v0 = src.y / (float) ATLAS_HEIGHT;
  float u1 = (src.x + src.w) / (float) ATLAS_WIDTH;
  float v1 = (src.y + src.h) / (float) ATLAS_HEIGHT;
  float x0 = dst.x, y0 = dst.y;
  float x1 = dst.x + dst.w, y1 = dst.y + dst.h;

  sgl_c4b(c.r, c.g, c.b, c.a);
  sgl_v2f_t2f(x0, y0, u0, v0);
  sgl_v2f_t2f(x1, y0, u1, v0);
  sgl_v2f_t2f(x1, y1, u1, v1);
  sgl_v2f_t2f(x0, y1, u0, v1);
}


void mu_sokol_render(mu_Context *ctx, int width, int height) {
  sgl_defaults();
  sgl_load_pipeline(mu_sokol.pipeline);
  sgl_enable_texture();
  sgl_texture(mu_sokol.view, mu_sokol.sampler);
  sgl_matrix_mode_projection();
  sgl_ortho(0.0f, width, height, 0.0f, -1.0f, +1.0f);
  sgl_begin_quads();

  mu_Command *cmd = NULL;
  while (mu_next_command(ctx, &cmd)) {
    switch (cmd->type) {
      case MU_COMMAND_TEXT: {
        mu_Rect dst = { cmd->text.pos.x, cmd->text.pos.y, 0, 0 };
        for (const char *p = cmd->text.str; *p; p++) {
          mu_Rect src = mu_atlas_glyph(*p);
          dst.w = src.w;
          dst.h = src.h;
          mu_sokol_quad(dst, src, cmd->text.color);
          dst.x += dst.w;
        }
        break;
      }
      case MU_COMMAND_RECT:
        mu_sokol_quad(cmd->rect.rect, atlas[ATLAS_WHITE], cmd->rect.color);
        break;
      case MU_COMMAND_ICON: {
        mu_Rect src = atlas[cmd->icon.id];
        mu_Rect r = cmd->icon.rect;
        mu_Rect dst = mu_rect(r.x + (r.w - src.w) / 2, r.y + (r.h - src.h) / 2, src.w, src.h);
        mu_sokol_quad(dst, src, cmd->icon.color);
        break;
      }
      case MU_COMMAND_CLIP: {
        mu_Rect r = cmd->clip.rect;
        sgl_end();
        sgl_scissor_rect(r.x, r.y, mu_min(r.w, width), mu_min(r.h, height), true);
        sgl_begin_quads();
        break;
      }
    }
  }

  sgl_end();
}

#endif /* MICROUI_SOKOL_IMPLEMENTATION */
