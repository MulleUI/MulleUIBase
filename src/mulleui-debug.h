#ifndef mulleui_debug_h__
#define mulleui_debug_h__

#include "include.h"

char   *MulleUIUniquelySequencedFilename( char *name, char *extension);
char   *MulleUIWriteImageToPNGFileSequence( id image, char *name);
void   MulleUIWriteImageToPNGFileSequenceAsync( id image, char *name);

#endif
