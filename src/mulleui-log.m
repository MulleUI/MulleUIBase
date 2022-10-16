#import "mulleui-log.h"


#import "import-private.h"


// Print into mulle_buffer first, then print to stderr so we dont get
// interrupted by another log statement (or at least minimize it)
//
// TODO: maybe push actual output to a different thread. Preformat line
//       in this thread, then push extracted bytes from mulle_buffer into
//       a fifo and let a worker thread fprints and free
//
void   mulleui_log( char *format, ...)
{
   va_list                args;
   mulle_absolutetime_t   now;
   auto char              tmp[ 256];

   if( ! format)
   {
      fprintf( stderr, "\n");
      return;
   }   

   mulle_buffer_do_flexible( buffer, tmp, sizeof( tmp))
   {
      mulle_buffer_sprintf( buffer, "%.6f %#@: ",
                           mulle_absolutetime_now(),
                           [NSThread currentThread]);
      va_start( args, format);
      {
         mulle_buffer_vsprintf( buffer, format, args);
      }
      va_end( args);
      mulle_buffer_add_char( buffer, '\n');

      fwrite( mulle_buffer_get_bytes( buffer),
              mulle_buffer_get_length( buffer),
              1,
              stderr);
   }
}


void   mulleui_log_function( char *functionname, char *format, ...)
{
   va_list                args;
   mulle_absolutetime_t   now;
   struct mulle_buffer    buffer;
   auto char              tmp[ 256];

   if( ! format)
   {
      fprintf( stderr, "\n");
      return;
   }   

   mulle_buffer_do_flexible( buffer, tmp, sizeof( tmp))
   {
      mulle_buffer_sprintf( buffer, "%.6f %#@: %s ",
                                    mulle_absolutetime_now(),
                                    [NSThread currentThread],
                                    functionname ? functionname : "???");
      va_start( args, format);
      {
         mulle_buffer_vsprintf( buffer, format, args);
      }
      va_end( args);
      mulle_buffer_add_char( buffer, '\n');

      fwrite( mulle_buffer_get_bytes( buffer),
              mulle_buffer_get_length( buffer),
              1,
              stderr);
   }
}


void   mulleui_log_object_method( id obj, char *method, char *format, ...)
{
   va_list                args;
   mulle_absolutetime_t   now;
   auto char              tmp[ 256];

   if( ! format)
   {
      fprintf( stderr, "\n");
      return;
   }   

   mulle_buffer_do_flexible( buffer, tmp, sizeof( tmp))
   {
      mulle_buffer_sprintf( buffer, "%.6f %#@: %#@ %s ",
                                    mulle_absolutetime_now(),
                                    [NSThread currentThread],
                                    obj,
                                    method ? method : "");
      va_start( args, format);
      {
         mulle_buffer_vsprintf( buffer, format, args);
      }
      va_end( args);
      mulle_buffer_add_char( buffer, '\n');

      fwrite( mulle_buffer_get_bytes( buffer),
              mulle_buffer_get_length( buffer),
              1,
              stderr);
   }
}

