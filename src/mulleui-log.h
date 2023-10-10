#include "include.h"

#include <stdarg.h>


void   mulleui_log( char *format, ...);

void   mulleui_log_function( char *functionname, char *format, ...);

// gotta cast because of "const" <argh>
// convenient Logger for
#ifndef __PRETTY_FUNCTION__
# define __PRETTY_FUNCTION__   __FUNCTION__
#endif


#define MulleUICLog( format, ...) \
   mulleui_log_function( (char *) __FUNCTION__, (char *) format, ## __VA_ARGS__)


#define MulleUICLogThisFunction() \
   mulleui_log_function( (char *) __FUNCTION__,  (char *) "")


#ifdef __OBJC__
void   mulleui_log_object_method( id obj, char *method, char *format, ...);

#define MulleUILog( format, ...) \
   mulleui_log_object_method( self, (char *) __PRETTY_FUNCTION__, (char *) format, ## __VA_ARGS__)

#define MulleUILogThisMethod() \
   mulleui_log_object_method( self, (char *) __PRETTY_FUNCTION__,  (char *) "")

#endif


// reduce prefix of mulleui_log functions, by clearing bits:
enum
{
   mulle_ui_log_prefix_time     = 0x1,
   mulle_ui_log_prefix_thread   = 0x2,
   mulle_ui_log_prefix_object   = 0x4,
   mulle_ui_log_prefix_function = 0x8,
   mulle_ui_log_prefix_method   = 0x10
};

MULLE_UI_BASE_GLOBAL
unsigned int   mulle_ui_log_prefix_bits;
