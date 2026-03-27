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


// an ugly positioned here. Thats a debugging flag not a grahics option
enum
{
   UIGraphicsContextTraceDrawCalls = 0x04000000
};

//
// this structure is mainly used in demos, where mouse and key info
// is used to affect the drawing
//
struct UIInputState
{
   CGPoint     locationInWindow;      // locationInWindow
   NSUInteger  buttonStates;
   NSUInteger  keyModifiers;
};


static inline struct UIInputState  UIInputStateMake( CGPoint locationInWindow,
                                                     NSUInteger buttonStates,
                                                     NSUInteger keyModifiers)
{
   return( (struct UIInputState) {
      .locationInWindow  = locationInWindow,
      .buttonStates      = buttonStates,
      .keyModifiers      = keyModifiers 
      });
}         


static inline void  UIInputStateInit( struct UIInputState *p,
                                      CGPoint locationInWindow,
                                      NSUInteger buttonStates,
                                      NSUInteger keyModifiers)
{
   if( ! p)
      return;

   p->locationInWindow  = locationInWindow;
   p->buttonStates      = buttonStates;
   p->keyModifiers      = keyModifiers;
}         

static inline void  UIInputStateDone( struct UIInputState *p)
{
}



#import "_MulleUIBase-export.h"
#include "_MulleUIBase-provide.h"

#ifdef __has_include
# if __has_include( "_MulleUIBase-versioncheck.h")
#  include "_MulleUIBase-versioncheck.h"
# endif
#endif

