#import "CGGeometry+UTF8String.h"

#import "import-private.h"

// TODO: is this a good idea, to make it variable ?
#define CGUTF8StringPrecision   2


char   *CGFloat2UTF8String( CGFloat2 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*f %.*f", 
                            CGUTF8StringPrecision,
                            value.v0,
                            CGUTF8StringPrecision,
                            value.v1);
   return( s);
}


char   *CGFloat3UTF8String( CGFloat3 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*f %.*f %.*f",
                            CGUTF8StringPrecision,
                            value.v0,
                            CGUTF8StringPrecision,
                            value.v1,
                            CGUTF8StringPrecision,
                            value.v2);
   return( s);
}



char   *CGFloat4UTF8String( CGFloat4 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*f %.*f %.*f %.*f",
            CGUTF8StringPrecision,
            value.v0,
            CGUTF8StringPrecision,
            value.v1,
            CGUTF8StringPrecision,
            value.v2,
            CGUTF8StringPrecision,
            value.v3);
   return( s);
}
