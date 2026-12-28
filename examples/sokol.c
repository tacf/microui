#include <stdlib.h>

#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_glue.h"
#include "sokol_log.h"
#include "util/sokol_gl.h"

#define MICROUI_IMPLEMENTATION
#include "microui.h"
#define MICROUI_SOKOL_IMPLEMENTATION
#include "demo.h"
#include "microui_sokol.h"

static mu_Context *ctx;


static void init(void) {
  sg_setup(&(sg_desc){ .environment = sglue_environment(), .logger.func = slog_func });
  sgl_setup(&(sgl_desc_t){ .logger.func = slog_func });
  ctx = malloc(sizeof(mu_Context));
  mu_init(ctx);
  mu_sokol_init(ctx);
}


static void frame(void) {
  process_frame(ctx);
  mu_sokol_render(ctx, sapp_width(), sapp_height());

  sg_begin_pass(&(sg_pass){
    .action.colors[0] = {
      .load_action = SG_LOADACTION_CLEAR,
      .clear_value = { bg[0] / 255.0f, bg[1] / 255.0f, bg[2] / 255.0f, 1.0f } },
    .swapchain = sglue_swapchain() });
  sgl_draw();
  sg_end_pass();
  sg_commit();
}


static void event(const sapp_event *e) {
  mu_sokol_event(ctx, e);
}


static void cleanup(void) {
  mu_sokol_shutdown();
  sgl_shutdown();
  sg_shutdown();
  free(ctx);
}


sapp_desc sokol_main(int argc, char **argv) {
  (void) argc;
  (void) argv;
  return (sapp_desc){
    .init_cb      = init,
    .frame_cb     = frame,
    .event_cb     = event,
    .cleanup_cb   = cleanup,
    .width        = 800,
    .height       = 600,
    .window_title = "microui sokol",
    .logger.func  = slog_func
  };
}
