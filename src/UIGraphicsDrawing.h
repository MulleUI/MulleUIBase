#import "import.h"

struct CGPath;

//
// use hexColor here, because we don't have CGColor yet
//
@protocol UIGraphicsDrawing


// some very simple draw commands for debugging
- (void) fillRect:(CGRect) rect
         hexColor:(NSUInteger) color;

- (void) drawRect:(CGRect) rect
            image:(id) image
            scale:(BOOL) scale;

- (void) drawBitmap:(struct CGBitmap) fb;

- (void) strokeRect:(CGRect) rect
              width:(CGFloat) width
           hexColor:(NSUInteger) color;

- (void) fillCircleAtPoint:(CGPoint) point
                    radius:(CGFloat) radius
                  hexColor:(NSUInteger) color;

- (void) strokeCircleAtPoint:(CGPoint) point
                      radius:(CGFloat) radius
                       width:(CGFloat) width
                    hexColor:(NSUInteger) color;

- (void) fillPoint:(CGPoint) point
             width:(CGFloat) width
          hexColor:(NSUInteger) color;

- (void) strokeLineFromPoint:(CGPoint) from
                     toPoint:(CGPoint) to
                       width:(CGFloat) strokeWidth
                    hexColor:(NSUInteger) color;

- (void) fillPath:(struct CGPath *) path
         hexColor:(NSUInteger) color;

- (void) strokePath:(struct CGPath *) path
              width:(CGFloat) strokeWidth
           hexColor:(NSUInteger) color;

- (void) drawAtPoint:(CGPoint) position
      textUTF8String:(char *) s
  fontNameUTF8String:(char *) fontNameUTF8String
            fontSize:(CGFloat) fontSize
            hexColor:(NSUInteger) color;

@end
