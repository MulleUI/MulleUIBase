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

// This is a convenient and efficient facility to manage resources.
//
// A resource is an object, that requires the container to exist. If the
// container goes down, the object should go down with it.
// "Going down" means to -finalize in this case. Typical resources are CGImage
// or CGFont tied to a CGContext.
//
// You don't want the CGContext to retain the CGImage, so you
// can get rid of it. But you don't want the CGImage to message the CGContext
// when its no longer around. The scope of the container (like CGContext or
// UIApplication) therefore defines the scope of the resource, so pick your
// container wisely.
//
// There are two forms of storage, one is set and forget and the other is
// storing the resource along with a key, for later retrieval. The key must
// be an unique memory address.
//
// You create a unique identifier with `MulleUIResourceStorageKeyDefine` for
// your resource, to be placed in static storage. The address of this storage
// is the key that will be used. Not using static/global storage is a bad error.
//
// static MulleUIResourceStorageKeyDefine( Terminal);
//
// foo = [Foo instance];
// [[UIApplication sharedInstance] setResource:foo
//                                      forKey:MulleUIResourceStorageKey( Terminal)];
//
// If you need the key global, do not define it as static and then reference
// it with MulleUIResourceStorageKeyDeclare before use.
//
// MulleUIResourceStorageKeyDeclare( Terminal);
// foo = [[UIApplication sharedInstance] resourceForKey:MulleUIResourceStorageKey( Terminal)];
//
// The resource should be released by the resource storage owner when it
// finalizes.
//
struct MulleUIResourceStorage
{
   struct mulle__pointermap   _resources;
   struct mulle_set           _loanedResources;
   SEL                        _wasAddedSelector;
   SEL                        _wasRemovedSelector;
};

typedef struct { char whatevs; }  *MulleUIResourceStorageKey_t;

// declare key: static MulleUIResourceStorageKeyDefine( name); (or keep global)
#define MulleUIResourceStorageKeyDefine( name)  \
   struct { char whatevs; } _ ## name ## __resource_key

// use key
#define MulleUIResourceStorageKey( name)  \
   (MulleUIResourceStorageKey_t) & _ ## name ## __resource_key

// if global, use this in the header to make it available
#define MulleUIResourceStorageKeyDeclare( name)  \
   extern MulleUIResourceStorageKeyDefine( name)



//
// In your class adopt the protocol and provide the storage
//
// @interface Foo < MulleUIResourceMap>
// {
//    struct MulleUIResourceStorage   *_resourceStorage;
//
// }
// @end
//
// @implementation Foo
// - (struct MulleUIResourceStorage *) _resourceStorage
// {
//    return( &_resourceStorage);
// }
//
// - (id) init
// {
//    self = [super init];
//    [self _initResourceStorage:&_resourceStorage];
//    return( self);
// }
//
// - (void) finalize
// {
//    [self _finalizeResourceStorage:&_resourceStorage];
//    [super finalize];
// }
//
// - (void) dealloc
// {
//    [self _doneResourceStorage:&_resourceStorage];
//    [super dealloc];
// }
//
// - (void) mulleGainAccessToResourcesWithUniquingSet:(struct mulle_pointerset *) uniquing
//   {
//      [super mulleGainAccessToResourcesWithUniquingSet:uniquing];
//      [self mulleRelinquishAccessToResourcesWithUniquingSet:uniquing];
//   }
//
// - (void) mulleRelinquishAccessWithUniquingSet:(struct mulle_pointerset *) uniquing
//   {
//      [self mulleRelinquishAccessToResourcesWithUniquingSet:uniquing];
//      [super mulleRelinquishAccessWithUniquingSet:uniquing];
//   }
//
// @end
//
PROTOCOLCLASS_INTERFACE( MulleUIResourceMap, NSObject)

// implement this to return space in your instance
- (struct MulleUIResourceStorage *) _resourceStorage  MULLE_OBJC_THREADSAFE_METHOD;

// also this (return with 0x0800 set for MulleUILog output)
- (NSUInteger) debuggingFlags                         MULLE_OBJC_THREADSAFE_METHOD;

@optional

// call this in your -init
- (id) _initResourceStorage:(struct MulleUIResourceStorage *) storage;

// Call this in your -finalize, as you want to finalize all
// resources when you are going down
- (void) _finalizeResourceStorage:(struct MulleUIResourceStorage *) storage;
//
// it will call -mullePerformFinalize on all resources
//

// call this in your -dealloc
- (void) _doneResourceStorage:(struct MulleUIResourceStorage *) storage;

// special init, will call _wasRemovedSelector on removed objects
// resources that are added, are asserted to respond to this selector
// (if not 0)
- (id) _initResourceStorage:(struct MulleUIResourceStorage *) storage
          callbackSelectors:(SEL[2]) selector;

// Comment for CGContext, but the basics apply to all owners:
// Use assignResource: for images and maybe future other resources, that are
// only valid as long as the owner (context) is valid. When the context goes
// down all resources will be finalized. The resource is *NOT* retained or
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

// set and forget, retains resource
- (void) addResource:(id) resource;

// set and forget, does not retain
- (void) assignResource:(id) resource;

- (void) removeResource:(id) resource;

// this will also release the resource if it was retained
- (void) removeResourceForKey:(MulleUIResourceStorageKey_t) key;

- (void) removeAllResources;

// check if resource is present
- (BOOL) containsResource:(id) search;

// will not callback
- (void) _assignResource:(id) resource
                  forKey:(MulleUIResourceStorageKey_t) key;

// will not callback
- (void) _removeResourceForKey:(MulleUIResourceStorageKey_t) key;

// use this to loan an already registered (but not loaned) resource
// you can not call this twice on a resource
- (void) retainResource:(id) resource;

// use release to turn into a nonretained resource
- (void) releaseResource:(id) resource;

- (void) mulleGainAccessToResourcesWithUniquingSet:(struct mulle_pointerset *) uniquing          MULLE_OBJC_THREADSAFE_METHOD;
- (void) mulleRelinquishAccessToResourcesWithUniquingSet:(struct mulle_pointerset *) uniquing    MULLE_OBJC_THREADSAFE_METHOD;


PROTOCOLCLASS_END()
