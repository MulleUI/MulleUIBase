#include "include.h"

MULLE_UI_BASE_GLOBAL char   *CGFloat2UTF8String( CGFloat2 value);
MULLE_UI_BASE_GLOBAL char   *CGFloat3UTF8String( CGFloat3 value);
MULLE_UI_BASE_GLOBAL char   *CGFloat4UTF8String( CGFloat4 value);



static inline char   *CGPointUTF8String( CGPoint value)
{
   return( CGFloat2UTF8String( CGPointGetFloat2( value)));
}


static inline char   *CGSizeUTF8String( CGSize value)
{
   return( CGFloat2UTF8String( CGSizeGetFloat2( value)));
}


static inline char   *CGVectorUTF8String( CGVector value)
{
   return( CGFloat2UTF8String( CGVectorGetFloat2( value)));
}


static inline char   *CGRectUTF8String( CGRect value)
{
   return( CGFloat4UTF8String( CGRectGetFloat4( value)));
}


static inline char   *CAPolarPointUTF8String( CAPolarPoint value)
{
   return( CGFloat2UTF8String( CAPolarPointGetFloat2( value)));
}


static inline char   *CACircleUTF8String( CACircle value)
{
   return( CGFloat3UTF8String( CACircleGetFloat3( value)));
}


