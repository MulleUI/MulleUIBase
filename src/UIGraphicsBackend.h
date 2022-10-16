#import "import.h"


// assume: GL3 and GL3_2 are pure supersets of OpenGLES
//         
typedef NS_ENUM( NSUInteger, UIGraphicsBackend)
{
   UIGraphicsBackendNone    = -1,
   UIGraphicsBackendDefault = 0,

   UIGraphicsBackendGL3,
   UIGraphicsBackendGL3_2,
   UIGraphicsBackendGL3Forward,         // no glVertex calls and so on
   UIGraphicsBackendGL3_2Forward,       // s.o. no deprecated calls
   UIGraphicsBackendGLES2,
   UIGraphicsBackendGLES3,
// future   
   UIGraphicsBackendVulkan1,
   UIGraphicsBackendMetal2,
   UIGraphicsBackendDirectX11,
   UIGraphicsBackendDirectX12
};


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
   return( backend >= UIGraphicsBackendGL3 && backend <= UIGraphicsBackendGL3_2Forward);
}


static inline int  
   UIGraphicsBackendSupportsOpenGLES( UIGraphicsBackend backend)
{
   return( backend >= UIGraphicsBackendGL3 && backend <= UIGraphicsBackendGLES3);
}


static inline int  
   UIGraphicsBackendSupportsDeprecatedOpenGL( UIGraphicsBackend backend)
{
   return( backend == UIGraphicsBackendGL3 || backend == UIGraphicsBackendGL3_2);
}
