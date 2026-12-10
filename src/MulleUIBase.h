//
//  MulleUIBase.h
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
#define MULLE_UI_BASE_VERSION   ((0UL << 20) | (2 << 8) | 0)

#import "import.h"


#define MULLE_UI_MAIN_THREAD_ONLY     MULLE_OBJC_THREADSAFE_METHOD


typedef NS_ENUM( NSUInteger, UIGraphicsCompositionMode) 
{
   // "accidentally" the same order as nanovg !
	UIGraphicsSourceOver,
	UIGraphicsSourceIn,
	UIGraphicsSourceOut,
	UIGraphicsSourceAtop,
	UIGraphicsDestinationOver,
	UIGraphicsDestinationIn,
	UIGraphicsDestinationOut,
	UIGraphicsDestinationAtop,
	UIGraphicsLighter,
	UIGraphicsCopy,
	UIGraphicsXor
};   

typedef NS_OPTIONS( NSUInteger, UIGraphicsOptions)
{
   UIGraphicsEdgeAntiAliasing  = 0x1,
   UIGraphicsUseStencilStrokes = 0x2,
   UIGraphicsUseClearType      = 0x4,
   UIGraphicsUseMSAA           = 0x8,
   UIGraphicsTraceDrawCalls    = 0x10,
   UIGraphicsNoDrawing         = 0x20,
   UIGraphicsPathOnly          = 0x40,
   UIGraphicsUseColorEmoji     = 0x80
};

#define UIGraphicsDefaultOptions   \
   (UIGraphicsEdgeAntiAliasing|UIGraphicsUseStencilStrokes|UIGraphicsUseClearType|UIGraphicsUseColorEmoji)


// an ugly positioned here. Thats a debugging flag not a graphics option
enum
{
   UIGraphicsContextTraceDrawCalls = 0x04000000
};

//
// this structure is mainly used in demos, where mouse and key info
// is used to affect the drawing
//
#ifndef UIInputStateMaxKeys
# define UIInputStateMaxKeys   32
#endif

#define UIKeyStatesMaxKeys   UIInputStateMaxKeys


struct UIKeyStates
{
   NSUInteger   _keys[ UIKeyStatesMaxKeys];
   NSUInteger   _count;
};


struct UIInputState
{
   mulle_absolutetime_t   timestamp;
   CGPoint                locationInWindow;
   NSUInteger             buttonStates;
   NSUInteger             keyModifiers;
   struct UIKeyStates     keyStates;
};


static inline struct UIInputState  UIInputStateMake( CGPoint locationInWindow,
                                                     NSUInteger buttonStates,
                                                     NSUInteger keyModifiers)
{
   struct UIInputState  state;

   memset( &state, 0, sizeof( state));
   state.locationInWindow = locationInWindow;
   state.buttonStates     = buttonStates;
   state.keyModifiers     = keyModifiers;
   return( state);
}


static inline void  UIInputStateInit( struct UIInputState *p,
                                      CGPoint locationInWindow,
                                      NSUInteger buttonStates,
                                      NSUInteger keyModifiers)
{
   if( ! p)
      return;

   memset( p, 0, sizeof( *p));
   p->timestamp         = mulle_absolutetime_now();
   p->locationInWindow  = locationInWindow;
   p->buttonStates      = buttonStates;
   p->keyModifiers      = keyModifiers;
}

static inline void  UIInputStateInitWithTimestamp( struct UIInputState *p,
                                                   mulle_absolutetime_t timestamp,
                                                   CGPoint locationInWindow,
                                                   NSUInteger buttonStates,
                                                   NSUInteger keyModifiers)
{
   if( ! p)
      return;

   memset( p, 0, sizeof( *p));
   p->timestamp         = timestamp;
   p->locationInWindow  = locationInWindow;
   p->buttonStates      = buttonStates;
   p->keyModifiers      = keyModifiers;
}


static inline void  UIInputStateDone( struct UIInputState *p)
{
}


static inline struct UIKeyStates *
   UIInputStateGetKeyStates( struct UIInputState *state)
{
   return( &state->keyStates);
}


static inline void   UIKeyStatesInit( struct UIKeyStates *state)
{
   state->_count = 0;
}


static inline void   UIKeyStatesReset( struct UIKeyStates *state)
{
   state->_count = 0;
}


static inline NSUInteger
   UIKeyStatesGetPressedKeys( struct UIKeyStates *state,
                              NSUInteger *keys,
                              NSUInteger count)
{
   NSUInteger   n;

   n = state->_count < count ? state->_count : count;
   memcpy( keys, state->_keys, n * sizeof( NSUInteger));
   return( n);
}


static inline void
   UIKeyStatesHandleKeyDown( struct UIKeyStates *state,
                             NSUInteger key)
{
   NSUInteger   i;

   for( i = 0; i < state->_count; i++)
      if( state->_keys[ i] == key)
         return;

   if( state->_count < UIKeyStatesMaxKeys)
      state->_keys[ state->_count++] = key;
}


static inline void
   UIKeyStatesHandleKeyUp( struct UIKeyStates *state,
                           NSUInteger key)
{
   NSUInteger   i;

   for( i = 0; i < state->_count; i++)
   {
      if( state->_keys[ i] == key)
      {
         state->_keys[ i] = state->_keys[ --state->_count];
         return;
      }
   }
}



#import "_MulleUIBase-export.h"
#include "_MulleUIBase-provide.h"

#ifdef __has_include
# if __has_include( "_MulleUIBase-versioncheck.h")
#  include "_MulleUIBase-versioncheck.h"
# endif
#endif

