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
   [self removeAllResources];
}


- (void) _doneResourceStorage:(struct MulleUIResourceStorage *) storage
{
   struct mulle_allocator   *allocator;

   allocator = MulleObjCInstanceGetAllocator( self);

   mulle_set_done( &storage->_loanedResources);
   _mulle__pointermap_done( &storage->_resources, allocator);
}


- (void) assignResource:(id) resource
                 forKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   id                              old;
   struct mulle_allocator          *allocator;

   assert( key);
   assert( resource);
   assert( ! storage->_wasAddedSelector
           || [resource respondsToSelector:storage->_wasAddedSelector]);
   assert( ! storage->_wasRemovedSelector
           || [resource respondsToSelector:storage->_wasRemovedSelector]);

   old = _mulle__pointermap_get( &storage->_resources, key);
   if( old)
      mulle_set_remove( &storage->_loanedResources, old);

   allocator = MulleObjCInstanceGetAllocator( self);
   _mulle__pointermap_set( &storage->_resources, key, resource, allocator);

   if( storage->_wasAddedSelector)
      [resource performSelector:storage->_wasAddedSelector
                     withObject:self];
}


- (id) resourceForKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   return( _mulle__pointermap_get( &storage->_resources, key));
}


- (void) _removeResourceForKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   id                              old;
   struct mulle_allocator          *allocator;

   assert( ! mulle_set_get( &storage->_loanedResources, key));

   old = _mulle__pointermap_get( &storage->_resources, key);
   if( old)
      mulle_set_remove( &storage->_loanedResources, old);

   allocator = MulleObjCInstanceGetAllocator( self);
   _mulle__pointermap_remove( &storage->_resources, key, allocator);
}


- (void) removeResourceForKey:(MulleUIResourceStorageKey_t) key
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];
   struct mulle_allocator          *allocator;
   id                              resource;

   assert( key);
   assert( ! mulle_set_get( &storage->_loanedResources, key));

   resource = _mulle__pointermap_get( &storage->_resources, key);
   if( resource)
      mulle_set_remove( &storage->_loanedResources, resource);

   allocator = MulleObjCInstanceGetAllocator( self);
   if( _mulle__pointermap_remove( &storage->_resources, key, allocator))
      if( storage->_wasRemovedSelector)
         [resource performSelector:storage->_wasRemovedSelector
                        withObject:self];
}


- (void) removeAllResources
{
   struct MulleUIResourceStorage        *storage = [self _resourceStorage];
   struct mulle__pointermapenumerator   rover;
   struct mulle__pointermap             tmp;
   struct mulle_allocator               *allocator;
   id                                   resource;
   void                                 *key;

   mulle_set_reset( &storage->_loanedResources);

   allocator = MulleObjCInstanceGetAllocator( self);
   if( ! storage->_wasRemovedSelector)
   {
      _mulle__pointermap_reset( &storage->_resources, allocator);
      return;
   }

   tmp = storage->_resources;
   _mulle__pointermap_init( &storage->_resources, 0, allocator);

   rover = _mulle__pointermap_enumerate( &tmp);
   while( _mulle__pointermapenumerator_next( &rover, (void **) &key, (void **) &resource))
      [resource performSelector:storage->_wasRemovedSelector
                     withObject:self];
   mulle__pointermapenumerator_done( &rover);

   _mulle__pointermap_done( &tmp, allocator);
}


- (void) retainResource:(id) resource
{
   struct MulleUIResourceStorage   *storage = [self _resourceStorage];

   assert( ! mulle_pointerpair_is_invalid( mulle__pointermap_find_by_value( &storage->_resources, resource)));
   assert( ! mulle_set_get( &storage->_loanedResources, resource));

   if( [self debugEnabled])
      MulleUILog( "retain %@", resource);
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

   if( [self debugEnabled])
      MulleUILog( "release %@", resource);
   mulle_set_remove( &storage->_loanedResources, resource);
}

- (BOOL) debugEnabled
{
   return( NO);
}

PROTOCOLCLASS_END()
