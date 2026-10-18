//
//  UITextTypes.h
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
#ifndef ui_text_types_h__
#define ui_text_types_h__

#import "import.h"

#include <stdint.h>


// there is no CAAlignment in mulle-layout
typedef NS_ENUM( NSUInteger, UITextAlignment)
{
   UITextAlignmentLeft   = 0x0,
   UITextAlignmentRight  = 0x1,
   UITextAlignmentCenter = 0x2,
   // UITextAlignmentLeftJustified,
   // UITextAlignmentLeftNatural,
};

MULLE_UI_BASE_GLOBAL
NS_ENUM_TABLE( UITextAlignment, 3);


static inline char   *UITextAlignmentUTF8String( UITextAlignment mode)
{
   return( NS_ENUM_PRINT( UITextAlignment, mode));
}// so these bits could be merged with above if so desired,
//
// UITextVerticalAlignment places the text block inside the layer's (inset)
// canvas. The value selects the y coordinate of the baseline of the first
// text row; the rect origin is added on top of that by the caller.
//
// Let height be the canvas height, rowsHeight = textLineHeight * nRows,
// ascender the font ascender and descender the (positive) font descender.
//
// single row (nRows == 1):
//   Top      -> ascender              (text sits at the very top)
//   Bottom   -> height - descender
//   Middle   -> (height - lineHeight) / 2 + ascender
//   Baseline -> ascender             (same as Top, see below)
//
// multiple rows:
//   Top      -> ascender
//   Bottom   -> height - rowsHeight + ascender
//   Middle   -> (height - rowsHeight) / 2 + ascender
//   Baseline -> the block is vertically centered:
//                 odd  nRows -> (height - rowsHeight + textLineHeight) / 2
//                 even nRows -> (height - rowsHeight) / 2 + ascender
//
// Middle puts the row block in the middle of the canvas, which for a single
// row is the same formula as for many rows (rowsHeight is then just that one
// line). Note that the baseline is therefore *not* on the center line: of the
// canvas the baseline sits a bit below it, unless ascender == descender.
//
// Note that for a single row, Baseline and Top yield the same position. The
// "centered block" behavior of Baseline only differs from Top once there is
// more than one row.
//
// Fill is special: it grows the font size so the text fills the canvas.
//
// The ascender/descender used are the font metrics, unless the text layer
// enables "useVisualBounds", in which case the actual rendered pixel bounds
// are used instead.
//
typedef NS_ENUM( NSUInteger, UITextVerticalAlignment)
{
   UITextAlignmentBaseline     = 0,  // block centered on the canvas (default)
   UITextAlignmentTop          = 1,
   UITextAlignmentBottom       = 2,
   UITextAlignmentMiddle       = 3,
   UITextAlignmentFill         = 4   // special: font size = canvas height
};


MULLE_UI_BASE_GLOBAL
NS_ENUM_TABLE( UITextVerticalAlignment, 5);


static inline char   *UITextVerticalAlignmentUTF8String( UITextVerticalAlignment mode)
{
   return( NS_ENUM_PRINT( UITextVerticalAlignment, mode));
}



typedef NS_ENUM( NSUInteger, NSLineBreakMode)
{
   NSLineBreakByClipping,
   NSLineBreakByWordWrapping
};

MULLE_UI_BASE_GLOBAL
NS_ENUM_TABLE( NSLineBreakMode, 2);

static inline char   *NSLineBreakModeUTF8String( NSLineBreakMode mode)
{
   return( NS_ENUM_PRINT( NSLineBreakMode, mode));
}


//
// struct UIGlyphPosition is exactly (sans a const) what NVGglyphPosition is, so its
// just/ a typecast internally
//
struct UIGlyphPosition
{
   char*   str;        // Position of the glyph in the input string.
   float   x;          // The x-coordinate of the logical glyph position.
   float   minx, maxx; // The bounds of the glyph shape.
   float   miny, maxy; // The bounds of the glyph shape.
};


static inline char   *UIGlyphPositionGetUTF8Characters( struct UIGlyphPosition *pos)
{
   return( pos ? pos->str : NULL);
}


//
// these are the bounds as the "actual" character has.
//

static inline CGRect   UIGlyphPositionGetVisualBounds( struct UIGlyphPosition *pos)
{
   CGFloat   pad;

   if( ! pos)
      return( CGRectNull);

   pad = 2;

   return( CGRectMake( pos->minx,
                       pos->miny,
                       (pos->maxx - pos->minx) - pad * 2,
                       (pos->maxy - pos->miny) - pad * 2));
}



static inline CGRect   UIGlyphPositionGetVisualBoundsWithBlurAndScale( struct UIGlyphPosition *pos,
                                                                       CGFloat blur,
                                                                       CGFloat scale)
{
   unsigned int   iblur;
   CGFloat        pad;
   CGFloat        minx, miny, maxx, maxy;
   float          gw, gh;
   float          xoff, yoff;
   float          x0, y0;
   float          x1, y1;

   if( ! pos)
      return( CGRectNull);

   // reverse engineer font info
   // MEMO:
   //
   // fontstash:  iter->iblur = (short)state->blur;
   //             if (iblur > 20) iblur = 20;
   //
   // nanovg:  float scale = nvg__getFontScale(state) * ctx->devicePxRatio;
   //          if( ! state->clearType)
   //            fonsSetBlur(fs, state->fontBlur*scale);
   //
   // we would need to premultiplyWithScale here, for that we'd need the
   // current transformation and devicePixelRation (actually context should
   // know that)
   //
   // The fons glyph stores the atlas coordinates in `fons__getGlyph()`:
   //
   // gw        = (x1-x0) + pad*2;
   // gh        = (y1-y0) + pad*2;
   // glyph->x0 = (short)gx;
   // glyph->y0 = (short)gy;
   // glyph->x1 = (short)(glyph->x0+gw);
   // glyph->y1 = (short)(glyph->y0+gh);
   //
   //
   // glyph->xadv = (short)(scale * advance * 10.0f);
   //
   // This is our ticket to get back at the font info...
   // glyph->xoff = (short)(x0 - pad);
   // glyph->yoff = (short)(y0 - pad);
   //
   // we can `pad` back from `glyph->blur + 2`;
   //
   // We can get `y0` back from `glyph->yoff + pad`;
   // We can get `y1` back from `(glyph->y1 - glyph->y0) - pad*2`;
   //
   // NOT SO FAST THOUGH: We don't get no glyph, we get a stinking FonsQUAD
   // nanovg uses FONS_ZERO_TOPLEFT, so assume *x = 0 and *y = 0...
   //
   // Each glyph has 2px border to allow good interpolation,
   // one pixel to prevent leaking, and one to allow good interpolation for rendering.
   // Inset the texture region by one pixel for correct interpolation.
   //
   // (2)
   // yoff = (short)(glyph->yoff+1);
   //
   // y0    = (float)(glyph->y0+1);
   // y1    = (float)(glyph->y1-1);
   //
   // ry    = floorf(*y + yoff);
   // q->y0 = ry;
   // q->y1 = ry + y1 - y0;
   //
   // OK now to get back at glyph->yoff, we need to do:
   //
   // glyph->yoff = q->y0 - 1;
   // the height is (q->y1 - q->y0) + 2; or ???
   //
   // (3)
   // With that now into nanovg:
   //
   // positions[npos].minx = nvg__minf(iter.x, q.x0) * invscale;
   // positions[npos].maxx = nvg__maxf(iter.nextx, q.x1) * invscale;
   // positions[npos].miny = q.y0 * invscale;
   // positions[npos].maxy = q.y1 * invscale;
   //
   // Its scaled back to our zoom level. OK so all the little factors
   // we need to multiply by scale.
   //

   // Need to get rid of invscale...
   minx = pos->minx / scale;
   miny = pos->miny / scale;
   maxx = pos->maxx / scale;
   maxy = pos->maxy / scale;

   // Now we can get the height
   // and width reversing (2)
   gw   = (maxx - minx) + 2.0;
   gh   = (maxy - miny) + 2.0;
   xoff = minx - 1.0;
   yoff = miny - 1.0;

   iblur = (unsigned int) blur;
   if( iblur > 20)
      iblur = 20;

   pad = 2 + iblur;

   x0 = xoff + pad;
   x1 = x0 + (gw)- pad * 2;

   y0 = yoff + pad;
   y1 = y0 + (gh)- pad * 2;

   return( CGRectMake( x0, y0, (x1 - x0),(y1 - y0)));
}


//
// these are the bounds as nvg uses them as index into the atlas
//
static inline CGPixelRect   UIGlyphPositionGetPixelBounds( struct UIGlyphPosition *pos)
{
   if( ! pos)
      return( CGPixelRectNull);

   return( CGPixelRectMake( (NSInteger) pos->minx,
                            (NSInteger) pos->miny,
                            (NSInteger) (pos->maxx - pos->minx),
                            (NSInteger) (pos->maxy - pos->miny)));
}


static inline int   UIGlyphPositionHasStrokes( struct UIGlyphPosition *p)
{
   return( p->miny != p->maxy);
}


// hit test: given an offset find the glyph
static inline uintptr_t
   UIGlyphPositionSearch( struct UIGlyphPosition *glyphs,
                          uintptr_t nGlyphs,
                          CGFloat x)
{
   int                      first;
   int                      last;
   int                      middle;
   struct UIGlyphPosition   *p;

   first  = 0;
   last   = (intptr_t) nGlyphs - 1;   // unsigned not good (need extra if)
   middle = (first + last) / 2;

   while( first <= last)
   {
      p = &glyphs[ middle];
      if( x >= p->minx && x <= p->maxx)
         return( middle);

      if( x > p->minx)
      {
         first = middle + 1;
      }
      else
         last = middle - 1;

      middle = (first + last) / 2;
   }

   return( mulle_not_found_e);
}



/*
struct UITextVisualBounds
{
   CGRect   bounds;
   CGFloat  top;
   CGFloat  bottom;
};


static inline struct UITextVisualBounds
   UITextVisualBoundsExtrude( struct UITextVisualBounds b,
                              struct MulleEdgeInsets insets)
{
   b.bounds  = MulleEdgeInsetsExtrudeRect( insets, b.bounds);
   b.top    -= insets.top;
   b.bottom -= insets.bottom;
   return( b);
}
static inline struct UITextVisualBounds
   UITextVisualBoundsMake( CGFloat minx,
                           CGFloat miny,
                           CGFloat maxx,
                           CGFloat maxy,
                           CGFloat top,
                           CGFloat bottom)
{
   return( (struct UITextVisualBounds) {
            minx,
            miny,
            maxx - minx,
            maxy - miny,
            top,
            bottom});
}


static inline struct UITextVisualBounds
   UITextVisualBoundsMakeWithFloatArray( float array[ 6])
{
   return( (struct UITextVisualBounds) {
            array[ 0],
            array[ 1],
            array[ 2] - array[ 0],
            array[ 3] - array[ 1],
            array[ 4],
            array[ 5]});
}


static inline void
   UITextVisualBoundsGetFloatArray( struct UITextVisualBounds *p,
                                    float array[ 6])
{
   array[ 0] = p->bounds.origin.x;
   array[ 1] = p->bounds.origin.y;
   array[ 2] = p->bounds.origin.x + p->bounds.size.width;
   array[ 3] = p->bounds.origin.y + p->bounds.size.height;
   array[ 4] = p->top;
   array[ 5] = p->bottom;
}
*/

// This is fairly the same as NVGtextRow except, that we don't use pointers
// but "byte" offsets. So not UTF8 character count offsets or glyph count
// offsets but address...
/*
 * UITextRow .width vs. Bounding Box Width (maxx - minx)
 *
 * In the UITextRow structure (which is a typedef of NVGtextRow), the width
 * field represents the horizontal advance of the text, while the bounding box
 * dimensions (maxx - minx) represent the visual extent of the rendered glyphs.
 * These can differ for several important reasons:
 *
 * Why They Differ
 *
 * 1. Trailing Whitespace: The width includes the advance width of all
 *    characters, including trailing spaces. However, the bounding box
 *    (maxx - minx) only encompasses visible glyphs.
 *
 * 2. Kerning and Tracking: The width accounts for kerning (adjustment of space
 *    between specific character pairs) and tracking (overall letter spacing),
 *    which can make the total advance different from the sum of individual
 *    glyph widths.
 *
 * 3. Glyph Overhangs: Some glyphs have parts that extend beyond their logical
 *    width (like italics or certain script fonts), affecting the bounding box
 *    but not the advance width.
 *
 * 4. Text Alignment: The width is calculated based on the logical advance of
 *    characters, while the bounding box is based on the actual rendered
 *    position after alignment is applied.
 *
 * Example Scenario
 *
 * Consider this text: "AVA " (with a trailing space)
 *
 * A     V     A     [space]
 * |---->|---->|---->|---->|  <- width (total advance)
 * |                       |
 *
 * |-----------------|     |  <- maxx - minx (visual bounds)
 *
 * In this example:
 * - The width would be the sum of the advances of "A", "V", "A", and the
 *   space character.
 * - The maxx would be at the right edge of the last visible glyph ("A").
 * - The minx would be at the left edge of the first "A" (which might actually
 *   be slightly to the left of its logical position due to font hinting).
 *
 * Real-World Cases Where This Matters
 *
 * 1. Text Selection: When implementing text selection, you need the visual
 *    bounds to draw the selection highlight correctly.
 *
 * 2. Cursor Positioning: For cursor positioning at the end of text, you'd use
 *    width rather than maxx.
 *
 * 3. Text Justification: When justifying text, you distribute space based on
 *    the width, not the visual bounds.
 *
 * 4. Italic or Script Fonts: With these fonts, the difference can be
 *    substantial due to significant overhangs.
 *
 * 5. Right-to-Left Text: The logical order (affecting width) might differ
 *    significantly from the visual order (affecting the bounding box).
 *
 */
struct UITextRow
{
   NSRange   range;          // range as index into char * (UTF8)
   float     width;          // Advancement width of the row.
   float     minx, maxx;     // Actual bounds of the row.
};

static inline char   *UITextRowGetUTF8Characters( struct UITextRow *row, char *text)
{
   return( (row && text) ? &text[ row->range.location] : NULL);
}


static inline NSUInteger   UITextRowGetLength( struct UITextRow *row)
{
   return( row ? row->range.length : 0);
}

#endif
