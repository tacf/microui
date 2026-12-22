# make all

CC ?= cc
CFLAGS ?= -std=c11 -Wall -O2 -g
INCLUDES := -I. -Ibackends
COMMON := microui.h backends/microui_atlas.h examples/demo.h


.PHONY: all raylib clean

all: build/raylib

raylib: build/raylib
	./$<

build/raylib: examples/raylib.c backends/microui_raylib.h $(COMMON)
	@mkdir -p build
	$(CC) $(CFLAGS) $(INCLUDES) $< -o $@ $$(pkg-config --cflags --libs raylib) -lm

clean:
	rm -rf build/raylib
