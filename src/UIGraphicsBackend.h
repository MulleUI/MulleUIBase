#import "import.h"


// assume: GL3 and GL3_2 are pure supersets of OpenGLES
//         
typedef NS_ENUM( NSUInteger, UIGraphicsBackend)
{
   UIGraphicsBackendNone         = -1,
   UIGraphicsBackendDefault      = 0,

   UIGraphicsBackendGL3          = 0x1,
   UIGraphicsBackendGL3Forward   = 0x3,       // no glVertex calls and so on
   UIGraphicsBackendGL3_2        = 0x5,
   UIGraphicsBackendGL3_2Forward = 0x7,       // s.o. no deprecated calls
   UIGraphicsBackendGLES2        = 0x18,
   UIGraphicsBackendGLES3        = 0x28,
// future   
   UIGraphicsBackendVulkan1      = 0x40,
   UIGraphicsBackendMetal2       = 0x80,
   UIGraphicsBackendDirectX11    = 0x100,
   UIGraphicsBackendDirectX12    = 0x300,

   UIGraphicsBackendTerminal     = 0x10000   // this doesn't do any 3D stuff
};


#define UIGraphicsBackendIsGL3Bit      0x1
#define UIGraphicsBackendIsForwardBit  0x2
#define UIGraphicsBackendIsGLESBit     0x8
#define UIGraphicsBackendIsDirectXBit  0x100


MULLE_UI_BASE_GLOBAL
NS_ENUM_TABLE( UIGraphicsBackend, 12);



static inline char *
   UIGraphicsBackendUTF8String( UIGraphicsBackend backend)
{
   return( NS_ENUM_PRINT( UIGraphicsBackend, backend));
}



static inline int  
   UIGraphicsBackendSupportsOpenGL3( UIGraphicsBackend backend)
{
   return( (backend & UIGraphicsBackendIsGL3Bit) ? 1 : 0);
}

// UIGraphicsBackendSupportsOpenGL
static inline int
   UIGraphicsBackendSupportsOpenGL( UIGraphicsBackend backend)
{
   return( (backend & (UIGraphicsBackendIsGL3Bit|UIGraphicsBackendIsGLESBit)) ? 1 : 0);
}


static inline int  
   UIGraphicsBackendSupportsOpenGLES( UIGraphicsBackend backend)
{
   return( (backend & UIGraphicsBackendIsGLESBit) ? 1 : 0);
}


static inline int  
   UIGraphicsBackendSupportsDeprecatedOpenGL( UIGraphicsBackend backend)
{
   return( backend == UIGraphicsBackendGL3 || backend == UIGraphicsBackendGL3_2);
}


@protocol UIOSGraphicsContext

@property( assign, readonly) UIGraphicsBackend   backend;

@optional
- (void *) backendDevicePointer;   // D3D11 device, Vulkan device, etc.

@end

