#import "CGGeometry+UTF8String.h"

#import "import-private.h"

// TODO: is this a good idea, to make it variable ?
#define CGUTF8StringPrecision   2

char   *CGPointUTF8String( CGPoint point)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*f %.*f", 
                            CGUTF8StringPrecision,
                            point.x, 
                            CGUTF8StringPrecision,
                            point.y);
   return( s);
}


char   *CGRectUTF8String( CGRect rect)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*f %.*f %.*f %.*f",
            CGUTF8StringPrecision,
            rect.origin.x,
            CGUTF8StringPrecision,
            rect.origin.y,
            CGUTF8StringPrecision,
            rect.size.width,
            CGUTF8StringPrecision,
            rect.size.height);
   return( s);
}
