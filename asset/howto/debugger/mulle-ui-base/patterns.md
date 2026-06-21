<!-- Keywords: debugger, patterns, resource-map, layout, drawing, point-history -->
# patterns

## Start from the smallest repro

- `test/20-resource-map/leak.m` checks empty owner teardown.
- `test/20-resource-map/assign.m` isolates the unretained path.
- `test/20-resource-map/allocation.m` is the retained upgrade and `removeAllResources` path.
- `test/10-first/noleak.m` is the threaded owner/resource access case and should still print `VfL Bochum 1848` (`test/10-first/noleak.stdout`).

## Turn on built-in resource-map tracing first

```objective-c
- (NSUInteger) debuggingFlags
{
   return( 0x0800);
}
```

- Put the bit on the object that implements `MulleUIResourceMap`.
- `src/MulleUIResourceMap.m` already emits `add`, `remove`, `retain`, and `release` messages on that path.
- This is usually enough to tell whether the bug is wrong ownership mode or wrong teardown order.

## Reduce an ownership bug to the tested assign/retain sequence

```objective-c
[map assignResource:resource
             forKey:MulleUIResourceStorageKey( Test)];
[map retainResource:resource];
[map removeResourceForKey:MulleUIResourceStorageKey( Test)];
```

- That is the explicit retained upgrade path from `test/20-resource-map/allocation.m`.
- Swap it for `[map setResource:resource forKey:...]` when you want the one-call retained form.
- If the crash only happens on teardown, also replay `removeAllResources` because that takes a different path in `src/MulleUIResourceMap.m`.

## Dump text bugs as logical advance, row bounds, and glyph positions

```objective-c
CGRect                   bounds;
struct UITextRow         rows[ 8];
struct UIGlyphPosition   glyphs[ 64];
NSUInteger               nGlyphs;
NSInteger                nRows;

[layout useDefaultFont];
[layout setFontSize:14.0];
[layout setLineBreakMode:NSLineBreakByWordWrapping];

[layout getTextBounds:&bounds
                 text:text
               length:0];
nRows = [layout getTextRows:rows
                      count:8
                textRowSize:sizeof( struct UITextRow)
                       text:text
                     length:0
              breakRowWidth:width];
nGlyphs = [layout getGlyphPositions:glyphs
                              count:64
                               text:text
                             length:0];
```

- Compare `bounds`, `rows[ i].width`, and `rows[ i].minx/maxx`; they answer different questions.
- Keep `text` alive while inspecting `rows` and `glyphs`.
- Use `UIGlyphPositionSearch` only after you know the row/glyph data came from the same untouched buffer.

## Log backend and geometry before touching draw code

```objective-c
UIGraphicsBackend   backend;

backend = [context backend];
mulle_printf( "backend=%s rect=%s\n",
              UIGraphicsBackendUTF8String( backend),
              CGRectUTF8String( rect));

[drawer drawRect:rect
           image:image
           scale:YES];
```

- `UIGraphicsBackendSupportsOpenGL`, `...OpenGLES`, and `...DeprecatedOpenGL` are the fast branch checks.
- `CGPathUTF8String`, `CGPixelRectUTF8String`, and `CGFrameInfoUTF8String` are the local dump helpers when a rectangle log is not enough.
- Only switch to `blitRect:image:scale:` when you are explicitly checking raw framebuffer copy behavior.

## Snapshot point history before walking backward in time

```objective-c
struct MullePointHistory       snapshot;
struct MullePointHistoryItem   item;

snapshot = history;
item     = MullePointHistoryGetItemForTimestamp( &snapshot, now - 0.5);
```

- `MullePointHistoryGetItemForTimestamp` mutates the ring index, so walk a copy when debugging old samples.
- `MullePointHistoryStart` is the easiest way to seed all eight slots before replaying gesture-like input.

## Name objects when pointer-heavy logs stop being useful

```objective-c
- (char *) nameUTF8String
{
   return( "toolbar");
}
```

- `src/MulleUINamedObject.m` formats named objects as `<Class "name">`.
- This is more stable than relying on raw addresses, especially when address elision is enabled.
