OBNC ?= obnc
CC ?= cc
AR ?= ar
PKG_CONFIG ?= pkg-config

OBNC_PATH := $(shell command -v $(OBNC))
OBNC_PREFIX := $(shell dirname "$$(dirname "$(OBNC_PATH)")")
OBNC_COMPILE ?= $(if $(OBNC_PATH),$(dir $(OBNC_PATH))obnc-compile,obnc-compile)
OBNC_LIBDIR := $(OBNC_PREFIX)/lib/obnc
OBNC_INCLUDEDIR := $(OBNC_PREFIX)/include

SDL3_DIR ?= ../oberon-sdl3
SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3)
SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3)
CFLAGS ?= -O2 -Wall -Wextra
CPPFLAGS += -I$(OBNC_INCLUDEDIR) -I. -I$(SDL3_DIR) $(SDL_CFLAGS)
IMPORT_ENV = OBNC_IMPORT_PATH="$(abspath $(SDL3_DIR))"

ARCHIVE := libnuklear.a
MODULES := Nuklear NuklearSDL3
OBNC_OBJECTS :=
C_OBJECTS := .obnc/Nuklear-impl.o .obnc/NuklearSDL3-impl.o
SDL3_ARCHIVE := $(SDL3_DIR)/libsdl3.a

TEST_MODULES := NuklearTest DemoSmoke
TEST_TARGETS := $(addprefix tests/bin/,$(TEST_MODULES))
EXAMPLE_MODULES := NuklearDemo
EXAMPLE_TARGETS := examples/NuklearDemo

OBNC_RUNTIME := $(OBNC_LIBDIR)/OBNC.o
OBNC_STDLIB := $(OBNC_LIBDIR)/Out.o $(OBNC_LIBDIR)/Math.o

.PHONY: all test examples clean .obnc-dir

.obnc-dir:
	mkdir -p .obnc tests/bin examples

all: $(ARCHIVE) $(SDL3_ARCHIVE)

$(SDL3_ARCHIVE):
	$(MAKE) -C $(SDL3_DIR)

$(ARCHIVE): $(C_OBJECTS) $(OBNC_OBJECTS)
	$(AR) rcs $@ $^

.obnc/Nuklear.h .obnc/Nuklear.c &: Nuklear.obn | .obnc-dir
	$(OBNC_COMPILE) Nuklear.obn

.obnc/NuklearSDL3.h .obnc/NuklearSDL3.c &: NuklearSDL3.obn .obnc/Nuklear.h | .obnc-dir
	$(IMPORT_ENV) $(OBNC_COMPILE) NuklearSDL3.obn

.obnc/Nuklear-impl.o: Nuklear.c NuklearBridge.h NuklearConfig.h vendor/nuklear/nuklear.h vendor/nuklear/nuklear_sdl3_renderer.h .obnc/Nuklear.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/NuklearSDL3-impl.o: NuklearSDL3.c NuklearBridge.h $(SDL3_DIR)/SDL3Interop.h vendor/nuklear/nuklear.h vendor/nuklear/nuklear_sdl3_renderer.h .obnc/NuklearSDL3.h | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.obnc/%.c: tests/%.obn | .obnc-dir
	$(IMPORT_ENV) $(OBNC_COMPILE) -e $<

.obnc/NuklearDemo.c: examples/NuklearDemo.obn .obnc/Nuklear.h .obnc/NuklearSDL3.h | .obnc-dir
	$(IMPORT_ENV) $(OBNC_COMPILE) -e $<

.obnc/%.o: .obnc/%.c | .obnc-dir
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

tests/bin/%: .obnc/%.o $(ARCHIVE) $(SDL3_ARCHIVE) | .obnc-dir
	mkdir -p tests/bin
	$(CC) -o $@ $< $(ARCHIVE) $(SDL3_ARCHIVE) $(OBNC_RUNTIME) $(OBNC_STDLIB) $(SDL_LIBS) -lgc -lm

examples/NuklearDemo: .obnc/NuklearDemo.o $(ARCHIVE) $(SDL3_ARCHIVE) | .obnc-dir
	$(CC) -o $@ $< $(ARCHIVE) $(SDL3_ARCHIVE) $(OBNC_RUNTIME) $(OBNC_STDLIB) $(SDL_LIBS) -lgc -lm

test: $(TEST_TARGETS)
	SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./tests/run_tests.sh

examples: $(EXAMPLE_TARGETS)

clean:
	rm -rf $(ARCHIVE) .obnc tests/bin examples/NuklearDemo
