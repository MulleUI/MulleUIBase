#import "import.h"

#include <stdarg.h>


void   mulleui_log( char *format, ...);

void   mulleui_log_object_method( id obj, char *method, char *format, ...);

void   mulleui_log_function( char *functionname, char *format, ...);

// gotta cast because of "const" <argh>
// convenient Logger for
#ifndef __PRETTY_FUNCTION__
# define __PRETTY_FUNCTION__   __FUNCTION__
#endif

#define MulleUILog( format, ...) \
   mulleui_log_object_method( self, (char *) __PRETTY_FUNCTION__, (char *) format, ## __VA_ARGS__)

#define MulleUICLog( format, ...) \
   mulleui_log_function( (char *) __FUNCTION__, (char *) format, ## __VA_ARGS__)

#define MulleUILogThisMethod() \
   mulleui_log_object_method( self, (char *) __PRETTY_FUNCTION__,  (char *) "")

#define MulleUICLogThisFunction() \
   mulleui_log_function( (char *) __FUNCTION__,  (char *) "")

