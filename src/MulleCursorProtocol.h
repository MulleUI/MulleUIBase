//
// Copyright (c) 2020 Nat!, Mulle kybernetiK
//
#import "import.h"


typedef CGPixelPoint   MulleCursorPosition;

static inline MulleCursorPosition   MulleCursorPositionMake( NSInteger x, 
                                                             NSInteger y) 
{
   return( CGPixelPointMake( x, y));
}

static inline BOOL   MulleCursorPositionIsNull( MulleCursorPosition pos) 
{
   return( pos.x == INTPTR_MIN);
}

static inline BOOL   MulleCursorPositionIsMax( MulleCursorPosition pos) 
{
   return( pos.x == INTPTR_MAX);
}


static inline BOOL   MulleCursorPositionIsResolved( MulleCursorPosition pos) 
{
   return( pos.x != INTPTR_MAX && pos.x != INTPTR_MIN);
}


#define MulleCursorPositionNull  MulleCursorPositionMake( INTPTR_MIN, INTPTR_MIN)
#define MulleCursorPositionMax   MulleCursorPositionMake( INTPTR_MAX, INTPTR_MAX)


   
//
// if editable and in focus, will draw a caret/cursor
// cursor position as row/column
//
#define MULLE_CURSOR_PROPERTIES                                 \
   @property( assign, getter=isEditing) BOOL    editing;        \
   @property( assign) MulleCursorPosition       cursorPosition



@protocol MulleCursor

MULLE_CURSOR_PROPERTIES;

- (MulleCursorPosition) cursorPositionForPoint:(CGPoint) mouseLocation;

- (CGFloat) offsetNeededToMakeCursorVisible;
- (MulleCursorPosition) maxCursorPosition;

@end
