//
//  mulleui-log.h
//  MulleUIBase
//
//  Copyright (c) 2022 Nat! - Mulle kybernetiK.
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
#include "include.h"

#include <stdarg.h>
#include <stdio.h>


//
// MEMO: In your format strings do NOT use %@. Do use %-#@ for no-color and
//       %#@ for color strings, because those are thread-safe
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
