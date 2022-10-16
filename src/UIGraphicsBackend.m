#import "UIGraphicsBackend.h"

#import "import-private.h"


NS_ENUM_TABLE( UIGraphicsBackend, 12) = 
{
   NS_ENUM_ITEM( UIGraphicsBackendNone),
   NS_ENUM_ITEM( UIGraphicsBackendDefault),

   NS_ENUM_ITEM( UIGraphicsBackendGL3),
   NS_ENUM_ITEM( UIGraphicsBackendGL3_2),
   NS_ENUM_ITEM( UIGraphicsBackendGL3Forward),         // no glVertex calls and so on
   NS_ENUM_ITEM( UIGraphicsBackendGL3_2Forward),       // s.o. no deprecated calls
   NS_ENUM_ITEM( UIGraphicsBackendGLES2),
   NS_ENUM_ITEM( UIGraphicsBackendGLES3),
// future   
   NS_ENUM_ITEM( UIGraphicsBackendVulkan1),
   NS_ENUM_ITEM( UIGraphicsBackendMetal2),
   NS_ENUM_ITEM( UIGraphicsBackendDirectX11),
   NS_ENUM_ITEM( UIGraphicsBackendDirectX12)
};

