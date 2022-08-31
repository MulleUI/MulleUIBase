#import "import.h"


// assume: GL3 and GL3_2 are pure supersets of OpenGLES
//         
enum UIGraphicsBackend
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

typedef NSUInteger  UIGraphicsBackend;



static inline int  
   UIGraphicsBackendSupportsOpenGL3( enum UIGraphicsBackend backend)
{
   return( backend >= UIGraphicsBackendGL3 && backend <= UIGraphicsBackendGL3_2Forward);
}


static inline int  
   UIGraphicsBackendSupportsOpenGLES( enum UIGraphicsBackend backend)
{
   return( backend >= UIGraphicsBackendGL3 && backend <= UIGraphicsBackendGLES3);
}


static inline int  
   UIGraphicsBackendSupportsDeprecatedOpenGL( enum UIGraphicsBackend backend)
{
   return( backend == UIGraphicsBackendGL3 || backend == UIGraphicsBackendGL3_2);
}


static inline char *
   UIGraphicsBackendUTF8String( enum UIGraphicsBackend backend)
{
   switch( backend)
   {
   case UIGraphicsBackendNone         : return( "UIGraphicsBackendNone");
   case UIGraphicsBackendGL3          : return( "UIGraphicsBackendGL3");
   case UIGraphicsBackendGL3_2        : return( "UIGraphicsBackendGL3_2");
   case UIGraphicsBackendGL3Forward   : return( "UIGraphicsBackendGL3Forward");
   case UIGraphicsBackendGL3_2Forward : return( "UIGraphicsBackendGL3_2Forward");
   case UIGraphicsBackendGLES2        : return( "UIGraphicsBackendGLES2");
   case UIGraphicsBackendGLES3        : return( "UIGraphicsBackendGLES3");
   case UIGraphicsBackendVulkan1      : return( "UIGraphicsBackendVulkan1");
   case UIGraphicsBackendMetal2       : return( "UIGraphicsBackendMetal2");
   case UIGraphicsBackendDirectX11    : return( "UIGraphicsBackendDirectX11");
   case UIGraphicsBackendDirectX12    : return( "UIGraphicsBackendDirectX12");   
   }         
}

