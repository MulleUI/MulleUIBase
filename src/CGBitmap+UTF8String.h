//
// Copyright (c) 2021 Nat!, Mulle kybernetiK
//
// prefer a local CGBitmap over one in import.h
#ifdef __has_include
# if __has_include( "CGBitmap.h")
#  import "CGBitmap.h"
# endif
#endif

// we want "import.h" always anyway
#import "import.h"

char   *MulleIntegerPointUTF8String(struct MulleIntegerPoint point);
char   *MulleIntegerRectUTF8String( struct MulleIntegerRect rect);


static inline char   *MulleIntegerSizeUTF8String( struct MulleIntegerSize size)
{
   return( MulleIntegerPointUTF8String( * (struct MulleIntegerPoint *) &size));
}
