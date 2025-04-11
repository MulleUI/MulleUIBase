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


#define MulleCursorIvars                             

#define MulleCursorProperties                                   \
   @property( assign, getter=isEditing) BOOL    editing;        \
   @property( assign) MulleCursorPosition       cursorPosition

// support for -copy : we dont copy target/action/click and state
#define MulleCursorCopy( dst, src)                              \
   do                                                           \
   {                                                            \
      (dst)->_editing        = (src)->_editing;                 \
      (dst)->_cursorPosition = (src)->_cursorPosition;          \
   }                                                            \
   while( 0)
 
#define MulleCursorInterface                  
#define MulleCursorImplementation             

//
// if editable and in focus, will draw a caret/cursor
// cursor position as row/column
//

@protocol MulleCursor

MulleCursorProperties;

- (MulleCursorPosition) cursorPositionForPoint:(CGPoint) mouseLocation;

- (CGFloat) offsetNeededToMakeCursorVisible;
- (MulleCursorPosition) maxCursorPosition;

@end
