#include "include.h"
#include <MulleObjC/minimal.h>


//
// TODO: rename so its apparent all of these are dealing with ids
//       mulle_idarray ?
//
typedef struct mulle_pointerarray    mulle_idarray;


MULLE_UI_BASE_GLOBAL
void  mulle_idarray_autorelease_all( mulle_idarray *array);
MULLE_UI_BASE_GLOBAL
void  mulle_idarray_release_all( mulle_idarray *array);
MULLE_UI_BASE_GLOBAL
void  mulle_idarray_retain_all( mulle_idarray *array);
MULLE_UI_BASE_GLOBAL
void  mulle_idarray_copy_all( mulle_idarray *array);
//void  mulle_idarray_mutablecopy_all( mulle_idarray *array);
MULLE_UI_BASE_GLOBAL
void  mulle_idarray_get_all( mulle_idarray *array, id *dst);
MULLE_UI_BASE_GLOBAL
void  mulle_idarray_get_in_range( mulle_idarray *array,
                                  id *dst,
                                  struct mulle_range range);
MULLE_UI_BASE_GLOBAL
void  mulle_idarray_call_all( mulle_idarray *array,
                              SEL sel,
                              void *param);