//
//  mulle-pointerarray+ObjC.m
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
#import "import-private.h"

#import "mulle-pointerarray+ObjC.h"



void   mulle_idarray_call_all( mulle_idarray *array, SEL sel, void *param)
{
   if( array)
      mulle_objc_objects_call( _mulle_pointerarray_get_storage( array),
                               _mulle_pointerarray_get_count( array),
                               (mulle_objc_methodid_t) sel,
                               param);
}


void   mulle_idarray_release_all( mulle_idarray *array)
{
   id   obj;

   // assume the release call will be  C
   mulle_pointerarray_for( array, obj)
   {
      [obj release];
   }
}


void   mulle_idarray_autorelease_all( mulle_idarray *array)
{
   id   obj;

   // assume the autorelease call will be vtab
   mulle_pointerarray_for( array, obj)
   {
      [obj autorelease];
   }
}



void   mulle_idarray_retain_all( mulle_idarray *array)
{
   id   obj;

   // assume the autorelease call will be C
   mulle_pointerarray_for( array, obj)
   {
      [obj retain];
   }
}


void   mulle_idarray_copy_all( mulle_idarray *array)
{
   unsigned int     i, n;
   id <NSCopying>   obj;

   n = mulle_pointerarray_get_count( array);
   for( i = 0; i < n; i++)
   {
      obj = mulle_pointerarray_get( array, i);
      mulle_pointerarray_set( array, i, [obj copy]);
   }
}


//void   mulle_idarray_mutablecopy_all( mulle_idarray *array)
//{
//   unsigned int            i, n;
//   id <NSMutableCopying>   obj;
//
//   n = mulle_pointerarray_get_count( array);
//   for( i = 0; i < n; i++)
//   {
//      obj = mulle_pointerarray_get( array, i);
//      mulle_pointerarray_set( array, i, [obj mutableCopy]);
//   }
//}



void   mulle_idarray_get_all( mulle_idarray *array, id *dst)
{
   id   obj;

   mulle_pointerarray_for( array, obj)
   {
      *dst++ = obj;
   }     
}


void   mulle_idarray_get_in_range( mulle_idarray *array,
                                   id *dst,
                                   struct mulle_range range)
{
   uintptr_t   i;
   uintptr_t   last;

   i    = range.location;
   last = range.location + range.length;
   while( i < last)
   {
      *dst++ = mulle_pointerarray_get( array, (unsigned int) i);
      ++i;
   }
}
