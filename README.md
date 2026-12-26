# Nuklear bindings for Oberon-07

Bindings to the Nuklear immediate-mode UI toolkit for OBNC (Oberon-07), using
SDL3 and the SDL3 renderer backend from the `oberon-sdl3` bindings.

## Modules

- `Nuklear` — immediate-mode API: input, windows, layout, widgets, canvas
  primitives, styles, fonts and UTF-8 text measurement.
- `NuklearSDL3` — SDL3 integration: context lifecycle, event translation,
  rendering, text-input activation, font atlas baking and memory metrics.

`Nuklear.Context`, `Nuklear.Font` and `Nuklear.Atlas` are opaque handles.
`Nuklear.Rect`, `Nuklear.Vec2` and `Nuklear.Color` are public value types.
Widget calls accept `ARRAY OF CHAR` UTF-8 strings and write edited text back to
the supplied buffer.

## Dependencies

- OBNC 0.17.x
- SDL3 development headers and libraries
- `../oberon-sdl3` (override with `make SDL3_DIR=/path/to/oberon-sdl3`)

Only three files from Nuklear are vendored under `vendor/nuklear/`:
`nuklear.h`, `nuklear_sdl3_renderer.h` and `LICENSE`, from upstream commit
`915127a78a8e2695c6afcc3580697b4755a6cc83` (v4.13.4). They are kept unchanged.

## Building

```sh
make            # build libnuklear.a and ../oberon-sdl3/libsdl3.a if needed
make test       # run headless tests with the SDL dummy driver
make examples   # build examples/NuklearDemo
make clean
```

Override paths or tools when needed:

```sh
make SDL3_DIR=/path/to/oberon-sdl3 OBNC=/path/to/obnc CC=clang
```

## Usage

Initialize SDL3, create a window and renderer, then create the Nuklear context:

```oberon
ctx := NuklearSDL3.New(window, renderer);
Nuklear.SetDisplaySize(ctx, 800.0, 600.0);

atlas := NuklearSDL3.FontStashBegin(ctx);
font := Nuklear.AtlasAddFromFile(atlas, "font.ttf", 16.0,
                                 Nuklear.GlyphCyrillic);
NuklearSDL3.FontStashEnd(ctx);
Nuklear.StyleSetFont(ctx, font);

Nuklear.InputBegin(ctx);
WHILE running DO
  SDL.PollEvent(event);
  WHILE event # NIL DO
    handled := NuklearSDL3.HandleEvent(ctx, event);
    event := NIL; SDL.PollEvent(event)
  END;

  IF Nuklear.Begin(ctx, "Window", bounds,
                   Nuklear.WindowBorder + Nuklear.WindowTitle) THEN
    Nuklear.LayoutRowDynamic(ctx, 28.0, 1);
    IF Nuklear.ButtonLabel(ctx, "OK") THEN (* ... *) END
  END;
  Nuklear.End(ctx);

  NuklearSDL3.Render(ctx, Nuklear.AntiAliasingOn);
  NuklearSDL3.UpdateTextInput(ctx);
  SDL.RenderPresent(renderer)
END;

NuklearSDL3.Shutdown(ctx);
```

Call `Nuklear.InputBegin` before processing events and `Nuklear.InputEnd` after
building the frame, before `NuklearSDL3.Render`. Call `NuklearSDL3.Shutdown`
before destroying the SDL renderer and window; `Font` and `Atlas` handles are
valid only until shutdown.

## Scope and limitations

- Only the SDL3 renderer backend is supported.
- Callbacks, varargs formatting (`LabelF`/`TooltipF`), custom allocators,
  image widgets and raw internal Nuklear structures are out of scope for this
  version.
- Text input events are limited by the existing `SDL3.Event` text buffer of 64
  bytes.
- Nuklear keeps per-frame state; call the widget-building code once per frame
  between `InputEnd` and `Render`.
- The application must be single-threaded with respect to a Nuklear context.

## Tests and example

`make test` runs `tests/NuklearTest`, which creates a dummy SDL window and
software renderer, loads DejaVu Sans with Cyrillic glyph ranges, exercises the
widget API, event handling, frame rendering and shutdown.

`make examples` builds `examples/NuklearDemo`, a port of the official Nuklear
SDL3 renderer demo (`INCLUDE_ALL` plus `node_editor`): overview, style themes,
calculator, canvas primitives, style configurator and node editor.

![NuklearDemo screenshot](docs/screenshot.png)
