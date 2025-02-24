#import <MulleUIBase/MulleUIBase.h>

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


int   main( void)
{
   ResourceMapTest   *map;

#ifdef __MULLE_OBJC__
   if( mulle_objc_global_check_universe( __MULLE_OBJC_UNIVERSENAME__) != mulle_objc_universe_is_ok)
      return( 1);
#endif

   @autoreleasepool
   {
      map = [ResourceMapTest object];
      [map setResource:[NSObject object]
              forKey:(void *) 0x1848];
   }

   return( 0);
}#import <MulleUIBase/MulleUIBase.h>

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


int   main( void)
{
   ResourceMapTest   *map;

#ifdef __MULLE_OBJC__
   if( mulle_objc_global_check_universe( __MULLE_OBJC_UNIVERSENAME__) != mulle_objc_universe_is_ok)
      return( 1);
#endif
   @autoreleasepool
   {
      map = [ResourceMapTest object];
      [map assignResource:[NSObject object]
                   forKey:(void *) 0x1848];
   }
   return( 0);
}