//
//  UILayoutContext.m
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
#ifdef __has_include
# if __has_include( "NSObject.h")
#  import "NSObject.h"
# endif
#endif

#import "import.h"

#import "UITextTypes.h"


@protocol UILayoutContext;

// this is passed from UIView to layers for layout
// Layers need to know about this now
struct UILayoutInfo
{
   CGRect                rect;
   UIEdgeInsets          padding;
   id <UILayoutContext>  context;
};


static inline struct UILayoutInfo
   UILayoutInfoMake( CGRect rect,
                     UIEdgeInsets padding,
                     id <UILayoutContext>  context)
{
   return( (struct UILayoutInfo)
            {
               .rect    = rect,
               .padding = padding,
               .context = context
            });
}



@protocol UILayoutContext <NSObject>

// Parameters that influence the layout values being calculated

- (void) setFontSize:(float) size;                 // nvgFontSize
- (void) setCombinedTextAlignment:(NSUInteger) align;          // nvgTextAlign
- (void) setTextLetterSpacing:(float) spacing;     // nvgTextLetterSpacing
- (void) setTextLineHeight:(float) lineHeight;     // nvgTextLineHeight
- (void) setTextAlignment:(UITextAlignment) align;          // nvgTextAlign
- (void) setLineBreakMode:(NSLineBreakMode) mode;

- (void) useDefaultFont;
- (BOOL) useFontWithNameUTF8String:(char *) name;

// should memorize current font info and be able to restore later given
// state. You may assume that you can use CGContextSave( context) and
// CGContextRestore( context) returning NULL as the state. The state is
// ephemeral. A -saveGraphicsStates must be followed by a
// -restoreGraphicsState, you can nest -saveGraphicsState,-restoreGraphicsState
// but only to small level (say 8) nanovg allows 16, but you dont know who
// called you
- (void *) pushGraphicsState;
- (void) popGraphicsState:(void *) state;
//
// Font metric query ascender, descender, lineheight
//
/**
 * Retrieves the current font metrics for text rendering.
 *
 * This method provides essential vertical metrics for the currently selected
 * font, which are necessary for proper text layout and positioning.
 *
 * @return metrics A CGTextMetrics structure that will be filled
 *                 with the font metrics information.
 *
 * The metrics include:
 *
 *   ascender    - The distance from the baseline to the top of capital letters
 *   descender   - The distance from the baseline to the bottom of descenders
 *   lineHeight  - The recommended distance between baselines for multi-line text
 *
 * These values can be visualized as follows:
 *
 *   +--------------------------------+  ← Top
 *   |                                |
 *   |                                |  ↑
 *   |                                |  | ascender
 *   |                                |  |
 *   +--------------------------------+  ← Baseline
 *   |                                |  ↓
 *   |                                |  | descender
 *   +--------------------------------+  ← Bottom
 *   |                                |
 *   |                                |
 *   |                                |  ↕ lineHeight (extra spacing to next line)
 *   |                                |
 *   +--------------------------------+  ← Next Baseline
 *
 * @note All metrics are returned in the same units as the current screen
 *       resolution.
 *
 * @note The metrics returned are for the currently selected font. Make sure
 *       to call this method after setting the desired font and font size.
 */
- (struct CGTextMetrics) textMetrics;


//
// single line interface
//

/**
 * Calculates the bounding rectangle for the specified text.
 *
 * This method computes the tight bounding box that encloses the given text
 * when rendered at the origin (0,0). The bounds include the full extent of
 * all glyphs, including any overhanging parts that may extend beyond the
 * logical text position.
 *
 * @param bounds A pointer to a CGRect structure that will be filled with the
 *               calculated bounding box. The rectangle's origin will be
 *               relative to the text's starting position, with values that
 *               may be negative to account for descenders and other glyph
 *               features. If NULL, the bounds will not be returned.
 * @param text A pointer to the UTF-8 encoded text to measure.
 * @param length The length of the text in bytes. If 0, the text is assumed
 *               to be null-terminated.
 *
 * @return The horizontal advance of the text (the x position after the
 *         last character). This is useful for positioning subsequent text
 *         or determining cursor positions.
 *
 * @note This method does not perform text wrapping or line breaking. For
 *       multi-line text measurement, use getTextRows and measure each row
 *       separately.
 */
- (float) getTextBounds:(CGRect *) bounds
                   text:(char *) text
                 length:(NSUInteger) length;

/**
 * Calculates the visual bounding rectangle for the specified text.
 *
 * This method computes the visual bounding box that encloses the given text
 * when rendered at the origin (0,0). Unlike getTextBounds, this method
 * provides a more precise visual boundary by examining the actual rendered
 * glyph shapes rather than just their logical metrics.
 *
 * @param text A pointer to the UTF-8 encoded text to measure.
 * @param length The length of the text in bytes. If 0, the text is assumed
 *               to be null-terminated.
 *
 * @return A CGRect structure that will be filled
 *         with the calculated visual bounding box. The rectangle's
 *         origin will be relative to the text's starting position.
 *         This includes the exact visual extents of all glyphs,
 *         capturing overhangs, kerning effects, and other visual
 *         characteristics. On failure CGRectNull will be returned.
 *
 * @note This method differs from getTextBounds in that it analyzes the
 *       actual rendered shapes of glyphs to determine precise visual
 *       boundaries, which is especially important for fonts with
 *       significant overhangs or decorative elements. It also includes
 *       line bounds information for vertical metrics.
 *
 * @note This method does not perform text wrapping or line breaking. For
 *       multi-line text measurement, use getTextRows and measure each row
 *       separately.
 *
 * @note Unlike getTextBounds, this method does not return the horizontal
 */
- (CGRect) visualBoundsOfText:(char *) text
                        length:(NSUInteger) length;

/**
 * Calculates the positions of individual glyphs in the specified text.
 *
 * This method determines the position and metrics of each glyph when the
 * text is rendered at the origin (0,0). It's useful for implementing
 * features like cursor positioning, text selection, or custom text
 * rendering effects.
 *
 * @param positions A pointer to an array of struct UIGlyphPosition structures that
 *                  will be filled with position data for each glyph. Each
 *                  structure contains the x position of the glyph and a
 *                  pointer to the character in the original string.
 *                  You therefore need to keep "text" along with these
 *                  positions and when you change or delete text, then the
 *                  positions are invalid and should not be accessed.
 * @param count The maximum number of glyph positions to retrieve (size of
 *              the positions array).
 * @param text A pointer to the UTF-8 encoded text to analyze.
 * @param length The length of the text in bytes. If 0, the text is assumed
 *               to be null-terminated.
 *
 * @return The number of glyph positions actually filled in the array. This
 *         may be less than or equal to the count parameter. Returns 0 if
 *         the text is empty or if an error occurs.
 *
 * @note This method accounts for kerning, ligatures, and other font
 *       features that affect glyph positioning. The positions returned
 *       represent the starting point of each glyph.
 *
 * @note For multi-byte UTF-8 characters, the position will point to the
 *       first byte of the character sequence.
 *
 * @note This method does not perform text wrapping or line breaking. For
 *       multi-line text, use getTextRows first and then get glyph positions
 *       for each row separately.
 */
- (NSUInteger) getGlyphPositions:(struct UIGlyphPosition *) positions
                           count:(NSUInteger) count
                            text:(char *) text
                          length:(NSUInteger) length;


//
// multi line interface
//
// You use the multi line interface to break the text into UITextRows first,
// Then you use UITextRow to examine the actual bounds.

/**
 * Breaks text into multiple rows based on a maximum width constraint.
 *
 * This method wraps the NanoVG text breaking functionality to divide text into
 * rows that fit within the specified width. It identifies word boundaries
 * using whitespace and creates optimal line breaks while preserving the
 * original text formatting.
 *
 * In order for this method to work (currently) you must have set the
 * line break mode to NSLineBreakByWordWrapping.
 *
 * @param rows A pointer to an array of UITextRow structures that will be
 *             filled with the resulting text rows.
 *             Each row contains pointers to the start and end of the line in
 *             the original text, as well as the width of the line in pixels.
 *             You therefore need to keep "text" along with these
 *             rows and when you change or delete text, then the
 *             rows are invalid and should not be accessed.
 * @param count The maximum number of rows to generate (size of the rows array).
 * @param text A pointer to the UTF-8 encoded text to be broken into rows.
 * @param length The length of the text in bytes. If 0, the text is assumed to
 *             be null-terminated.
 * @param breakRowWidth The maximum width in points that each row can occupy
 *             before breaking to the next line.
 *
 * @return The number of rows generated. This may be less than or equal to the
 *         count parameter.
 *         Returns 0 if the text is empty or if an error occurs.
 *
 * @note This method preserves whitespace and honors explicit line breaks ('\n').
 *       If a single word is wider than breakRowWidth, it will be placed on its
 *       own line. The method does not hyphenate words or break words in the
 *       middle.
 */
- (NSInteger) getTextRows:(struct UITextRow *) outputRows
                    count:(NSUInteger) maxCount
              textRowSize:(size_t) textRowSize
                     text:(char *) string
                   length:(NSUInteger) length
            breakRowWidth:(CGFloat) breakRowWidth;

// after you uses getTextRows: to calculate the rows array, you can then
// calculate the row bounds for all rows
- (CGRect) boundsOfTextRows:(struct UITextRow *) rows
                      count:(NSUInteger) count;
@end



