<!-- Keywords: debugger, quirks, ownership, layout, backend, cursor, utf8string -->
# quirks

## Resource map failures are usually lifecycle mismatches

- The owner must run `_initResourceStorage:` in `-init`, `_finalizeResourceStorage:` in `-finalize`, and `_doneResourceStorage:` in `-dealloc`. Every test in `test/20-resource-map/` repeats that exact triplet.
- `setResource:forKey:` is just `assignResource:forKey:` plus `retainResource:`. If only the retained path leaks or crashes, reproduce with `test/20-resource-map/allocation.m`.
- `assignResource:` and `retainResource:` assert if the owner is already finalized (`src/MulleUIResourceMap.m`). Late-teardown crashes often mean a resource is registered too late.
- `_finalizeResourceStorage:` first copies the resource list before calling `mullePerformFinalize`, because finalization mutates the map. Do not assume stable iteration order while debugging teardown.
- The `debuggingFlags` trace bit is `0x0800`, and the logging happens on the owner object, not on the resource.

## Text rows and glyphs stay tied to the original UTF-8 storage

- `getTextRows:...breakRowWidth:` currently expects `NSLineBreakByWordWrapping` to be set first (`src/UILayoutContext.h`).
- `UITextRow.range` is a byte range into the original UTF-8 buffer, not a character count.
- `UIGlyphPosition.str` and `UITextRowGetUTF8Characters` point into that original buffer. Once the text moves or changes, cached rows and glyph positions are invalid.
- `UITextRow.width` is logical advance; `minx` and `maxx` are painted bounds. Cursor bugs usually come from mixing those up.
- `pushGraphicsState` and `popGraphicsState:` are for shallow nesting only; the header explicitly does not promise an unbounded stack.

## Drawing bugs often come from using the wrong escape hatch

- `blitRect:image:scale:` does not composite and may reset state (`src/UIGraphicsDrawing.h`). Prefer `drawRect:image:scale:` unless raw framebuffer copy behavior is the thing you are testing.
- `UIGraphicsDrawing` colors are `NSUInteger` hex values. Do not assume `CGColor`-style state exists in this layer.
- `UIGraphicsBackendSupportsDeprecatedOpenGL` is intentionally narrow: only `UIGraphicsBackendGL3` and `UIGraphicsBackendGL3_2` return true.
- `UIEdgeInsetsInsetRect( rect, insets)` wraps a lower-level helper with the argument order flipped. If a rectangle suddenly grows or shrinks the wrong way, check which API you are calling.

## Cursor and point-history helpers have sentinel/stateful behavior

- `MulleCursorPositionNull` and `MulleCursorPositionMax` are sentinel values based on `INTPTR_MIN` and `INTPTR_MAX`. Use the helper predicates instead of ad-hoc coordinate comparisons.
- `MullePointHistoryAdd` drops samples that arrive within `0.01` seconds of the previous one (`src/MullePointHistory.h`). Very dense input streams are intentionally coarsened.
- `MullePointHistoryGetItemForTimestamp` walks the ring by mutating `p->i`. Use a snapshot copy for inspection.
- `MullePointHistoryPrint` only emits output when `SCROLLVIEW_DEBUG` is defined.

## Debug-string helpers are for inspection, not state

- `CGRectUTF8String`, `CGPixelRectUTF8String`, `CGPathUTF8String`, `CGFrameInfoUTF8String`, and friends are the local inspection formatters; they are not long-lived storage.
- `src/MulleUINamedObject.m` omits raw addresses when debug-address elision is active. If logs become ambiguous, add `nameUTF8String` instead of trying to force pointer output.
