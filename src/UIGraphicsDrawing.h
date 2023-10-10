#import "import.h"

struct CGPath;

//
// use hexColor here, because we don't have CGColor yet
//
@protocol UIGraphicsDrawing


// some very simple draw commands for debugging
- (void) fillRect:(CGRect) rect
         hexColor:(NSUInteger) color;

//
// this will not composite, it will just copy bits into the framebuffer
// may or may not reset all state (don't use this, use drawRect: instead)
//
- (void) blitRect:(CGRect) rect
            image:(id) image
            scale:(BOOL) scale;

// image can be a vector image, so its not really a fill
- (void) drawRect:(CGRect) rect
            image:(id) image
            scale:(BOOL) scale;

- (void) fillRect:(CGPoint) position
           bitmap:(struct CGBitmap) fb
            scale:(BOOL) scale;

- (void) strokeRect:(CGRect) rect
        strokeWidth:(CGFloat) strokeWidth
           hexColor:(NSUInteger) color;

- (void) fillCircle:(CACircle) circle
           hexColor:(NSUInteger) color;

- (void) strokeCircle:(CACircle) circle
          strokeWidth:(CGFloat) width
             hexColor:(NSUInteger) color;

// just a tiny rect (how tiny is specified by width)
- (void) fillPoint:(CGPoint) point
         pointSize:(CGFloat) size
          hexColor:(NSUInteger) color;

- (void) strokeLineFromPoint:(CGPoint) from
                     toPoint:(CGPoint) to
                 strokeWidth:(CGFloat) strokeWidth
                    hexColor:(NSUInteger) color;

- (void) fillPath:(struct CGPath *) path
         hexColor:(NSUInteger) color;

- (void) strokePath:(struct CGPath *) path
        strokeWidth:(CGFloat) strokeWidth
           hexColor:(NSUInteger) color;

- (void) drawAtPoint:(CGPoint) position
      textUTF8String:(char *) s
  fontNameUTF8String:(char *) fontNameUTF8String
            fontSize:(CGFloat) fontSize
            hexColor:(NSUInteger) color;

@end
