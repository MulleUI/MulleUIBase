#ifndef mulle_time_utf8string_h__
#define mulle_time_utf8string_h__

#include "include.h"

MULLE_UI_BASE_GLOBAL
char  *mulle_timeintervalrange_utf8string( struct mulle_timeintervalrange range);
MULLE_UI_BASE_GLOBAL
char  *mulle_absolutetimerange_utf8string( struct mulle_absolutetimerange range);
MULLE_UI_BASE_GLOBAL
char  *mulle_relativetimerange_utf8string( struct mulle_relativetimerange range);
MULLE_UI_BASE_GLOBAL
char  *mulle_calendartimerange_utf8string( struct mulle_calendartimerange range);

#endif
