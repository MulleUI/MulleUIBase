//
//  UIGraphicsDrawing.h
//  MulleUIBase
//
//  Copyright (c) 2023 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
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

- (void) fillRect:(CGRect) rect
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
