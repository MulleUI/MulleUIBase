//
//  mulle-pointerarray+ObjC.h
//  MulleUIBase
//
//  Copyright (c) 2025 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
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
