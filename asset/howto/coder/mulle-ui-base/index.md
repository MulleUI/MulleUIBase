<!-- Keywords: mulle-ui-base, resource-map, layout, text, graphics, cursor, geometry, logging -->
# mulle-ui-base

Exported ObjC over mulle-gfx: resources, layout, drawing, cursors, logs.

Use this bundle when changing the exported Objective-C layer that sits on top of `mulle-gfx`: resource ownership, text measurement/layout, simple drawing/backend checks, cursor or pointer-history helpers, and the local logging helpers.

## Understand first

```bash
mulle-sde howto show --keyword styleguide --keyword objc
mulle-sde api apropos graphics geometry layout
mulle-sde api cat mulle-gfx
mulle-sde code search MulleUIResourceMap
mulle-sde code search UILayoutContext
mulle-sde code search MulleCursor
mulle-sde code search MulleUILog
```

## Main local surfaces

| Scenario | Reach for | Local rule |
| --- | --- | --- |
| Resource lifetime tied to a context, app, or owner | `MulleUIResourceMap` | Copy the `init`/`finalize`/`dealloc` storage lifecycle exactly. |
| Text measurement, wrapping, glyph hit-testing | `UILayoutContext`, `UITextTypes`, `UIEdgeInsets` | Configure the context first, then measure; rows and glyphs stay tied to the original UTF-8 buffer. |
| Simple debug rendering or backend-specific branches | `UIGraphicsDrawing`, `UIGraphicsBackend`, `UIOSGraphicsContext` | Colors are hex integers, and `drawRect:image:scale:` is the normal image path. |
| Caret state, row/column positions, pointer sampling | `MulleCursor`, `MullePointHistory` | Cursor positions use sentinels; point history is tiny and stateful. |
| Emit local runtime diagnostics | `MulleUILog`, `MulleUICLog`, `mulleui_log_*` globals | Set logging env vars before the process starts, and use `%#@` instead of `%@` for object output. |
| Human-readable logging of geometry and UI objects | `*+UTF8String`, `MulleUINamedObject` | Treat these as debug-format helpers, not model data. |
| Demo input state (mouse + keyboard) | `UIInputState`, `UIKeyStates` | These are C inline helpers from `MulleUIBase.h` for interactive demos; call `UIInputStateInit` with timestamp, location, buttons, modifiers; `UIKeyStatesHandleKeyDown` deduplicates automatically. |

## Local references

- `README.md`
- `asset/dox/api/toc/index.md`
- `src/MulleUIBase.h` — defines `UIInputState`, `UIKeyStates`, `UIGraphicsOptions`, `UIGraphicsCompositionMode`
- `src/MulleUIResourceMap.h`, `src/MulleUIResourceMap.m`, `test/10-first/noleak.m`, `test/20-resource-map/allocation.m`
- `src/UILayoutContext.h`, `src/UITextTypes.h`, `src/UIEdgeInsets.h`
- `src/UIGraphicsBackend.h`, `src/UIGraphicsDrawing.h`
- `src/MulleCursorProtocol.h`, `src/MullePointHistory.h`, `src/MulleUINamedObject.h`
- `src/CGGeometry+UTF8String.h`, `src/CGPath+UTF8String.h`
- `src/mulleui-log.h`, `src/mulleui-log.m`

## Local workflow delta

- Start from the exported protocol or inline helper, not from a concrete class. This library is mostly protocols, mixins, and small C wrappers.
- For ownership work, the strongest executable examples are the resource-map tests in `test/20-resource-map/` plus the threaded access example in `test/10-first/noleak.m`.
- For text work, `UILayoutContext` is the center: set font/alignment/line-break state first, then query bounds, rows, or glyph positions.
- For geometry work, prefer the UIKit-style wrappers here (`UIEdgeInsets`, `UITextAlignment`, `UIGraphicsBackend`) instead of dropping straight to lower-level mulle-gfx names in new public-facing code.
- For logging, read `src/mulleui-log.h` / `src/mulleui-log.m` before inventing local probes. Set `MulleUILogFile` and `MulleUILogPrefixBits` before launch, and use `MulleUILog` / `MulleUICLog` with `%#@` for object output.

## Verify/report

```bash
mulle-sde test
mulle-sde test run test/20-resource-map/allocation.m
mulle-sde test run test/10-first/noleak.m
```
