#import "mulle-time+UTF8String.h"

#import "import.h"


char  *mulle_timeintervalrange_utf8string( struct mulle_timeintervalrange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.start, range.end));
}


char  *mulle_absolutetimerange_utf8string( struct mulle_absolutetimerange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.start, range.end));
}


char  *mulle_relativetimerange_utf8string( struct mulle_relativetimerange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.delay, range.duration));
}


char  *mulle_calendartimerange_utf8string( struct mulle_calendartimerange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.start, range.end));
}
