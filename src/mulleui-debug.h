#ifndef mulleui_debug_h__
#define mulleui_debug_h__

#include "include.h"

char   *MulleUIUniquelySequencedFilename( char *name, char *extension);

#ifdef __OBJC__
char   *MulleUIWriteImageToPNGFileSequence( id imageObject, char *name);
void   MulleUIWriteImageToPNGFileSequenceAsync( id imageObject, char *name);
#else
char   *MulleUIWriteImageToPNGFileSequence( void *imageObject, char *name);
void   MulleUIWriteImageToPNGFileSequenceAsync( void *imageObject, char *name);
#endif

#endif
