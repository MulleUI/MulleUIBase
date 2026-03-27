//
// Copyright (c) 2022 Nat!, Mulle kybernetiK
//
// prefer a local CGFrameInfo over one in import.h

#import "import.h"


MULLE_UI_BASE_GLOBAL
char   *CGWindowInfoUTF8String( struct CGWindowInfo *info);
MULLE_UI_BASE_GLOBAL
char   *CGFrameInfoUTF8String( struct CGFrameInfo *info);
