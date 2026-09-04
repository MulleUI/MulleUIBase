//
//  MulleCursorProtocol.h
//  MulleUIBase
//
//  Copyright (c) 2022 Nat! - Mulle kybernetiK.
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
