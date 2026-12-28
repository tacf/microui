# make raylib | sokol    build and run one example
# make all               build every example
# make test              check the command list alignment

CC ?= cc
CFLAGS ?= -std=c11 -Wall -O2 -g
INCLUDES := -I. -Ibackends
COMMON := microui.h backends/microui_atlas.h examples/demo.h

SOKOL_DIR ?= build/sokol
SOKOL_REV := 09558a10
SOKOL_LIBS := -lGL -lX11 -lXi -lXcursor -ldl -lpthread -lm
SOKOL_DEFS := -DSOKOL_GLCORE -D_GNU_SOURCE

.PHONY: all raylib sokol test clean

all: build/raylib build/sokol-demo

raylib: build/raylib
	./$<

sokol: build/sokol-demo
	./$<

test: build/command-alignment
	./$<

build/command-alignment: tests/command_alignment.c microui.h
	@mkdir -p build
	$(CC) $(CFLAGS) -fsanitize=undefined $(INCLUDES) $< -o $@

build/raylib: examples/raylib.c backends/microui_raylib.h $(COMMON)
	@mkdir -p build
	$(CC) $(CFLAGS) $(INCLUDES) $< -o $@ $$(pkg-config --cflags --libs raylib) -lm

build/sokol-demo: examples/sokol.c examples/sokol_impl.c backends/microui_sokol.h $(COMMON) | $(SOKOL_DIR)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SOKOL_DEFS) $(INCLUDES) -isystem $(SOKOL_DIR) examples/sokol.c examples/sokol_impl.c -o $@ $(SOKOL_LIBS)

build/sokol:
	git clone https://github.com/floooh/sokol $@
	git -C $@ checkout -q $(SOKOL_REV)

clean:
	rm -rf build/raylib build/sokol-demo build/command-alignment
