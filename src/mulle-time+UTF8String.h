#ifndef mulle_time_utf8string_h__
#define mulle_time_utf8string_h__

#import "import.h"

static inline char  *mulle_timeintervalrange_utf8string( struct mulle_timeintervalrange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.start, range.end));
}


static inline char  *mulle_absolutetimerange_utf8string( struct mulle_absolutetimerange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.start, range.end));
}


static inline char  *mulle_relativetimerange_utf8string( struct mulle_relativetimerange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.delay, range.duration));
}


static inline char  *mulle_calendartimerange_utf8string( struct mulle_calendartimerange range)
{
   return( MulleObjC_asprintf( "%.6f - %.6f", range.start, range.end));
}

#endif
