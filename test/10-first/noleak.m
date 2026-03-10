#import <MulleUIBase/MulleUIBase.h>


static MulleUIResourceStorageKeyDefine( Terminal);


//
// set up an object that owns a MulleUIResourceMap
//
@interface Foo : MulleObject < MulleUIResourceMap>
{
   struct MulleUIResourceStorage   _resourceStorage;
}
@end


@implementation Foo

- (struct MulleUIResourceStorage *) _resourceStorage
{
   return( &_resourceStorage);
}


- (NSUInteger) debuggingFlags
{
   return( 0);
}


- (char *) UTF8String
{
   id   obj;

   obj = [self resourceForKey:MulleUIResourceStorageKey( Terminal)];
   return( [obj UTF8String]);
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


- (void) mulleGainAccessWithUniquingSet:(struct mulle_pointerset *) uniquing
{
   assert( mulle_pointerset_get( uniquing, self) == self);

   [super mulleGainAccessWithUniquingSet:uniquing];
   [self mulleGainAccessToResourcesWithUniquingSet:uniquing];
}


- (void) mulleRelinquishAccessWithUniquingSet:(struct mulle_pointerset *) uniquing
{
   assert( mulle_pointerset_get( uniquing, self) == self);

   [self mulleRelinquishAccessToResourcesWithUniquingSet:uniquing];
   [super mulleRelinquishAccessWithUniquingSet:uniquing];
}

@end


//
// just a "value" object we want to store as a resource
//
@interface Terminal : MulleObject
@end

@implementation Terminal

- (char *) UTF8String
{
   return( "VfL Bochum 1848");
}
@end



//
@implementation Foo (TAOTest)

- (void) mulleTAOTestSetup:(id) arg
{
   MULLE_C_UNUSED( arg);
}

@end

int   main( int argc, char *argv[])
{
   Foo       *foo;
   Terminal  *terminal;
   NSThread  *thread;

#if defined( __MULLE_OBJC__)
   if( mulle_objc_global_check_universe( __MULLE_OBJC_UNIVERSENAME__) != mulle_objc_universe_is_ok)
      return( 1);
#endif

   // needs MulleFoundation, if this is just linked with MulleObjC this will
   // crash
   @autoreleasepool
   {
      foo      = [Foo instance];
      terminal = [Terminal instance];
      [foo setResource:terminal
                forKey:MulleUIResourceStorageKey( Terminal)];
      mulle_printf( "%@\n", foo);

      thread = [[[NSThread alloc] initWithTarget:foo
                                        selector:@selector( mulleTAOTestSetup:)
                                          object:nil] autorelease];
      [thread mulleStart];
      [thread mulleJoin];
   }
   return( 0);
}
