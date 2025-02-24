#import <MulleUIBase/MulleUIBase.h>

static MulleUIResourceStorageKeyDefine( Test);

@interface ResourceMapTest : MulleObject < MulleUIResourceMap>
{
   struct MulleUIResourceStorage   _resourceStorage;
}
@end


@implementation ResourceMapTest

- (struct MulleUIResourceStorage *) _resourceStorage
{
   return( &_resourceStorage);
}

- (NSUInteger) debuggingFlags
{
   return( 0);
}

- (id) init
{
   self = [super init];
   [self _initResourceStorage:&_resourceStorage];
   return( self);
}

- (void) finalize
{
   [self _finalizeResourceStorage:&_resourceStorage];
   [super finalize];
}

- (void) dealloc
{
   [self _doneResourceStorage:&_resourceStorage];
   [super dealloc];
}

@end


@interface TestResource : NSObject
@end

@implementation TestResource
@end


int   main( void)
{
   ResourceMapTest   *map;
   TestResource     *resource;

#ifdef __MULLE_OBJC__
   if( mulle_objc_global_check_universe( __MULLE_OBJC_UNIVERSENAME__) != mulle_objc_universe_is_ok)
      return( 1);
#endif

   @autoreleasepool
   {
      // Test 1: Basic allocation/deallocation
      map = [[ResourceMapTest new] autorelease];

      // Test 2: Add and remove resource
      resource = [[TestResource new] autorelease];
      [map assignResource:resource
                 forKey:MulleUIResourceStorageKey( Test)];
      [map retainResource:resource];  // Now this should work
      [map removeResourceForKey:MulleUIResourceStorageKey( Test)];

      // Test 3: Multiple resources and removeAll
      resource = [[TestResource new] autorelease];
      [map assignResource:resource
                 forKey:MulleUIResourceStorageKey( Test)];
      [map retainResource:resource];
      [map removeAllResources];
   }

   return( 0);
}