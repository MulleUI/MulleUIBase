//
// Copyright (c) 2021 Nat!, Mulle kybernetiK
//
// prefer a local CGAffineTransform over one in import.h
#ifndef cgaffinetransform_utf8string_h__
#define cgaffinetransform_utf8string_h__

#include "include.h"


char   *CGAffineTransformUTF8String( CGAffineTransform *xform);


static inline char   *CGAffineTransformRefUTF8String( CGAffineTransform xform)
{
   return( CGAffineTransformUTF8String( &xform));
}

#endif

