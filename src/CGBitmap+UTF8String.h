//
// Copyright (c) 2021 Nat!, Mulle kybernetiK
//
// prefer a local CGBitmap over one in import.h

#include "include.h"


char   *MulleIntegerPointUTF8String(struct MulleIntegerPoint point);
char   *MulleIntegerRectUTF8String( struct MulleIntegerRect rect);


static inline char   *MulleIntegerSizeUTF8String( struct MulleIntegerSize size)
{
   return( MulleIntegerPointUTF8String( * (struct MulleIntegerPoint *) &size));
}
