# make raylib | sokol    build and run one example
# make all               build every example
# make <target> C3=1     same, using the parts ported to C3
# make c3-test           run the C3 unit tests
# make c3c               fetch the pinned C3 compiler

CC ?= cc
CFLAGS ?= -std=c11 -Wall -O2 -g
INCLUDES := -I. -Ibackends
COMMON := microui.h backends/microui_atlas.h examples/demo.h

SOKOL_DIR ?= build/sokol
SOKOL_REV := 09558a10
SOKOL_LIBS := -lGL -lX11 -lXi -lXcursor -ldl -lpthread -lm
SOKOL_DEFS := -DSOKOL_GLCORE -D_GNU_SOURCE

# pinned C3 release, set C3C to use another compiler
C3_VERSION := 0.8.7
C3_DIR := build/c3-$(C3_VERSION)
C3_URL := https://github.com/c3lang/c3c/releases/download/v$(C3_VERSION)
C3C ?= $(C3_DIR)/c3c
C3_SRC := c3/geometry.c3
C3_TEST := c3/geometry_test.c3
C3_LIB := build/libmicroui_c3.a

C3_ARCHIVE := c3-linux.tar.gz
C3_SHA256 := 97b06a58b980da272911ced271660174b61a712644fdf725f83e5d1d74c22a5b

# C3=1 builds get their own binaries
ifeq ($(C3),1)
  SUFFIX := -c3
  DEFS := -DMICROUI_C3
  LIB := $(C3_LIB)
endif

RAYLIB_BIN := build/raylib$(SUFFIX)
SOKOL_BIN := build/sokol-demo$(SUFFIX)

.DELETE_ON_ERROR:
.PHONY: all raylib sokol c3c c3-test clean

all: $(RAYLIB_BIN) $(SOKOL_BIN)

raylib: $(RAYLIB_BIN)
	./$<

sokol: $(SOKOL_BIN)
	./$<

$(RAYLIB_BIN): examples/raylib.c backends/microui_raylib.h $(COMMON) $(LIB)
	@mkdir -p build
	$(CC) $(CFLAGS) $(DEFS) $(INCLUDES) $< $(LIB) -o $@ $$(pkg-config --cflags --libs raylib) -lm

$(SOKOL_BIN): examples/sokol.c examples/sokol_impl.c backends/microui_sokol.h $(COMMON) $(LIB) | $(SOKOL_DIR)
	@mkdir -p build
	$(CC) $(CFLAGS) $(DEFS) $(SOKOL_DEFS) $(INCLUDES) -isystem $(SOKOL_DIR) examples/sokol.c examples/sokol_impl.c $(LIB) -o $@ $(SOKOL_LIBS)

build/sokol:
	git clone https://github.com/floooh/sokol $@
	git -C $@ checkout -q $(SOKOL_REV)

c3c: $(C3C)

c3-test: $(C3C)
	@mkdir -p build
	$(C3C) compile-test $(C3_SRC) $(C3_TEST) --output-dir build -o c3-test

$(C3_LIB): $(C3_SRC) | $(C3C)
	@mkdir -p build
	$(C3C) static-lib $(C3_SRC) -O2 --emit-stdlib=no --no-headers -o $(@:.a=)

$(C3_DIR)/c3c:
	$(if $(C3_ARCHIVE),,$(error no pinned C3 build for $(C3_HOST), set C3C=/path/to/c3c))
	@mkdir -p $(C3_DIR)
	curl -fL -o $(C3_DIR)/$(C3_ARCHIVE) $(C3_URL)/$(C3_ARCHIVE)
	cd $(C3_DIR) && echo "$(C3_SHA256)  $(C3_ARCHIVE)" | sha256sum -c -
	tar -xf $(C3_DIR)/$(C3_ARCHIVE) -C $(C3_DIR) --strip-components=1

clean:
	rm -rf build/raylib build/sokol-demo build/raylib-c3 build/sokol-demo-c3 build/c3-test build/libmicroui_c3.a
