#include "include.h"

#include <stdarg.h>
#include <stdio.h>


//
// TODO: figure out why %#@ needs to be threadsafe and how we can ensure
//       that %@ is not used, which would not be threadsafe. There is
//       something missing in there.
//
MULLE_UI_BASE_GLOBAL
void   mulleui_log( char *format, ...);

MULLE_UI_BASE_GLOBAL
void   mulleui_log_function( char *functionname, char *format, ...);

// gotta cast because of "const" <argh>
// convenient Logger for
#ifndef __PRETTY_FUNCTION__
# define __PRETTY_FUNCTION__   __FUNCTION__
#endif


#define MulleUICLog( format, ...) \
   mulleui_log_function( (char *) __FUNCTION__, (char *) format, ## __VA_ARGS__)

#if DEBUG
# define MulleUICDebugLog( format, ...) \
   mulleui_log_function( (char *) __FUNCTION__, (char *) format, ## __VA_ARGS__)
#else
# define MulleUICDebugLog( format, ...)   do {} while( 0)
#endif


#ifdef __OBJC__

MULLE_UI_BASE_GLOBAL
void   mulleui_log_object_method( id obj, char *method, char *format, ...);


# define MulleUILog( format, ...) \
   mulleui_log_object_method( self, (char *) __PRETTY_FUNCTION__, (char *) format, ## __VA_ARGS__)

# if DEBUG
#  define MulleUIDebugLog( format, ...) \
   mulleui_log_object_method( self, (char *) __PRETTY_FUNCTION__, (char *) format, ## __VA_ARGS__)
# else
#  define MulleUIDebugLog( format, ...)   do {} while( 0)
# endif
#endif


// reduce prefix of mulleui_log functions, by clearing bits:
enum
{
   mulleui_log_prefix_time     = 0x1,
   mulleui_log_prefix_thread   = 0x2,
   mulleui_log_prefix_object   = 0x4,
   mulleui_log_prefix_function = 0x8,
   mulleui_log_prefix_method   = 0x10
};

MULLE_UI_BASE_GLOBAL
unsigned int   mulleui_log_prefix_bits;

// this can be useful to disable logging during say mouse events, where we
// just don't care too see the log
MULLE_UI_BASE_GLOBAL
unsigned int   mulleui_log_suppressor;

MULLE_UI_BASE_GLOBAL
FILE   *mulleui_log_fp;
