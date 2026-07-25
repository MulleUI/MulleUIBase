<!-- Keywords: mulle-ui-base, quirks, ownership, text, cursor, utf8string -->
# quirks

## Resource map ownership

- `MulleUIResourceStorageKeyDefine` keys must come from unique static or global storage. Do not use stack addresses, heap addresses, or empty `const` storage that the compiler might coalesce. See `src/MulleUIResourceMap.h`.
- `retainResource:` only works for a resource that is already registered. The tested sequence is `assignResource:forKey:` first, then `retainResource:` (`test/20-resource-map/allocation.m`).
- `_finalizeResourceStorage:` calls `mullePerformFinalize` on each resource. This is stronger than just removing references.
- `assignResource:` and `retainResource:` assert if the owner is already finalized (`src/MulleUIResourceMap.m`).
- If you provide add/remove callbacks with `_initResourceStorage:callbackSelectors:`, removals can happen as part of replacement and teardown. Do not write callback code that assumes a simple one-shot path.

## Text and layout invariants

- `getTextRows:...breakRowWidth:` currently expects `NSLineBreakByWordWrapping` to be set first. The header says this explicitly in `src/UILayoutContext.h`.
- `UITextRow.range` is a byte range into the original UTF-8 buffer, not a character count.
- `UIGlyphPosition.str` and `UITextRow` accessors point into the original text. Once that buffer changes or disappears, the cached positions/rows are invalid.
- `UITextRow.width` is not the same thing as `maxx - minx`. Use `width` for logical advance/cursor placement; use bounds for painting and visual selection.
- `pushGraphicsState`/`popGraphicsState:` is meant for shallow nesting only. The header calls out a small nesting depth, not an unbounded stack.

## Drawing and geometry

- `blitRect:image:scale:` is the escape hatch. The header warns that it does not composite and may reset state; prefer `drawRect:image:scale:` for normal work.
- `UIGraphicsDrawing` colors are `NSUInteger` hex values. Do not introduce `CGColor` assumptions into this layer.
- `UIEdgeInsetsInsetRect( rect, insets)` is a wrapper around `MulleEdgeInsetsInsetRect( insets, rect)`. If you drop down to the C-layer helper, watch the argument order.
- `UIGraphicsBackendSupportsDeprecatedOpenGL` is narrow: only `UIGraphicsBackendGL3` and `UIGraphicsBackendGL3_2` count as deprecated-call-capable.

## Cursor and point-history state

- `MulleCursorPositionNull` and `MulleCursorPositionMax` are sentinel values based on `INTPTR_MIN` and `INTPTR_MAX`. Test them with the helper predicates, not with ad-hoc coordinate comparisons.
- `MullePointHistoryAdd` drops samples that arrive within `0.01` seconds of the previous one (`src/MullePointHistory.h`). Fast input streams are intentionally coarsened.
- `MullePointHistoryGetItemForTimestamp` walks the ring by mutating `p->i`. Treat it as destructive traversal over scratch state, not as a const lookup helper.

## Demo input-state gotchas

- `UIInputStateInit` auto-fills `timestamp` with `mulle_absolutetime_now` (`src/MulleUIBase.h`). If you call it multiple times in the same frame the timestamps will differ.
- `UIKeyStates` has a hard cap of `UIInputStateMaxKeys` (32). Key-down past that is silently dropped.
- These are C structs with zero runtime overhead — no ObjC message dispatch, no retain/release. The `UIInputStateDone` cleanup macro is a no-op.

## Debug string helpers

- `CGPathUTF8String`, geometry `*UTF8String`, and the default `MulleUINamedObject` string builders create formatted debug strings; they are for logging and inspection, not for long-lived ownership-sensitive state.
- `src/MulleUINamedObject.m` elides raw addresses when debug address output is disabled, so named objects are the stable way to keep logs readable.

## Logging rules

- Do not use `%@` in `MulleUILog` / `MulleUICLog` format strings; `src/mulleui-log.h` and `src/mulleui-log.m` explicitly require `%#@` instead.
- `MulleUIDebugLog` / `MulleUICDebugLog` are compiled out when `DEBUG` is not defined (`src/mulleui-log.h`).
- `MulleUILogFile` and `MulleUILogPrefixBits` are read in `+load`, so they must be set before the process starts (`src/mulleui-log.m`).
- `mulleui_log_suppressor` is a global kill switch. If you raise it temporarily, remember to drop it again (`src/mulleui-log.h`, `src/mulleui-log.m`).
- The implementation preformats into a small stack buffer before writing to `mulleui_log_fp`; do not assume cross-thread log ordering or take ownership of that global `FILE *` yourself (`src/mulleui-log.m`).
