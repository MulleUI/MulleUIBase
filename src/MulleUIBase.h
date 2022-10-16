#define MULLE_UI_BASE_VERSION   ((0 << 20) | (0 << 8) | 1)

#import "import.h"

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
   UIGraphicsEdgeAntialiasing      = 0x1,
   UIGraphicsUseStencilStrokes     = 0x2
};

#define UIGraphicsDefaultOptions   \
   (UIGraphicsEdgeAntialiasing|UIGraphicsUseStencilStrokes)




#import "_MulleUIBase-export.h"
#include "_MulleUIBase-provide.h"

#ifdef __has_include
# if __has_include( "_MulleUIBase-versioncheck.h")
#  include "_MulleUIBase-versioncheck.h"
# endif
#endif

