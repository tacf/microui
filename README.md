# ![microui](https://user-images.githubusercontent.com/3920290/75171571-be83c500-5723-11ea-8a50-504cc2ae1109.png)

> microui *Continued*

A *tiny*, portable, immediate-mode UI library written in ANSI C

## Features

* Tiny: around `1500 sloc` of ANSI C (Single header library)
* Works within a fixed-sized memory region: no additional memory is allocated
* Built-in controls: window, scrollable panel, button, slider, textbox, label,
  checkbox, wordwrapped text
* Works with any rendering system that can draw rectangles and text
* Designed to allow the user to easily add custom controls
* Simple layout system

### New Features 3.X

* Single header library
* Pre-made backend samples
  * [Raylib](https://github.com/raysan5/raylib/)
  * [Sokol](https://github.com/floooh/sokol)

## Example

![example](https://user-images.githubusercontent.com/3920290/75187058-2b598800-5741-11ea-9358-38caf59f8791.png)

```c
if (mu_begin_window(ctx, "My Window", mu_rect(10, 10, 140, 86))) {
  mu_layout_row(ctx, 2, (int[]) { 60, -1 }, 0);

  mu_label(ctx, "First:");
  if (mu_button(ctx, "Button1")) {
    printf("Button1 pressed\n");
  }

  mu_label(ctx, "Second:");
  if (mu_button(ctx, "Button2")) {
    mu_open_popup(ctx, "My Popup");
  }

  if (mu_begin_popup(ctx, "My Popup")) {
    mu_label(ctx, "Hello world!");
    mu_end_popup(ctx);
  }

  mu_end_window(ctx);
}
```

## Screenshot

![screenshot](https://user-images.githubusercontent.com/3920290/75188642-63ae9580-5744-11ea-9eee-d753ff5c0aa7.png)

[**Browser Demo**](https://floooh.github.io/sokol-html5/sgl-microui-sapp.html)

## Usage

microui is a single header library. Define `MICROUI_IMPLEMENTATION` in exactly
one C file before including it:

```c
#define MICROUI_IMPLEMENTATION
#include "microui.h"
```

* See [`doc/usage.md`](doc/usage.md) for usage instructions
* See the [`examples`](examples) directory for usage examples

## Backends

Ready made renderer and input backends live in [`backends`](backends). Each one
is enabled by its own define.

| Backend | Header             | Define                           |
|---------|--------------------|----------------------------------|
| raylib  | `microui_raylib.h` | `MICROUI_RAYLIB_IMPLEMENTATION`  |
| sokol   | `microui_sokol.h`  | `MICROUI_SOKOL_IMPLEMENTATION`   |

## Examples

```sh
make raylib
make sokol
```

raylib is found through `pkg-config`. sokol is cloned into `build/` on
first use, or point to a local copy with `make sokol SOKOL_DIR=/path/to/sokol`.
The sokol example targets Linux with OpenGL.

## C3 Specific Build (for migration testing) 

Parts of the library are also available in [C3](https://c3-lang.org). Add `C3=1`
to use them in the examples:

```sh
make raylib C3=1
make c3-test
```

The compiler is fetched into `build/` on first use, or point to a local copy
with `C3C=/path/to/c3c`. See [`doc/c3-migration.md`](doc/c3-migration.md) for the
migration guide.

## Notes

The library expects the user to provide input and handle the resultant drawing
commands, the core header does not do any drawing itself.

## Contributing

The library is designed to be lightweight, providing a foundation to which you
can easily add custom controls and UI elements; pull requests adding additional
features will likely not be merged. Bug reports are welcome.

## License

This library is free software; you can redistribute it and/or modify it under
the terms of the MIT license. See [LICENSE](LICENSE) for details.
