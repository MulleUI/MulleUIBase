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
#ifdef __has_include
# if __has_include( "NSObject.h")
#  import "NSObject.h"
# endif
#endif

#import "import.h"


struct MulleUIResourceStorage
{
   struct mulle__pointermap   _resources;
   struct mulle_set           _loanedResources;
   SEL                        _wasAddedSelector;
   SEL                        _wasRemovedSelector;
};

typedef struct { char key; }  *MulleUIResourceStorageKey_t;

// declare key: static MulleUIResourceStorageKeyDefine( name); (or keep global)
#define MulleUIResourceStorageKeyDefine( name)  \
   struct { char whatevs; } _ ## name ## __resource_key

// use key
#define MulleUIResourceStorageKey( name)  \
   (MulleUIResourceStorageKey_t) & _ ## name ## __resource_key

// if global, use this in the header to make it available
#define MulleUIResourceStorageKeyDeclare( name)  \
   extern MulleUIResourceStorageKeyDefine( name)


PROTOCOLCLASS_INTERFACE( MulleUIResourceMap, NSObject)

// implement this to return space in your instance
- (struct MulleUIResourceStorage *) _resourceStorage;

@optional

// call this in your -init
- (id) _initResourceStorage:(struct MulleUIResourceStorage *) storage;
// call this in your -finalize, if you don't have one, create one
- (void) _finalizeResourceStorage:(struct MulleUIResourceStorage *) storage;
// call this in your -dealloc
- (void) _doneResourceStorage:(struct MulleUIResourceStorage *) storage;


// special init, will call _wasRemovedSelector on removed objects
// resources that are added, are asserted to respond to this selector
// (if not 0)
- (id) _initResourceStorage:(struct MulleUIResourceStorage *) storage
          callbackSelectors:(SEL[2]) selector;

// Comment for CGContext, but the basics apply to all owners:
// Use assignResource: for images and maybe future other resources, that are only
// valid as long as the owner (context) is valid. When the context goes down
// all resources will be finalized. The resource is *NOT* retained or
// released by the context.
//
// To create a key, create a static variable and take its address. The type
// of the variable is not important. Don't make it const though, as the
// compiler may want to coalesce it with some other empty const storage.
//
// like maybe so:    static struct { char whatevs; } _myKey;
//                   #define myKey  &_myKey
//                   [foo assignResource:resource forKey:myKey];
//
// Memo: the anonymous struct may prevent accidental assignment (if this were
//       an int instead. The #define is just to make it a bit more pretty.
//
- (void) assignResource:(id) resource
                 forKey:(MulleUIResourceStorageKey_t) key;


- (id) resourceForKey:(MulleUIResourceStorageKey_t) key;

// use -setResource:forKey: if you want the context to retain the resource
// (and) release it on finalize
//
- (void) setResource:(id) resource
              forKey:(MulleUIResourceStorageKey_t) key;

- (void) removeResourceForKey:(MulleUIResourceStorageKey_t) key;
- (void) removeAllResources;

// will not callback
- (void) _removeResourceForKey:(MulleUIResourceStorageKey_t) key;

// use this to loan an already registered (but not loaned) resource
- (void) retainResource:(id) resource;

// use reposses to turn into a nonretained resourec
- (void) releaseResource:(id) resource;

- (BOOL) debugEnabled;

PROTOCOLCLASS_END()
