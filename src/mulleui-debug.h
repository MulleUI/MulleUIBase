#ifndef mulleui_debug_h__
#define mulleui_debug_h__

#include "include.h"

MULLE_UI_BASE_GLOBAL
char   *MulleUIUniquelySequencedFilename( char *name, char *extension);

#ifdef __OBJC__
MULLE_UI_BASE_GLOBAL
char   *MulleUIWriteImageToPNGFileSequence( id imageObject, char *name);

MULLE_UI_BASE_GLOBAL
void   MulleUIWriteImageToPNGFileSequenceAsync( id imageObject, char *name);
#else

MULLE_UI_BASE_GLOBAL
char   *MulleUIWriteImageToPNGFileSequence( void *imageObject, char *name);

MULLE_UI_BASE_GLOBAL
void   MulleUIWriteImageToPNGFileSequenceAsync( void *imageObject, char *name);
#endif

#endif
