//
//  MulleUIResourceArray.m
//  MulleUIBase
//
//  Copyright (c) 2023 Nat! - Mulle kybernetiK.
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
#import "MulleUIResourceMap.h"

#import "import-private.h"

#import "mulleui-log.h"


PROTOCOLCLASS_IMPLEMENTATION( MulleUIResourceMap)

- (id) _initResourceStorage:(struct MulleUIResourceStorage *) storage
          callbackSelectors:(SEL[ 2]) selector
{
   struct mulle_allocator   *allocator;

   allocator = MulleObjCInstanceGetAllocator( self);
   _mulle__pointermap_init( &storage->_resources, 0, allocator);

   // accessor code will retain/release
   mulle_set_init( &storage->_loanedResources,
                   0,
                   (void *) &_MulleObjCContainerRetainPointerCompareKeyCallback,
                   allocator);

   storage->_wasAddedSelector   = selector[ 0];
   storage->_wasRemovedSelector = selector[ 1];

   return( self);
}


- (id) _initResourceStorage:(struct MulleUIResourceStorage *) storage
{
   static SEL   empty[ 2] = { 0, 0 };

   return( [self _initResourceStorage:storage
                    callbackSelectors:empty]);
}


- (void) _finalizeResourceStorage:(struct MulleUIResourceStorage *) storage
{
   id      resource;
   void    *key;

   mulle__pointerarray_do_flexible( tmp, 16)
   {
      mulle__pointermap_for( &storage->_resources, key, resource)
      {
         mulle__pointerarray_add( tmp, resource, NULL);
      }

      // because resources modify our storage again, as they
      // unregister themselves, we need to run this on a copy
      mulle__pointerarray_for( tmp, resource)
      {
         [resource mullePerformFinalize];
      }
   }
}


- (void) _doneResourceStorage:(struct MulleUIResourceStorage *) storage
{
   struct mulle_allocator   *allocator;

   allocator = MulleObjCInstanceGetAllocator( self);

   // don't call this when closing down
   storage->_wasAddedSelector   = 0;
   storage->_wasRemovedSelector = 0;

   // this may have been done in -finalize already, but doing it again
   // is no problem
   [self removeAllResources];

   mulle_set_done( &storage->_loanedResources);
   _mulle__pointermap_done( &storage->_resources, allocator);
}


static id  _MulleUIResourceMapRemove( id <MulleUIResourceMap> self,
                                      struct MulleUIResourceStorage *storage,
                                      MulleUIResourceStorageKey_t key)
{
   struct mulle_allocator   *allocator;
   id                       resource;

   assert( key);

   resource = _mulle__pointermap_get( &storage->_resources, key);
   if( ! resource)
      return( nil);

   mulle_set_remove( &storage->_loanedResources, resource);

   allocator = MulleObjCInstanceGetAllocator( self);
   _mulle__pointermap_remove( &storage->_resources, key, allocator);
   if( [self debuggingFlags] & 0x0800)
      MulleUILog( "remove %#@", resource);
   return( resource);
}


- (void) _assignResource:(id) resource
                  forKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   struct mulle_allocator          *allocator;

   assert( key);
   assert( resource);

   if( [self debuggingFlags] & 0x0800)
      MulleUILog( "add %#@", resource);

   allocator = MulleObjCInstanceGetAllocator( self);
   _mulle__pointermap_set( &storage->_resources, key, resource, allocator);
}


- (void) assignResource:(id) resource
                 forKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   assert( ! storage->_wasAddedSelector
           || [resource respondsToSelector:storage->_wasAddedSelector]);
   assert( ! storage->_wasRemovedSelector
           || [resource respondsToSelector:storage->_wasRemovedSelector]);

   if( storage->_wasRemovedSelector)
      _MulleUIResourceMapRemove( self, storage, key);

   [self _assignResource:resource
                  forKey:key];

   // this assert is here, because in CGContext we do want to assign a
   // resource during finalization. If this gets painful too often,
   // "just" comment it out
   assert( ! _mulle_objc_object_is_finalized( self));

   if( storage->_wasAddedSelector)
      [resource performSelector:storage->_wasAddedSelector
                     withObject:self];
}


// set and forget, does not retain
- (void) assignResource:(id) resource
{
   if( resource)
      [self assignResource:resource
                    forKey:(MulleUIResourceStorageKey_t) resource];
}


- (void) retainResource:(id) resource
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   assert( mulle__pointermap_has_value( &storage->_resources, resource));
   assert( ! mulle_set_get( &storage->_loanedResources, resource));

   if( [self debuggingFlags] & 0x0800)
      MulleUILog( "retain %#@", resource);

   assert( ! _mulle_objc_object_is_finalized( self));
   mulle_set_insert( &storage->_loanedResources, resource);
}


- (void) setResource:(id) resource
              forKey:(MulleUIResourceStorageKey_t) key
{
   [self assignResource:resource
                 forKey:key];
   [self retainResource:resource];
}


- (void) releaseResource:(id) resource
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   assert( mulle_set_get( &storage->_loanedResources, resource));

   if( [self debuggingFlags] & 0x0800)
      MulleUILog( "release %#@", resource);
   mulle_set_remove( &storage->_loanedResources, resource);
}


// set and forget, retains resource
- (void) addResource:(id) resource
{
   if( resource)
      [self setResource:resource
                 forKey:(MulleUIResourceStorageKey_t) resource];
}



- (id) resourceForKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   return( _mulle__pointermap_get( &storage->_resources, key));
}



- (void) _removeResourceForKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   _MulleUIResourceMapRemove( self, storage, key);
}


- (void) removeResourceForKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   id                              resource;

   resource = _MulleUIResourceMapRemove( self, storage, key);
   if( resource && storage->_wasRemovedSelector)
      [resource performSelector:storage->_wasRemovedSelector
                     withObject:self];
}


- (void) removeResource:(id) resource
{
   if( resource)
      [self removeResourceForKey:(MulleUIResourceStorageKey_t) resource];
}


- (void) mulleGainAccessToResourcesWithUniquingSet:(struct mulle_pointerset *) uniquing
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   id                              resource;
   void                            *key;

   mulle__pointermap_for( &storage->_resources, key, resource)
   {
      if( mulle_pointerset_insert( uniquing, resource))
         [resource mulleGainAccessWithUniquingSet:uniquing];
   }
}


- (void) mulleRelinquishAccessToResourcesWithUniquingSet:(struct mulle_pointerset *) uniquing
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   id                              resource;
   void                            *key;

   mulle__pointermap_for( &storage->_resources, key, resource)
   {
      if( mulle_pointerset_insert( uniquing, resource))
         [resource mulleRelinquishAccessWithUniquingSet:uniquing];
   }
}


- (BOOL) containsResource:(id) search
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   id                              resource;
   void                            *key;
   BOOL                            flag;

   flag = NO;
   mulle__pointermap_for( &storage->_resources, key, resource)
   {
      if( search == resource)
      {
         flag = YES;
         break;
      }
   }
   return( flag);
}


- (void) removeAllResources
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   struct mulle__pointermap        tmp;
   struct mulle_allocator          *allocator;
   id                              resource;
   void                            *key;

   mulle_set_reset( &storage->_loanedResources);

   // just debuggin code
   if( [self debuggingFlags] & 0x0800)
   {
      mulle__pointermap_for( &storage->_resources, key, resource)
      {
         MulleUILog( "remove %#@", resource);
      }
   }

   allocator = MulleObjCInstanceGetAllocator( self);
   if( ! storage->_wasRemovedSelector)
   {
      _mulle__pointermap_reset( &storage->_resources, allocator);
      return;
   }

   tmp = storage->_resources;
   _mulle__pointermap_init( &storage->_resources, 0, allocator);

   mulle__pointermap_for( &tmp, key, resource)
   {
      [resource performSelector:storage->_wasRemovedSelector
                     withObject:self];
   }

   _mulle__pointermap_done( &tmp, allocator);
}


#ifndef NDEBUG
static int   mulle__pointermap_has_value( struct mulle__pointermap *map, void *resource)
{
   void   *key;
   void   *value;

   mulle__pointermap_for( map, key, value)
   {
      if( value == resource)
         return( 1);
   }
   return( 0);
}
#endif

PROTOCOLCLASS_END()
