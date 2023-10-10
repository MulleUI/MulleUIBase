#ifndef ui_text_types_h__
#define ui_text_types_h__

#include "include.h"

#include <stdint.h>

//
// UIGlyphPosition is exactly (sans a const) what NVGglyphPosition is, so its
// just/ a typecast internally
//
struct UIGlyphPosition
{
   char*   str;        // Position of the glyph in the input string.
   float   x;          // The x-coordinate of the logical glyph position.
   float   minx, maxx; // The bounds of the glyph shape.
   float   miny, maxy; // The bounds of the glyph shape.
};


static inline int   UIGlyphPositionHasStrokes( struct UIGlyphPosition *p)
{
   return( p->miny != p->maxy);
}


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


struct UITextMetrics
{
   float   ascender;
   float   descender;
   float   lineHeight;
};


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

// same as NVGtextRow except for const
struct UITextRow
{
   char    *start;      // Pointer to the input text where the row starts.
   char    *end;        // Pointer to the input text where the row ends (one past the last character).
   char    *next;       // Pointer to the beginning of the next row.
   float   width;       // Logical width of the row.
   float   minx, maxx;  // Actual bounds of the row. Logical with and bounds can differ because of kerning and some parts over extending.
};

#endif
