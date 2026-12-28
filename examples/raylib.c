#include <stdlib.h>

#define MICROUI_IMPLEMENTATION
#include "../microui.h"
#define MICROUI_RAYLIB_IMPLEMENTATION
#include "demo.h"
#include "microui_raylib.h"


int main(void) {
  SetTraceLogLevel(LOG_WARNING);
  InitWindow(800, 600, "microui raylib");
  if (!IsWindowReady()) { return EXIT_FAILURE; }
  SetExitKey(KEY_NULL);
  SetTargetFPS(60);

  mu_Context *ctx = malloc(sizeof(mu_Context));
  mu_init(ctx);
  mu_raylib_init(ctx);

  while (!WindowShouldClose()) {
    mu_raylib_input(ctx);
    process_frame(ctx);

    BeginDrawing();
    ClearBackground((Color){ bg[0], bg[1], bg[2], 255 });
    mu_raylib_render(ctx);
    EndDrawing();
  }

  mu_raylib_shutdown();
  CloseWindow();
  free(ctx);
  return 0;
}
