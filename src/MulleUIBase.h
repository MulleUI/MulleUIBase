#define MULLE_UI_BASE_VERSION   ((0 << 20) | (0 << 8) | 1)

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
   UIGraphicsPathOnly          = 0x40
};

#define UIGraphicsDefaultOptions   \
   (UIGraphicsEdgeAntiAliasing|UIGraphicsUseStencilStrokes|UIGraphicsUseClearType)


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

