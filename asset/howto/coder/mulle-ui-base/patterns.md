<!-- Keywords: mulle-ui-base, patterns, resource-map, layout, drawing, cursor -->
# patterns

## Own resources with the owner object, not the resource

Use the exact storage shape from `src/MulleUIResourceMap.h` and the tests.

```objective-c
static MulleUIResourceStorageKeyDefine( Font);

@interface Foo : MulleObject < MulleUIResourceMap>
{
   struct MulleUIResourceStorage   _resourceStorage;
}
@end

@implementation Foo

- (struct MulleUIResourceStorage *) _resourceStorage
{
   return( &_resourceStorage);
}

- (id) init
{
   self = [super init];
   [self _initResourceStorage:&_resourceStorage];
   return( self);
}

- (void) finalize
{
   [self _finalizeResourceStorage:&_resourceStorage];
   [super finalize];
}

- (void) dealloc
{
   [self _doneResourceStorage:&_resourceStorage];
   [super dealloc];
}

@end
```

- `assignResource:forKey:` ties finalization to the owner without retaining.
- `setResource:forKey:` is the retained form.
- `retainResource:` is the upgrade path after an `assignResource:` registration; `test/20-resource-map/allocation.m` shows that sequence.

## Forward resource access when the owner already has gain/relinquish hooks

`test/10-first/noleak.m` shows the local threaded shape:

```objective-c
- (void) mulleGainAccessWithUniquingSet:(struct mulle_pointerset *) uniquing
{
   [super mulleGainAccessWithUniquingSet:uniquing];
   [self mulleGainAccessToResourcesWithUniquingSet:uniquing];
}

- (void) mulleRelinquishAccessWithUniquingSet:(struct mulle_pointerset *) uniquing
{
   [self mulleRelinquishAccessToResourcesWithUniquingSet:uniquing];
   [super mulleRelinquishAccessWithUniquingSet:uniquing];
}
```

## Measure text in phases

`UILayoutContext` is configured first, then queried.

```objective-c
CGRect             bounds;
struct UITextRow   rows[ 16];
NSInteger          n;

[layout useDefaultFont];
[layout setFontSize:14.0];
[layout setTextAlignment:UITextAlignmentLeft];
[layout setLineBreakMode:NSLineBreakByWordWrapping];

[layout getTextBounds:&bounds
                 text:text
               length:0];

n = [layout getTextRows:rows
                  count:16
            textRowSize:sizeof( struct UITextRow)
                   text:text
                 length:0
          breakRowWidth:availableWidth];
```

- Use `getTextBounds:` when you need advance plus coarse bounds.
- Use `visualBoundsOfText:` when the painted bounds matter.
- Keep the original `text` buffer alive as long as `UITextRow` or `UIGlyphPosition` data is in use.

## Use row width for cursor math and visual bounds for painting

The local split from `src/UITextTypes.h` is:

- `UITextRow.width` is the logical advance.
- `minx`/`maxx` and `boundsOfTextRows:` are the painted extent.
- `UIGlyphPositionSearch` is the ready-made hit-test helper once you already have glyph positions.

## Branch on backend features, but keep drawing calls simple

```objective-c
UIGraphicsBackend   backend;

backend = [context backend];
if( UIGraphicsBackendSupportsOpenGL( backend))
{
   [drawer strokeRect:rect
          strokeWidth:1.0
             hexColor:0x00FF00];
}

[drawer drawRect:rect
           image:image
           scale:YES];
```

- `UIGraphicsDrawing` uses hex colors because this layer has no `CGColor`.
- Prefer `drawRect:image:scale:` for normal image rendering.
- `blitRect:image:scale:` is only for raw framebuffer copies and is explicitly not the normal path.

## Let MulleUIBase wrap the geometry names

Use the local wrappers when the code is in the UI layer:

```objective-c
UIEdgeInsets   padding;
CGRect         contentRect;

padding     = UIEdgeInsetsMake( 4.0, 8.0, 4.0, 8.0);
contentRect = UIEdgeInsetsInsetRect( rect, padding);
```

- `UIEdgeInsets` is just `MulleEdgeInsets` under a UIKit-style name.
- The `*+UTF8String` helpers are handy for logs when geometry or paths need to be inspected quickly.

## Keep cursor and pointer history as tiny plain state

```objective-c
MulleCursorPosition          cursor;
struct MullePointHistory     history;

cursor = MulleCursorPositionNull;
MullePointHistoryStart( &history, now, point);
MullePointHistoryAdd( &history, later, nextPoint);
```

- `MulleCursor` uses row/column-style `CGPixelPoint` positions.
- `MulleCursorPositionNull` and `MulleCursorPositionMax` are state markers, not real coordinates.
- `MullePointHistory` is an 8-sample ring for gesture-like sampling, not a general history container.

## Name objects if you want log output to stay readable

If a UI object naturally has a name, adopt `MulleUINamedObject` and implement `nameUTF8String`. The default `UTF8String` shape in `src/MulleUINamedObject.m` becomes `<Class "name">`, which is the local logging convention.

## Enable file logging before the process starts

`src/mulleui-log.m` reads `MulleUILogFile` and `MulleUILogPrefixBits` in `+load`, so set them before launching:

```bash
export MulleUILogFile=/tmp/mulleui.log
export MulleUILogPrefixBits=0x1F
./bin/your-app
tail -F /tmp/mulleui.log
```

- `0x1F` enables time, thread, object, function, and method prefixes (`src/mulleui-log.h`).
- If the file open fails, the logging code falls back to `stderr` (`src/mulleui-log.m`).

## Initialize demo input state with timestamps

`src/MulleUIBase.h` provides C inline helpers for interactive demo loops:

```objective-c
struct UIInputState   state;

UIInputStateInit( &state, locationInWindow, buttonStates, keyModifiers);
// timestamp is auto-filled with mulle_absolutetime_now
```

- `UIInputStateInitWithTimestamp` is the explicit-timestamp variant.
- `UIKeyStatesHandleKeyDown` deduplicates by scanning; `UIKeyStatesHandleKeyUp` removes by swap-and-pop.
- `UIKeyStatesGetPressedKeys` copies the current pressed set into a caller-owned buffer.
- These are struct helpers, not ObjC objects — no retain/release.

## Use the logging macros, not ad-hoc printf

```c
MulleUICLog( "started with size=%d", size);
```

```objc
MulleUILog( "view: %#@", view);
MulleUIDebugLog( "expensive debug info: %d", cost);
```

- Use `%#@`, not `%@`, with these helpers; the header and implementation both treat `%@` as invalid (`src/mulleui-log.h`, `src/mulleui-log.m`).
- `MulleUIDebugLog` / `MulleUICDebugLog` compile out unless `DEBUG` is defined (`src/mulleui-log.h`).
