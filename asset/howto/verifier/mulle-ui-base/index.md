<!-- Keywords: resource-map, layout, drawing, logging, backend, utf8string, cursor, png -->
# mulle-ui-base

Verify resources, layout, cursors, graphics, and PNG sequence helpers.

Use this bundle when verifying leaks/finalization, text measurement or caret math, backend-specific drawing, unreadable geometry logs, or image/frame dumps in code that uses MulleUIBase. There are no demos here; the tight local reproducers are under `test/`.

## Understand first

```bash
mulle-sde api apropos resource layout cursor graphics debug
mulle-sde api cat MulleUIResourceMap
mulle-sde api cat UILayoutContext
mulle-sde api cat MulleCursor
mulle-sde code search MulleUILogFile
mulle-sde code search MulleUIWriteImageToPNGFileSequence
```

## Main local surfaces

| Symptom | Reach for | Local check |
| --- | --- | --- |
| Leaks, finalize crashes, stale context-owned objects | `MulleUIResourceMap`, `MulleUILog` | The owner must run `_initResourceStorage:` in `-init`, `_finalizeResourceStorage:` in `-finalize`, and `_doneResourceStorage:` in `-dealloc`; turn on trace bit `0x0800` in `debuggingFlags`. |
| Wrong row breaks, glyph hit-tests, or caret placement | `UILayoutContext`, `UITextTypes`, `MulleCursor` | Set line-break/font state before measuring; keep the original UTF-8 buffer alive while rows or glyph positions are cached; distinguish logical advance from visual bounds. |
| Rendering differs by backend or debug draws look wrong | `UIGraphicsDrawing`, `UIGraphicsBackend`, `UIGraphicsOptions` | Log the backend with `UIGraphicsBackendUTF8String`; prefer `drawRect:image:scale:` and remember `blitRect:` skips compositing; `UIGraphicsTraceDrawCalls` and `UIGraphicsContextTraceDrawCalls` are the local trace bits. |
| Logs are unreadable | `*+UTF8String`, `MulleUINamedObject`, `mulleui-log.h` | Use `CGRectUTF8String`, `CGPathUTF8String`, `UIEdgeInsetsUTF8String`, `CGFrameInfoUTF8String`, and `%#@`; give objects a stable `nameUTF8String`. |
| Pointer history or snapshots look odd | `MullePointHistory`, `mulleui-debug.h` | `MullePointHistoryAdd` drops samples within `0.01` seconds; `MullePointHistoryPrint` only emits with `SCROLLVIEW_DEBUG`; PNG dump helpers expect an image object that answers `bitmapImage` and `writeToPNGUTF8String:`. |

## Local references

- `README.md`
- `asset/dox/api/toc/index.md`
- `src/MulleUIBase.h`, `src/UIGraphicsBackend.h`, `src/UIGraphicsDrawing.h`
- `src/MulleUIResourceMap.h`, `src/MulleUIResourceMap.m`, `test/10-first/noleak.m`, `test/10-first/noleak.stdout`, `test/20-resource-map/allocation.m`, `test/20-resource-map/assign.m`, `test/20-resource-map/leak.m`
- `src/UILayoutContext.h`, `src/UITextTypes.h`, `src/MulleCursorProtocol.h`, `src/MullePointHistory.h`
- `src/mulleui-log.h`, `src/mulleui-log.m`, `src/mulleui-debug.h`, `src/mulleui-debug.m`
- `src/CGGeometry+UTF8String.h`, `src/CGBitmap+UTF8String.h`, `src/CGPath+UTF8String.h`, `src/CGFrameInfo+UTF8String.h`, `src/CGContentMode+UTF8String.h`, `src/UIEdgeInsets+UTF8String.h`
- `src/MulleUINamedObject.h`, `src/MulleUINamedObject.m`

## Local workflow delta

- Set `MulleUILogFile` and `MulleUILogPrefixBits` **before** the process starts. `src/mulleui-log.m` reads both in `+load`; failed file opens fall back to `stderr`.
- Use `MulleUILog` / `MulleUICLog` instead of ad-hoc `printf` when you need object/thread context. These helpers require `%#@`, not `%@`, and `MulleUIDebugLog` / `MulleUICDebugLog` disappear without `DEBUG`.
- For resource-map bugs, start by toggling `debuggingFlags | 0x0800` on the owner object. The built-in trace logs add/remove/retain/release and match the small ownership repros in `test/20-resource-map/`.
- For text and cursor bugs, capture both logical and visual numbers: `getTextBounds:` return value and `UITextRow.width` are not the same thing as `visualBoundsOfText:` or glyph `minx` / `maxx`.
- For geometry, layout, and backend logs, use the local UTF-8 helpers plus `nameUTF8String`; `src/MulleUINamedObject.m` may elide raw addresses, so names are the stable identifiers.
- If you need a visual artifact, `MulleUIWriteImageToPNGFileSequence` and `MulleUIWriteImageToPNGFileSequenceAsync` can emit numbered PNGs for objects that expose `bitmapImage`.

## Verify/report

```bash
export MulleUILogFile=/tmp/mulleui.log
export MulleUILogPrefixBits=0x1F
```

When reporting a user-code bug, include the backend string, whether the failing owner used `assignResource:` or `setResource:`, whether `NSLineBreakByWordWrapping` was set before row breaking, and one UTF-8 dump of the relevant geometry, path, or caret state.
