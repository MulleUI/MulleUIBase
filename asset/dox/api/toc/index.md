# MulleUIBase Library Documentation for AI
<!-- Keywords: Objective-C, UI, geometry, graphics, resource -->

## 1. Introduction & Purpose

MulleUIBase is a foundational library that adds Objective-C interfaces and utilities on top of mulle-geometry and the mulle-gfx family. It serves as the basis for higher-level UI frameworks including MulleCG, MulleCA, and MulleUIApplication. The library provides essential UI primitives such as edge insets, layout contexts, text rendering support, graphics backend abstraction, and a resource management system. It bridges the gap between low-level C graphics primitives (from mulle-gfx) and higher-level Objective-C UI frameworks.

Key features include:
- Type aliases and utilities for geometry types (UIEdgeInsets, CGPoint, CGRect, etc.)
- Graphics backend enumeration and detection (OpenGL, OpenGL ES, Vulkan, Metal, DirectX)
- Protocol-based graphics drawing interface for simple rendering operations
- Comprehensive text layout and measurement protocol (UILayoutContext)
- Resource management through MulleUIResourceMap for managing object lifetimes
- Point history tracking for gesture recognition
- Cursor positioning protocol for text editing
- Debug and logging utilities

## 2. Key Concepts & Design Philosophy

**Protocol-Based Design:** MulleUIBase heavily uses Objective-C protocols to define interfaces rather than concrete implementations. This allows flexibility for different backend implementations while maintaining a consistent API. The UILayoutContext, UIGraphicsDrawing, and MulleUIResourceMap are all defined as protocols.

**Graphics Backend Abstraction:** The library provides an enumeration system (UIGraphicsBackend) to identify and query capabilities of different graphics backends (OpenGL 3.x, OpenGL ES 2/3, Vulkan, Metal, DirectX, Terminal). This allows code to adapt to different rendering environments.

**Resource Lifetime Management:** The MulleUIResourceMap protocol provides a sophisticated system for managing resources whose lifetime is tied to a container object. Resources can be "assigned" (not retained) or "set" (retained), and are automatically finalized when the container is finalized. This is particularly useful for graphics resources like images and fonts that depend on a graphics context.

**Text Layout and Measurement:** The UILayoutContext protocol provides extensive text measurement capabilities including single-line bounds, multi-line text breaking, glyph position queries, and visual bounds calculation. This supports both simple text rendering and complex text editing scenarios.

**Geometry Type Wrappers:** MulleUIBase provides UIKit-style names for geometry types from mulle-gfx (e.g., UIEdgeInsets wraps MulleEdgeInsets) to maintain API compatibility with UIKit conventions while building on the C-level mulle-gfx primitives.

**Thread Safety Annotations:** Many methods are marked with MULLE_OBJC_THREADSAFE_METHOD or MULLE_UI_MAIN_THREAD_ONLY to clearly indicate thread safety requirements, which is important for UI programming.

## 3. Core API & Data Structures

### 3.1. `MulleUIBase.h` - Core Types and Constants

#### `UIGraphicsCompositionMode` (enum)
- **Purpose:** Defines composition/blending modes for graphics operations
- **Values:** UIGraphicsSourceOver, UIGraphicsSourceIn, UIGraphicsSourceOut, UIGraphicsSourceAtop, UIGraphicsDestinationOver, UIGraphicsDestinationIn, UIGraphicsDestinationOut, UIGraphicsDestinationAtop, UIGraphicsLighter, UIGraphicsCopy, UIGraphicsXor
- **Note:** Intentionally ordered to match NanoVG composition modes

#### `UIGraphicsOptions` (bitmask)
- **Purpose:** Flags controlling graphics rendering behavior
- **Options:**
  - `UIGraphicsEdgeAntiAliasing` - Enable anti-aliasing on edges
  - `UIGraphicsUseStencilStrokes` - Use stencil buffer for strokes
  - `UIGraphicsUseClearType` - Enable ClearType font rendering
  - `UIGraphicsUseMSAA` - Enable multi-sample anti-aliasing
  - `UIGraphicsTraceDrawCalls` - Debug flag to trace draw operations
  - `UIGraphicsNoDrawing` - Disable actual drawing (for measurement only)
  - `UIGraphicsPathOnly` - Only generate/update path data, skip filling/stroking
  - `UIGraphicsUseColorEmoji` - Enable a color emoji atlas (an emoji font must be supplied by the application)
- **Constant:** `UIGraphicsDefaultOptions` - Recommended default flags

#### `struct UIKeyStates`
- **Purpose:** Tracks currently pressed keyboard keys (up to 32)
- **Fields:**
  - `_keys[UIInputStateMaxKeys]` (NSUInteger) - Array of pressed key codes
  - `_count` (NSUInteger) - Number of currently pressed keys
- **Functions:**
  - `UIKeyStatesInit(state)` - Initialize key states
  - `UIKeyStatesReset(state)` - Reset (clear all) key states
  - `UIKeyStatesGetPressedKeys(state, keys, count)` - Copy pressed keys into buffer, returns count
  - `UIKeyStatesHandleKeyDown(state, key)` - Record a key-down event (deduplicates)
  - `UIKeyStatesHandleKeyUp(state, key)` - Record a key-up event

#### `struct UIInputState`
- **Purpose:** Captures mouse and keyboard state for interactive drawing/demos
- **Fields:**
  - `timestamp` (mulle_absolutetime_t) - Time when input was captured
  - `locationInWindow` (CGPoint) - Mouse position in window coordinates
  - `buttonStates` (NSUInteger) - Bitmask of mouse button states
  - `keyModifiers` (NSUInteger) - Bitmask of modifier keys (Shift, Ctrl, etc.)
  - `keyStates` (struct UIKeyStates) - Currently pressed keys
- **Macros:**
  - `UIInputStateMaxKeys` (32) - Maximum concurrent keys tracked
  - `UIKeyStatesMaxKeys` - Alias for UIInputStateMaxKeys
- **Functions:**
  - `UIInputStateMake(locationInWindow, buttonStates, keyModifiers)` - Create an input state
  - `UIInputStateInit(p, locationInWindow, buttonStates, keyModifiers)` - Initialize (auto-timestamps with mulle_absolutetime_now)
  - `UIInputStateInitWithTimestamp(p, timestamp, locationInWindow, buttonStates, keyModifiers)` - Initialize with explicit timestamp
  - `UIInputStateDone(p)` - Cleanup (currently no-op)
  - `UIInputStateGetKeyStates(state)` - Get pointer to `struct UIKeyStates` within the state

### 3.2. `UIEdgeInsets.h` - Inset Geometry

#### `UIEdgeInsets` (typedef)
- **Purpose:** Represents insets from the edges of a rectangle
- **Underlying Type:** `struct MulleEdgeInsets` from mulle-geometry
- **Fields:** top, left, bottom, right (all CGFloat)
- **Functions:**
  - `UIEdgeInsetsMake(top, left, bottom, right)` - Create edge insets
  - `UIEdgeInsetsEqualToEdgeInsets(insets1, insets2)` - Compare two insets
  - `UIEdgeInsetsInsetRect(rect, insets)` - Shrink a rect by insets
  - `CGRectInsetWithInsets(rect, insets)` - Same as above (alias)
  - `UIEdgeInsetsExtrudeRect(rect, insets)` - Expand a rect by insets
- **Constant:** `UIEdgeInsetsZero` - All insets are zero

### 3.3. `UIGraphicsBackend.h` - Graphics Backend Detection

#### `UIGraphicsBackend` (enum)
- **Purpose:** Identifies the graphics rendering backend in use
- **Values:**
  - `UIGraphicsBackendNone` (-1) - No backend
  - `UIGraphicsBackendDefault` (0) - Use default for platform
  - `UIGraphicsBackendGL3` - OpenGL 3.x with deprecated functions
  - `UIGraphicsBackendGL3Forward` - OpenGL 3.x forward-compatible
  - `UIGraphicsBackendGL3_2` - OpenGL 3.2 with deprecated functions
  - `UIGraphicsBackendGL3_2Forward` - OpenGL 3.2 forward-compatible
  - `UIGraphicsBackendGLES2` - OpenGL ES 2.0
  - `UIGraphicsBackendGLES3` - OpenGL ES 3.0
  - `UIGraphicsBackendVulkan1` - Vulkan 1.x (future)
  - `UIGraphicsBackendMetal2` - Metal 2.x (future)
  - `UIGraphicsBackendDirectX11` - DirectX 11 (future)
  - `UIGraphicsBackendDirectX12` - DirectX 12 (future)
  - `UIGraphicsBackendTerminal` - Terminal/console rendering
- **Query Functions:**
  - `UIGraphicsBackendUTF8String(backend)` - Get string name
  - `UIGraphicsBackendSupportsOpenGL3(backend)` - Check for OpenGL 3 support
  - `UIGraphicsBackendSupportsOpenGL(backend)` - Check for any OpenGL support
  - `UIGraphicsBackendSupportsOpenGLES(backend)` - Check for OpenGL ES support
  - `UIGraphicsBackendSupportsDeprecatedOpenGL(backend)` - Check if deprecated functions allowed

#### `@protocol UIOSGraphicsContext`
- **Purpose:** Protocol for objects that expose their graphics backend
- **Property:** `backend` (readonly, UIGraphicsBackend) - The backend in use
- **Optional Method:** `-backendDevicePointer` - Returns a void pointer to the native device object (e.g., D3D11 device, Vulkan device, etc.)

### 3.4. `UIGraphicsDrawing.h` - Simple Drawing Protocol

#### `@protocol UIGraphicsDrawing`
- **Purpose:** Protocol defining simple drawing operations for debugging and basic rendering
- **Methods:**
  - `fillRect:hexColor:` - Fill a rectangle with a solid color
  - `blitRect:image:scale:` - Copy image bits directly to framebuffer (no compositing)
  - `drawRect:image:scale:` - Draw an image (possibly vector) in a rectangle
  - `fillRect:bitmap:scale:` - Fill rectangle with a bitmap
  - `strokeRect:strokeWidth:hexColor:` - Outline a rectangle
  - `fillCircle:hexColor:` - Fill a circle
  - `strokeCircle:strokeWidth:hexColor:` - Outline a circle
  - `fillPoint:pointSize:hexColor:` - Draw a small filled square
  - `strokeLineFromPoint:toPoint:strokeWidth:hexColor:` - Draw a line
  - `fillPath:hexColor:` - Fill a path
  - `strokePath:strokeWidth:hexColor:` - Outline a path
  - `drawAtPoint:textUTF8String:fontNameUTF8String:fontSize:hexColor:` - Simple text drawing
- **Note:** Colors are specified as hex integers (e.g., 0xFF0000 for red) since CGColor is not yet available

### 3.5. `UITextTypes.h` - Text Rendering Types

#### `UITextAlignment` (enum)
- **Purpose:** Horizontal text alignment
- **Values:** UITextAlignmentLeft (0), UITextAlignmentRight (1), UITextAlignmentCenter (2)
- **Function:** `UITextAlignmentUTF8String(mode)` - Get string name

#### `UITextVerticalAlignment` (enum)
- **Purpose:** Vertical text alignment
- **Values:**
  - UITextAlignmentBaseline (0) - Vertically center the row block (default; equals Top for a single row)
  - UITextAlignmentTop (1) - First row baseline one ascender below the top
  - UITextAlignmentBottom (2) - Last row sits on the bottom edge
  - UITextAlignmentMiddle (3) - Vertically center the row block; single-row baseline is at (height - lineHeight) / 2 + ascender, so the baseline sits slightly below the canvas center line unless ascender == descender
  - UITextAlignmentFill (4) - Scale font to fill height
- **Function:** `UITextVerticalAlignmentUTF8String(mode)` - Get string name

#### `NSLineBreakMode` (enum)
- **Purpose:** Line breaking behavior for multi-line text
- **Values:** NSLineBreakByClipping, NSLineBreakByWordWrapping
- **Function:** `NSLineBreakModeUTF8String(mode)` - Get string name

#### `struct UIGlyphPosition`
- **Purpose:** Position and bounds of a single glyph in rendered text
- **Fields:**
  - `str` (char*) - Pointer to glyph's position in input string
  - `x` (float) - Logical x-coordinate of glyph
  - `minx, maxx` (float) - Horizontal bounds of glyph shape
  - `miny, maxy` (float) - Vertical bounds of glyph shape
- **Functions:**
  - `UIGlyphPositionGetUTF8Characters(pos)` - Get character pointer
  - `UIGlyphPositionGetVisualBounds(pos)` - Get visual bounding rect
  - `UIGlyphPositionGetVisualBoundsWithBlurAndScale(pos, blur, scale)` - Get bounds accounting for blur/scale
  - `UIGlyphPositionGetPixelBounds(pos)` - Get integer pixel bounds
  - `UIGlyphPositionHasStrokes(pos)` - Check if glyph has rendered strokes
  - `UIGlyphPositionSearch(glyphs, nGlyphs, x)` - Binary search to find glyph at x position

#### `struct UITextRow`
- **Purpose:** Represents one row of text in multi-line layout
- **Fields:**
  - `range` (NSRange) - Byte range in original UTF-8 string
  - `width` (float) - Horizontal advance width (includes trailing spaces)
  - `minx, maxx` (float) - Visual bounds (excludes trailing spaces)
- **Functions:**
  - `UITextRowGetUTF8Characters(row, text)` - Get pointer to row's text
  - `UITextRowGetLength(row)` - Get byte length of row
- **Note:** The width field differs from (maxx - minx) due to trailing whitespace, kerning, and alignment

### 3.6. `UILayoutContext.h` - Text Layout Protocol

#### `struct UILayoutInfo`
- **Purpose:** Layout information passed from views to layers
- **Fields:**
  - `rect` (CGRect) - Available layout rectangle
  - `padding` (UIEdgeInsets) - Padding to apply
  - `context` (id<UILayoutContext>) - Layout context for measurements
- **Function:** `UILayoutInfoMake(rect, padding, context)` - Create layout info

#### `@protocol UILayoutContext`
- **Purpose:** Comprehensive protocol for text measurement and layout
- **Font and Style Configuration:**
  - `-setFontSize:` - Set font size for rendering
  - `-setCombinedTextAlignment:` - Set combined alignment flags
  - `-setTextLetterSpacing:` - Set letter spacing
  - `-setTextLineHeight:` - Set line height
  - `-setTextAlignment:` - Set horizontal alignment
  - `-setLineBreakMode:` - Set line breaking mode
  - `-useDefaultFont` - Switch to default font
  - `-useFontWithNameUTF8String:` - Switch to named font (returns BOOL for success)
- **State Management:**
  - `-pushGraphicsState` - Save current font/layout state (returns opaque state pointer)
  - `-popGraphicsState:` - Restore previously saved state
  - **Note:** Can nest up to ~8 levels; uses underlying graphics context
- **Font Metrics:**
  - `-textMetrics` - Returns struct CGTextMetrics with ascender, descender, lineHeight
- **Single-Line Text Measurement:**
  - `-getTextBounds:text:length:` - Calculate bounding box and return horizontal advance
  - `-visualBoundsOfText:length:` - Calculate precise visual bounding box
  - `-getGlyphPositions:count:text:length:` - Get position data for each glyph
- **Multi-Line Text Measurement:**
  - `-getTextRows:count:textRowSize:text:length:breakRowWidth:` - Break text into rows
  - `-boundsOfTextRows:count:` - Calculate bounding box for multiple rows

### 3.7. `MulleUIResourceMap.h` - Resource Management

#### `struct MulleUIResourceStorage`
- **Purpose:** Storage structure for managing resources tied to a container
- **Fields:** Internal - `_resources` (map), `_loanedResources` (set), callback selectors
- **Lifecycle:** Initialize with `_initResourceStorage:`, finalize with `_finalizeResourceStorage:`, cleanup with `_doneResourceStorage:`

#### `MulleUIResourceStorageKey_t`
- **Purpose:** Type-safe key for resource lookup
- **Macros:**
  - `MulleUIResourceStorageKeyDefine(name)` - Declare a static key
  - `MulleUIResourceStorageKey(name)` - Get pointer to key
  - `MulleUIResourceStorageKeyDeclare(name)` - Declare external key

#### `@protocol MulleUIResourceMap` (declared as `@mixin MulleUIResourceMap < NSObject>`)
- **Purpose:** Mixin protocol for objects that manage a collection of resources
- **`@required` Methods:**
  - `-_resourceStorage` - Return pointer to storage struct (threadsafe)
  - `-debuggingFlags` - Return debug flags (threadsafe)
- **Lifecycle Methods:**
  - `-_initResourceStorage:` - Initialize resource storage in -init
  - `-_initResourceStorage:callbackSelectors:` - Initialize with callbacks for add/remove
  - `-_finalizeResourceStorage:` - Finalize all resources in -finalize
  - `-_doneResourceStorage:` - Cleanup storage in -dealloc
- **Resource Management (Retained):**
  - `-setResource:forKey:` - Store resource with key, retaining it
  - `-addResource:` - Add unnamed resource, retaining it
  - `-retainResource:` - Upgrade an assigned resource to retained
- **Resource Management (Not Retained):**
  - `-assignResource:forKey:` - Store resource with key, not retaining
  - `-assignResource:` - Add unnamed resource, not retaining
  - `-_assignResource:forKey:` - Assign without callback
  - `-releaseResource:` - Downgrade a retained resource to assigned
- **Resource Retrieval:**
  - `-resourceForKey:` - Get resource by key
  - `-containsResource:` - Check if resource exists
- **Resource Removal:**
  - `-removeResource:` - Remove specific resource
  - `-removeResourceForKey:` - Remove resource by key (also releases if retained)
  - `-_removeResourceForKey:` - Remove without callback
  - `-removeAllResources` - Remove all resources
- **Thread Access Protocol:**
  - `-mulleGainAccessToResourcesWithUniquingSet:` - Gain access to resources (threadsafe)
  - `-mulleRelinquishAccessToResourcesWithUniquingSet:` - Release access (threadsafe)

**Key Design Pattern:** Resources are objects whose lifetime is tied to a container (e.g., CGImages tied to a CGContext). The container does not retain "assigned" resources but will finalize them. "Set" resources are retained. This prevents circular references while ensuring cleanup.

### 3.8. `MullePointHistory.h` - Point Tracking

#### `struct MullePointHistoryItem`
- **Purpose:** Single timestamped point in history
- **Fields:**
  - `timestamp` (mulle_absolutetime_t) - Absolute time of point
  - `point` (CGPoint) - Position at that time
- **Function:** `MullePointHistoryItemPrintf(fp, item)` - Print item for debug

#### `struct MullePointHistory`
- **Purpose:** Circular buffer tracking recent point positions (e.g., for gesture velocity)
- **Fields:**
  - `items[8]` - Array of history items
  - `i` (unsigned int) - Current index
- **Functions:**
  - `MullePointHistoryAdd(p, timestamp, point)` - Add point if enough time elapsed (>0.01s)
  - `_MullePointHistoryAdd(p, timestamp, point)` - Add point unconditionally
  - `MullePointHistoryStart(p, timestamp, point)` - Initialize history with point
  - `MullePointHistoryGetItemForTimestamp(p, timestamp)` - Get historical position at time
  - `MullePointHistoryPrint(fp, p)` - Print history for debug

### 3.9. `MulleCursorProtocol.h` - Cursor Positioning

#### `MulleCursorPosition` (typedef)
- **Purpose:** Text cursor position as 2D coordinates (row, column)
- **Underlying Type:** CGPixelPoint
- **Functions:**
  - `MulleCursorPositionMake(x, y)` - Create position
  - `MulleCursorPositionIsNull(pos)` - Check if null (x == INTPTR_MIN)
  - `MulleCursorPositionIsMax(pos)` - Check if max (x == INTPTR_MAX)
  - `MulleCursorPositionIsResolved(pos)` - Check if valid position
- **Constants:**
  - `MulleCursorPositionNull` - Sentinel for no position
  - `MulleCursorPositionMax` - Sentinel for end position

#### `@protocol MulleCursor`
- **Purpose:** Protocol for objects that support text cursor/caret positioning
- **Properties:**
  - `editing` (BOOL) - Whether object is in editing mode
  - `cursorPosition` (MulleCursorPosition) - Current cursor position
- **Methods:**
  - `-cursorPositionForPoint:` - Convert mouse location to cursor position
  - `-offsetNeededToMakeCursorVisible` - Get scroll offset to show cursor
  - `-maxCursorPosition` - Get maximum valid cursor position

### 3.10. `MulleUINamedObject.h` - Named Object Protocol

#### `@protocol MulleUINamedObject` (declared as `@mixin MulleUINamedObject < NSObject>`)
- **Purpose:** Mixin protocol for objects that have a UTF-8 string name
- **Required Property:**
  - `nameUTF8String` (char*, readonly) - Get object's name (threadsafe)
- **Optional Methods:**
  - `-UTF8String` - Get string representation
  - `-nonLockingUTF8String` - Get string without locking (threadsafe)
  - `-colorizerPrefixUTF8String` - Get optional colorizer prefix for logging (threadsafe)

### 3.11. Utility Functions and Debugging

#### `mulleui-log.h` - Logging Utilities
- `mulleui_log(char *format, ...)` - Thread-safe logging with printf-style formatting
- `mulleui_log_function(char *functionname, char *format, ...)` - Log with function name prefix
- `mulleui_log_object_method(id obj, char *method, char *format, ...)` - Log with object and method prefix (Obj-C only)
- **Format String Rule:** Do NOT use `%@` in format strings. Use `%-#@` for no-color and `%#@` for color strings, which are thread-safe.
- **Control Variables:**
  - `mulleui_log_prefix_bits` (unsigned int, global) - Bitmask controlling which prefixes appear (time, thread, object, function, method)
  - `mulleui_log_suppressor` (unsigned int, global) - Non-zero value suppresses logging (e.g., during mouse events)
  - `mulleui_log_fp` (FILE*, global) - Output file pointer (defaults to stderr)
- **Convenience Macros:**
  - `MulleUICLog(format, ...)` - C function logging via `mulleui_log_function`
  - `MulleUICDebugLog(format, ...)` - C debug-only logging (only with DEBUG)
  - `MulleUILog(format, ...)` - Obj-C logging via `mulleui_log_object_method` with self
  - `MulleUIDebugLog(format, ...)` - Obj-C debug-only logging (only with DEBUG)

#### `mulleui-debug.h` - Debug Utilities
- Debug helpers for UI development
- Memory and object lifecycle debugging support

#### `mulle-pointerarray+ObjC.h` - Pointer Array Extensions
- Objective-C category on mulle_pointerarray for easier use with objects

### 3.12. UTF8String Extensions

These headers provide human-readable string representations of geometry and time
types for debugging and logging. All functions return a `char *` string. The
public functions are declared with the `MULLE_UI_BASE_GLOBAL` export attribute
(resolves to `MULLE_C_GLOBAL` when building the library, `extern` when the
library is linked dynamically), so they are callable from other libraries and
binaries.

#### `CGGeometry+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * CGFloat2UTF8String( CGFloat2 value);`
- `MULLE_UI_BASE_GLOBAL char * CGFloat3UTF8String( CGFloat3 value);`
- `MULLE_UI_BASE_GLOBAL char * CGFloat4UTF8String( CGFloat4 value);`
- Inline wrappers over the above: `CGPointUTF8String( CGPoint value)`, `CGSizeUTF8String( CGSize value)`, `CGVectorUTF8String( CGVector value)`, `CGRectUTF8String( CGRect value)`, `CAPolarPointUTF8String( CAPolarPoint value)`, `CACircleUTF8String( CACircle value)`.

#### `CGAffineTransform+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * CGAffineTransformUTF8String( CGAffineTransform *xform);`
- Inline wrapper: `CGAffineTransformRefUTF8String( CGAffineTransform xform)` (passes `&xform`).

#### `CGBitmap+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * CGPixelPointUTF8String(CGPixelPoint point);`
- `MULLE_UI_BASE_GLOBAL char * CGPixelRectUTF8String( CGPixelRect rect);`
- Inline wrapper: `CGPixelSizeUTF8String( CGPixelSize size)`.

#### `CGContentMode+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * CGContentModeUTF8String( CGContentMode);`

#### `CGFrameInfo+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * CGWindowInfoUTF8String( struct CGWindowInfo *info);`
- `MULLE_UI_BASE_GLOBAL char * CGFrameInfoUTF8String( struct CGFrameInfo *info);`

#### `CGPath+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * CGPathUTF8String( CGPath *p);`
- `MULLE_UI_BASE_GLOBAL void mulle_buffer_add_cgpath_utf8string( struct mulle_buffer *buffer, CGPath *path);` (appends the path string to a `mulle_buffer`).

#### `UIEdgeInsets+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * UIEdgeInsetsUTF8String( UIEdgeInsets insets);` (same semantics as `MulleEdgeInsetsUTF8String`, but does not require the full MulleGraphics dependency).

#### `mulle-time+UTF8String.h`
- `MULLE_UI_BASE_GLOBAL char * mulle_timeintervalrange_utf8string( struct mulle_timeintervalrange range);`
- `MULLE_UI_BASE_GLOBAL char * mulle_absolutetimerange_utf8string( struct mulle_absolutetimerange range);`
- `MULLE_UI_BASE_GLOBAL char * mulle_relativetimerange_utf8string( struct mulle_relativetimerange range);`
- `MULLE_UI_BASE_GLOBAL char * mulle_calendartimerange_utf8string( struct mulle_calendartimerange range);`

## 4. Performance Characteristics

**MulleUIResourceMap:**
- O(1) average case for resource lookup by key (hash map)
- O(n) for finalization (must finalize all resources)
- Memory overhead: One pointer map and one set per container
- Thread-safety: Requires external synchronization via mulleGainAccessToResources/mulleRelinquishAccessToResources

**MullePointHistory:**
- O(1) for adding points (circular buffer)
- O(n) for searching by timestamp (linear search of 8 items)
- Fixed memory: 8 history items always allocated
- No dynamic allocation
- No thread-safety

**UIGlyphPositionSearch:**
- O(log n) binary search through glyph positions
- Requires glyphs to be in sorted order by x position

**Text Layout (UILayoutContext):**
- Performance depends on backend implementation (typically NanoVG)
- Font metrics: Fast, typically cached
- Single-line bounds: O(n) in text length, requires shaping
- Multi-line breaking: O(n × m) where n=text length, m=average row length
- Glyph positions: O(n) in text length, one pass

**Graphics Backend Detection:**
- O(1) bit operations to query backend capabilities
- No dynamic dispatch

**General Thread-Safety:**
- Most methods are NOT thread-safe unless marked with MULLE_OBJC_THREADSAFE_METHOD
- UI operations should typically be on the main thread (MULLE_UI_MAIN_THREAD_ONLY)
- Resource maps require explicit synchronization via gain/relinquish methods

## 5. AI Usage Recommendations & Patterns

### Best Practices

1. **Resource Management:** Always use MulleUIResourceMap for graphics resources (images, fonts) tied to a context. Prefer `assignResource:forKey:` for resources that should not outlive the container.

2. **Text Layout Workflow:**
   ```
   1. Configure font and style (-setFontSize:, -setTextAlignment:, etc.)
   2. Push graphics state if you'll restore later (-pushGraphicsState)
   3. Perform measurements (-getTextBounds:, -getTextRows:, etc.)
   4. Pop graphics state if needed (-popGraphicsState:)
   ```

3. **Backend Detection:** Use the backend query functions to adapt behavior:
   ```objective-c
   if( UIGraphicsBackendSupportsOpenGL( backend))
   {
      // Use OpenGL-specific features
   }
   ```

4. **Key Management for Resources:** Always use static storage for resource keys:
   ```objective-c
   static MulleUIResourceStorageKeyDefine( MyResource);
   [context assignResource:obj forKey:MulleUIResourceStorageKey( MyResource)];
   ```

5. **Coordinate System:** Be aware that MulleUIBase builds on mulle-gfx geometry types. Coordinate systems may vary by backend (typically top-left origin for UI, but verify).

### Common Pitfalls

1. **Don't retain assigned resources:** When using `assignResource:`, do NOT retain the resource separately or you'll create lifecycle issues.

2. **Text measurement invalidation:** Glyph positions and text rows contain pointers into the original string. If you modify or deallocate the string, these become invalid.

3. **Backend assumptions:** Don't assume OpenGL. Always check backend capabilities, especially when targeting mobile (ES) or non-graphical (Terminal) backends.

4. **State nesting limits:** You can only nest 8 levels of pushGraphicsState/popGraphicsState. Don't create deep nesting.

5. **Resource key storage:** Using non-static storage (local variables, heap) for resource keys will cause lookup failures. Keys are compared by pointer address.

6. **Threading:** Most methods are not thread-safe. Ensure UI operations are on the main thread and use the gain/relinquish pattern for resource map access from other threads.

7. **Width vs. Visual Bounds:** UITextRow's `width` field includes trailing whitespace and is for cursor positioning, while `maxx - minx` is the visual extent for rendering.

### Idiomatic Usage

**Text Measurement Pattern:**
```objective-c
id <UILayoutContext>   context;
CGRect                 bounds;
float                  advance;

[context setFontSize:14.0];
[context setTextAlignment:UITextAlignmentLeft];

advance = [context getTextBounds:&bounds
                            text:"Hello World"
                          length:0];  // 0 = null-terminated
// bounds now contains tight bounding box
// advance is horizontal extent for next text
```

**Multi-line Layout Pattern:**
```objective-c
struct UITextRow   rows[ 100];
NSInteger          count;
CGRect             bounds;

[context setLineBreakMode:NSLineBreakByWordWrapping];
count = [context getTextRows:rows
                       count:100
                 textRowSize:sizeof( struct UITextRow)
                        text:longText
                      length:strlen( longText)
               breakRowWidth:300.0];

bounds = [context boundsOfTextRows:rows count:count];
// Now render each row...
```

**Resource Map Pattern:**
```objective-c
@interface MyContext : NSObject <MulleUIResourceMap>
{
   struct MulleUIResourceStorage   _storage;
}
@end

@implementation MyContext

- (struct MulleUIResourceStorage *) _resourceStorage
{
   return( &_storage);
}

- (NSUInteger) debuggingFlags { return( 0); }

- (id) init
{
   self = [super init];
   [self _initResourceStorage:&_storage];
   return( self);
}

- (void) finalize
{
   [self _finalizeResourceStorage:&_storage];
   [super finalize];
}

- (void) dealloc
{
   [self _doneResourceStorage:&_storage];
   [super dealloc];
}

@end
```

## 6. Integration Examples

### Example 1: Using Resource Map with Graphics Context

```objective-c
#import <MulleUIBase/MulleUIBase.h>

// Define a resource key in static storage
static MulleUIResourceStorageKeyDefine( MyFont);

@interface GraphicsContext : NSObject <MulleUIResourceMap>
{
   struct MulleUIResourceStorage   _resourceStorage;
}
@end

@implementation GraphicsContext

- (struct MulleUIResourceStorage *) _resourceStorage
{
   return( &_resourceStorage);
}

- (NSUInteger) debuggingFlags
{
   return( 0);
}

- (id) init
{
   self = [super init];
   [self _initResourceStorage:&_resourceStorage];
   return( self);
}

- (void) finalize
{
   // This will finalize all resources when context is finalized
   [self _finalizeResourceStorage:&_resourceStorage];
   [super finalize];
}

- (void) dealloc
{
   [self _doneResourceStorage:&_resourceStorage];
   [super dealloc];
}

- (void) loadFont:(id) font
{
   // Resource is NOT retained by context but will be finalized with it
   [self assignResource:font 
                 forKey:MulleUIResourceStorageKey( MyFont)];
}

- (id) currentFont
{
   return( [self resourceForKey:MulleUIResourceStorageKey( MyFont)]);
}

@end

int main( void)
{
   GraphicsContext   *context;
   id                font;

   @autoreleasepool
   {
      context = [GraphicsContext instance];
      font    = [NSObject instance]; // Placeholder for actual font
      
      [context loadFont:font];
      // font is now managed by context
      // When context is finalized, font will be too
   }
   
   return( 0);
}
```

### Example 2: Text Layout and Measurement

```objective-c
#import <MulleUIBase/MulleUIBase.h>

void measureAndLayoutText( id <UILayoutContext> context)
{
   char                 *text;
   CGRect               bounds;
   float                advance;
   struct UITextRow     rows[ 20];
   NSInteger            rowCount;
   CGRect               totalBounds;
   void                 *state;

   text = "The quick brown fox jumps over the lazy dog.";

   // Configure text style
   [context setFontSize:16.0];
   [context setTextAlignment:UITextAlignmentLeft];
   
   // Save state in case we need to restore
   state = [context pushGraphicsState];
   
   // Measure single line
   advance = [context getTextBounds:&bounds
                               text:text
                             length:0];
   
   printf( "Single line: width=%.2f, bounds=(%.2f,%.2f,%.2f,%.2f)\n",
           advance,
           bounds.origin.x,
           bounds.origin.y,
           bounds.size.width,
           bounds.size.height);
   
   // Break into multiple lines
   [context setLineBreakMode:NSLineBreakByWordWrapping];
   
   rowCount = [context getTextRows:rows
                             count:20
                       textRowSize:sizeof( struct UITextRow)
                              text:text
                            length:strlen( text)
                     breakRowWidth:200.0];
   
   printf( "Broken into %ld rows\n", (long) rowCount);
   
   totalBounds = [context boundsOfTextRows:rows count:rowCount];
   
   printf( "Total bounds: (%.2f,%.2f,%.2f,%.2f)\n",
           totalBounds.origin.x,
           totalBounds.origin.y,
           totalBounds.size.width,
           totalBounds.size.height);
   
   // Restore state
   [context popGraphicsState:state];
}
```

### Example 3: Glyph Hit Testing for Text Selection

```objective-c
#import <MulleUIBase/MulleUIBase.h>

NSUInteger findGlyphAtPosition( id <UILayoutContext> context,
                                char *text,
                                CGFloat xPosition)
{
   struct UIGlyphPosition   positions[ 256];
   NSUInteger               count;
   uintptr_t                index;

   // Get glyph positions
   count = [context getGlyphPositions:positions
                                count:256
                                 text:text
                               length:strlen( text)];
   
   if( ! count)
      return( mulle_not_found_e);
   
   // Binary search for glyph at x position
   index = UIGlyphPositionSearch( positions, count, xPosition);
   
   return( index);
}

void handleTextClick( id <UILayoutContext> context,
                      char *text,
                      CGPoint clickPoint)
{
   NSUInteger   glyphIndex;
   char         *glyphChar;

   [context setFontSize:14.0];
   
   glyphIndex = findGlyphAtPosition( context, text, clickPoint.x);
   
   if( glyphIndex != mulle_not_found_e)
   {
      struct UIGlyphPosition   positions[ 256];
      
      [context getGlyphPositions:positions
                           count:256
                            text:text
                          length:strlen( text)];
      
      glyphChar = UIGlyphPositionGetUTF8Characters( &positions[ glyphIndex]);
      printf( "Clicked on glyph at index %lu: '%c'\n",
              (unsigned long) glyphIndex,
              *glyphChar);
   }
}
```

### Example 4: Point History for Gesture Velocity

```objective-c
#import <MulleUIBase/MulleUIBase.h>

@interface ScrollView : NSObject
{
   struct MullePointHistory   _history;
}
@end

@implementation ScrollView

- (void) touchBeganAtPoint:(CGPoint) point
                 timestamp:(mulle_absolutetime_t) time
{
   // Initialize history with starting point
   MullePointHistoryStart( &_history, time, point);
}

- (void) touchMovedToPoint:(CGPoint) point
                 timestamp:(mulle_absolutetime_t) time
{
   // Add new point (throttled to 0.01s intervals)
   MullePointHistoryAdd( &_history, time, point);
}

- (CGPoint) velocityAtEndOfGesture:(mulle_absolutetime_t) endTime
{
   struct MullePointHistoryItem   oldItem;
   struct MullePointHistoryItem   currentItem;
   CGPoint                        velocity;
   CGFloat                        dt;

   // Get position from 0.1 seconds ago
   oldItem     = MullePointHistoryGetItemForTimestamp( &_history,
                                                       endTime - 0.1);
   currentItem = _history.items[ _history.i];
   
   dt = currentItem.timestamp - oldItem.timestamp;
   if( dt > 0.0)
   {
      velocity.x = (currentItem.point.x - oldItem.point.x) / dt;
      velocity.y = (currentItem.point.y - oldItem.point.y) / dt;
   }
   else
   {
      velocity = CGPointMake( 0, 0);
   }
   
   return( velocity);
}

@end
```

### Example 5: Graphics Backend Adaptation

```objective-c
#import <MulleUIBase/MulleUIBase.h>

void configureGraphicsOptions( UIGraphicsBackend backend,
                                UIGraphicsOptions *options)
{
   // Start with defaults
   *options = UIGraphicsDefaultOptions;
   
   if( backend == UIGraphicsBackendTerminal)
   {
      // Terminal doesn't support anti-aliasing
      *options &= ~UIGraphicsEdgeAntiAliasing;
      *options &= ~UIGraphicsUseMSAA;
   }
   else if( UIGraphicsBackendSupportsOpenGLES( backend))
   {
      // GLES might have limited MSAA
      if( backend == UIGraphicsBackendGLES2)
         *options &= ~UIGraphicsUseMSAA;
   }
   else if( UIGraphicsBackendSupportsDeprecatedOpenGL( backend))
   {
      // Can use all features
      *options |= UIGraphicsUseMSAA;
   }
   
   printf( "Backend: %s\n",
           UIGraphicsBackendUTF8String( backend));
   printf( "Options: 0x%lx\n", (unsigned long) *options);
}

@protocol UIOSGraphicsContext;

void printBackendInfo( id <UIOSGraphicsContext> context)
{
   UIGraphicsBackend   backend;
   
   backend = [context backend];
   
   printf( "Graphics Backend: %s\n",
           UIGraphicsBackendUTF8String( backend));
   printf( "  OpenGL 3 support: %d\n",
           UIGraphicsBackendSupportsOpenGL3( backend));
   printf( "  OpenGL ES support: %d\n",
           UIGraphicsBackendSupportsOpenGLES( backend));
   printf( "  Deprecated calls allowed: %d\n",
           UIGraphicsBackendSupportsDeprecatedOpenGL( backend));
}
```

### Example 6: Cursor Positioning Protocol

```objective-c
#import <MulleUIBase/MulleUIBase.h>

@interface TextField : NSObject <MulleCursor>
{
   BOOL                  _editing;
   MulleCursorPosition   _cursorPosition;
   char                  *_text;
}
@end

@implementation TextField

- (BOOL) isEditing
{
   return( _editing);
}

- (void) setEditing:(BOOL) flag
{
   _editing = flag;
}

- (MulleCursorPosition) cursorPosition
{
   return( _cursorPosition);
}

- (void) setCursorPosition:(MulleCursorPosition) pos
{
   _cursorPosition = pos;
}

- (MulleCursorPosition) cursorPositionForPoint:(CGPoint) mouseLocation
{
   // Convert click point to cursor position
   // Simplified: each character is 10 pixels wide
   NSInteger   column;
   
   column = (NSInteger) (mouseLocation.x / 10.0);
   
   return( MulleCursorPositionMake( column, 0));
}

- (CGFloat) offsetNeededToMakeCursorVisible
{
   // Return scroll offset needed to show cursor
   return( 0.0);
}

- (MulleCursorPosition) maxCursorPosition
{
   NSInteger   length;
   
   length = _text ? strlen( _text) : 0;
   return( MulleCursorPositionMake( length, 0));
}

- (void) handleClick:(CGPoint) point
{
   MulleCursorPosition   pos;
   
   pos = [self cursorPositionForPoint:point];
   
   if( MulleCursorPositionIsResolved( pos))
   {
      [self setCursorPosition:pos];
      printf( "Cursor at column %ld\n", (long) pos.x);
   }
}

@end
```

## 7. Dependencies

MulleUIBase directly depends on:

- **mulle-gfx** - Provides low-level C graphics primitives including CGPoint, CGRect, CGSize, CGFloat, MulleEdgeInsets, CGBitmap, CGPath, CGAffineTransform, and other geometry types. MulleUIBase wraps these with UIKit-compatible names and Objective-C interfaces.

- **MulleObjC** - The Objective-C runtime and foundation classes. Provides NSObject, protocols, NSRange, and core Objective-C functionality.

- **mulle-objc-list** - Build tool dependency for managing Objective-C class lists (marked as no-header, no-link).

MulleUIBase sits at the foundation of the MulleUI stack and is depended upon by higher-level frameworks like MulleCG (CoreGraphics), MulleCA (CoreAnimation), and MulleUIApplication.
