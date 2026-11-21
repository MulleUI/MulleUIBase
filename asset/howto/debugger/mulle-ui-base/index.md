<!-- Keywords: debugger, mulle-ui-base, resource-map, layout, drawing, cursor, utf8string -->
# mulle-ui-base

Leaks, caret math, backend drawing, or noisy logs? Use test/ repros.

Use this bundle when debugging leaks/finalization, text measurement or caret math, backend-specific drawing, or unreadable geometry logs in MulleUIBase. There are no demo apps here; the tight reproducers live under `test/`.

## Understand first

```bash
mulle-sde api list
mulle-sde api apropos geometry graphics text resource layout cursor
mulle-sde code search MulleUIResourceMap
mulle-sde code search UILayoutContext
mulle-sde code search UIGraphicsBackendSupports
mulle-sde code search debuggingFlags
```

## Main local surfaces

| Symptom | Reach for | Local check |
| --- | --- | --- |
| Leaks, finalize crashes, stale context-owned objects | `MulleUIResourceMap` | Verify the owner has the exact `_initResourceStorage` / `_finalizeResourceStorage` / `_doneResourceStorage` lifecycle and the right `assign` vs `set` path. |
| Wrong row breaks, glyph hit-tests, or caret placement | `UILayoutContext`, `UITextTypes`, `MulleCursor` | Set line-break and font state before measuring; keep the original UTF-8 buffer alive while rows or glyphs are cached. |
| Rendering differs by backend or a debug draw corrupts state | `UIGraphicsDrawing`, `UIGraphicsBackend`, `UIOSGraphicsContext` | Branch on backend predicates, prefer `drawRect:image:scale:`, treat `blitRect:` as the escape hatch. |
| Geometry/path logs are unreadable | `*+UTF8String`, `MulleUINamedObject` | Dump rects/paths with the local UTF8 helpers and give objects a stable `nameUTF8String`. |
| Pointer history or cursor state jumps unexpectedly | `MullePointHistory`, `MulleCursorPosition` | Watch for sentinel cursor positions and the `0.01` second point-history coalescing rule. |

## Local references

- `README.md`
- `asset/dox/api/toc/index.md`
- `src/reflect/_MulleUIBase-export.h`, `src/MulleUIBase.h`
- `src/MulleUIResourceMap.h`, `src/MulleUIResourceMap.m`, `test/10-first/noleak.m`, `test/10-first/noleak.stdout`, `test/20-resource-map/allocation.m`, `test/20-resource-map/assign.m`, `test/20-resource-map/leak.m`
- `src/UILayoutContext.h`, `src/UITextTypes.h`, `src/UIEdgeInsets.h`, `src/UIEdgeInsets+UTF8String.h`, `src/MulleCursorProtocol.h`, `src/MullePointHistory.h`
- `src/UIGraphicsBackend.h`, `src/UIGraphicsDrawing.h`
- `src/CGGeometry+UTF8String.h`, `src/CGPath+UTF8String.h`, `src/CGBitmap+UTF8String.h`, `src/CGFrameInfo+UTF8String.h`, `src/CGContentMode+UTF8String.h`
- `src/MulleUINamedObject.h`, `src/MulleUINamedObject.m`

## Local workflow delta

- Start from the smallest failing test. `test/20-resource-map/` isolates owner/resource lifetime bugs better than the README, and `test/10-first/noleak.m` is the only checked threaded access example.
- The repo-local types are easiest to reach with `mulle-sde code search`; the dependency API docs are broader than the local symbol coverage here.
- For ownership regressions, turn on the owner's `debuggingFlags` bit `0x0800` first; `src/MulleUIResourceMap.m` already logs add/remove/retain/release on that path.
- For layout or cursor bugs, dump both logical advance and visual bounds. This library deliberately splits `UITextRow.width` from painted bounds and uses cursor sentinels.
- For rendering bugs, log backend and geometry with the local UTF8 helpers before changing drawing code. Most exported surfaces here are protocols or inline helpers, so the failure is often in setup/state.

## Verify/report

```bash
mulle-sde test
mulle-sde test run test/20-resource-map/allocation.m
mulle-sde test run test/20-resource-map/assign.m
mulle-sde test run test/10-first/noleak.m
```
