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

