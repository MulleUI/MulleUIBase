//
// Copyright (c) 2021 Nat!, Mulle kybernetiK
//
// prefer a local CGBitmap over one in import.h

#include "include.h"


char   *CGPixelPointUTF8String(CGPixelPoint point);
char   *CGPixelRectUTF8String( CGPixelRect rect);


static inline char   *CGPixelSizeUTF8String( CGPixelSize size)
{
   return( CGPixelPointUTF8String( * (CGPixelPoint *) &size));
}
