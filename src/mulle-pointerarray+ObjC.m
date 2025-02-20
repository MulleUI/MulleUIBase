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
