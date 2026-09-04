//
//  mulleui-log.m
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
#import "mulleui-log.h"


#import "import-private.h"


MULLE_UI_BASE_GLOBAL_VAR
unsigned int   mulleui_log_prefix_bits = 0x1F;

MULLE_UI_BASE_GLOBAL_VAR
unsigned int   mulleui_log_suppressor  = 0;

MULLE_UI_BASE_GLOBAL_VAR
FILE           *mulleui_log_fp; // not compiletime constant         = stderr;


@interface MulleUILogLoader
@end


@implementation MulleUILogLoader

+ (void) load
{
   char   *s;

   s = getenv( "MulleUILogPrefixBits");
   if( s)
      mulleui_log_prefix_bits = strtol( s, NULL, 0);
   s = getenv( "MulleUILogFile");
   if( s)
      mulleui_log_fp = fopen( s, "a");

   // silently fall back
   if( ! mulleui_log_fp)
      mulleui_log_fp = stderr;
}

@end


// Print into mulle_buffer first, then print to mulleui_log_fp so we dont get
// interrupted by another log statement (or at least minimize it)
//
// TODO: maybe push actual output to a different thread. Preformat line
//       in this thread, then push extracted bytes from mulle_buffer into
//       a fifo and let a worker thread fprints and free
//
void   mulleui_log( char *format, ...)
{
   va_list     args;
   auto char   tmp[ 256];

   if( mulleui_log_suppressor)
      return;

   if( ! format)
   {
      fprintf( mulleui_log_fp, "\n");
      return;
   }   

   assert( ! strstr( format, "%@") || "use %#@ in log functions for no locking code");

   mulle_buffer_do_flexible( buffer, tmp, sizeof( tmp))
   {
      if( mulleui_log_prefix_bits & mulleui_log_prefix_time)
         mulle_buffer_sprintf( buffer, "%.6f ", mulle_absolutetime_now());
      if( mulleui_log_prefix_bits & mulleui_log_prefix_thread)
         mulle_buffer_sprintf( buffer, "%#@: ", [NSThread currentThread]);

      va_start( args, format);
      {
         mulle_buffer_vsprintf( buffer, format, args);
      }
      va_end( args);
      mulle_buffer_add_char( buffer, '\n');

      fwrite( mulle_buffer_get_bytes( buffer),
              mulle_buffer_get_length( buffer),
              1,
              mulleui_log_fp);
      fflush( mulleui_log_fp);
   }
}


void   mulleui_log_function( char *functionname, char *format, ...)
{
   va_list     args;
   auto char   tmp[ 256];

   if( mulleui_log_suppressor)
      return;

   if( ! format)
   {
      fprintf( mulleui_log_fp, "\n");
      return;
   }   

   assert( ! strstr( format, "%@") || "use %#@ in log functions for no locking code");

   mulle_buffer_do_flexible( buffer, tmp, sizeof( tmp))
   {
      if( mulleui_log_prefix_bits & mulleui_log_prefix_time)
         mulle_buffer_sprintf( buffer, "%.6f ", mulle_absolutetime_now());
      if( mulleui_log_prefix_bits & mulleui_log_prefix_thread)
         mulle_buffer_sprintf( buffer, "%#@: ", [NSThread currentThread]);
      if( mulleui_log_prefix_bits & mulleui_log_prefix_function)
         mulle_buffer_sprintf( buffer, " %s  ", functionname ? functionname : "");

      va_start( args, format);
      {
         mulle_buffer_vsprintf( buffer, format, args);
      }
      va_end( args);
      mulle_buffer_add_char( buffer, '\n');

      fwrite( mulle_buffer_get_bytes( buffer),
              mulle_buffer_get_length( buffer),
              1,
              mulleui_log_fp);
      fflush( mulleui_log_fp);
   }
}


void   mulleui_log_object_method( id obj, char *method, char *format, ...)
{
   va_list     args;
   auto char   tmp[ 256];

   if( mulleui_log_suppressor)
      return;

   if( ! format)
   {
      fprintf( mulleui_log_fp, "\n");
      return;
   }   

   assert( ! strstr( format, "%@") || "use %#@ in log functions for no locking code");

   mulle_buffer_do_flexible( buffer, tmp, sizeof( tmp))
   {
      if( mulleui_log_prefix_bits & mulleui_log_prefix_time)
         mulle_buffer_sprintf( buffer, "%.6f ", mulle_absolutetime_now());
      if( mulleui_log_prefix_bits & mulleui_log_prefix_thread)
         mulle_buffer_sprintf( buffer, "%#@: ", [NSThread currentThread]);
      if( mulleui_log_prefix_bits & mulleui_log_prefix_object)
         mulle_buffer_sprintf( buffer, "%#@ ", obj);
      if( mulleui_log_prefix_bits & mulleui_log_prefix_method)
         mulle_buffer_sprintf( buffer, " %s  ", method ? method : "");

      va_start( args, format);
      {
         mulle_buffer_vsprintf( buffer, format, args);
      }
      va_end( args);
      mulle_buffer_add_char( buffer, '\n');

      fwrite( mulle_buffer_get_bytes( buffer),
              mulle_buffer_get_length( buffer),
              1,
              mulleui_log_fp);
      fflush( mulleui_log_fp);
   }
}

