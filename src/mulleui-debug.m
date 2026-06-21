#define _GNU_SOURCE

#import "import-private.h"
#import "mulleui-debug.h"

#include <fcntl.h>
#include <stdio.h>
#ifndef _WIN32
# include <sys/file.h>
#else
# include <io.h>
# include <sys/locking.h>
#endif


@interface NSObject( Future) < MulleObjCFuture>

- (id) bitmapImage;
- (BOOL) writeToPNGUTF8String:(char *) s;

@end


char *MulleUIUniquelySequencedFilename( char *name, char *extension)
{
   FILE        *fp;
   char        *s;
   NSUInteger   count;
   int          fd;
   char         *sep;

   name = (name && *name) ? name : "unknown";

   s  = MulleObjC_asprintf( ".mulle-%s-count", name);

   fd = open( s, O_RDWR | O_CREAT, 0660);
   if( fd < 0)
      return( NULL);

   // Using flock instead of fcntl here because
   //
   // https://gavv.github.io/articles/file-locks/
   //
   // This means that with POSIX record locks (fcntl), it is possible to
   // synchronize processes, but not threads.

#ifdef _WIN32
   _locking( fd, _LK_LOCK, 1);
#else
   flock( fd, LOCK_EX);
#endif

   fp = fdopen(fd, "r+");
   if( ! fp)
      return( NULL);

   count = -1;
   fscanf( fp, "%tu\n", &count);
   ++count;
   if( fseek( fp, 0, SEEK_SET))
      abort();

   if( fprintf( fp, "%tu\n", count) < 0)
      abort();

#ifdef _WIN32
   _locking( fd, _LK_UNLCK, 1);
#else
   flock( fd, LOCK_UN);
#endif
   fclose( fp);

   sep       = extension ? "." : "";
   extension = extension ? extension : "";

   if( ! count)
      s = MulleObjC_asprintf( "%s%s%s", name, sep, extension);
   else
      s = MulleObjC_asprintf( "%s-%tu%s%s", name, count, sep, extension);
   return( s);
}


char   *MulleUIWriteImageToPNGFileSequence( id image, char *name)
{
   char   *s;

   if( ! [image respondsToSelector:@selector( bitmapImage)])
      return( NULL);

   s = MulleUIUniquelySequencedFilename( name, "png");
   if( ! s)
      return( NULL);

   if( ! [[image bitmapImage] writeToPNGUTF8String:s])
      return( NULL);

   return( s);
}


/*
 * Save a UIBitmapImage asynchronously. There is no success event posted
 * as this is just for debugging.
 */
struct mulle_ui_thread_info
{
   char  *name;
   id    bitmapImage;
};


static int   async_save_png( NSThread *thread, void *argument)
{
   struct mulle_ui_thread_info  *info = argument;

   MulleUIWriteImageToPNGFileSequence( info->bitmapImage, info->name);

   [info->bitmapImage autorelease];
   mulle_free( info->name);
   mulle_free( info);
   return( 0);
}


void   MulleUIWriteImageToPNGFileSequenceAsync( id image, char *name)
{
   struct mulle_ui_thread_info   tmp;
   struct mulle_ui_thread_info   *info;

   if( ! image)
      return;

   tmp.bitmapImage = [[image bitmapImage] retain];
   if( ! tmp.bitmapImage)
      abort();

   tmp.name = mulle_strdup( name);
   if( ! tmp.name || ! * tmp.name)
      abort();

   info = mulle_malloc( sizeof( *info));
   memcpy( info, &tmp, sizeof(  *info));

   //
   // now run this in own thread
   //
   [NSThread mulleDetachNewThreadWithFunction:async_save_png
                                     argument:info];
}

//
// TODO: nice idea, but frames must be same size...
//       also need a JPG encoder (stbi)
//       -> move to UIImage ?
//
#if 0
@interface MulleUIAVIWriter
@end

@implementation MulleUIAVIWriter

static struct mulle_concurrent_hashmap   avi_fds;

+ (void) load
{
   mulle_concurrent_hashmap_init( &avi_fds, 0, NULL);
}

+ (void) unload
{
   mulle_concurrent_hashmap_done( &avi_fds);
}


static void   async_save_avi( NSThread *thread, void *argument)
{
   struct mulle_ui_thread_info  *info = argument;
   uintptr_t                    hash;
   struct gwavi_t               *avip;
   //
   // so we keep an AVI file open for the duration of the program.
   // Which means we need a lock protected lookup table for open
   // AVI files.
   //
   hash = _mulle_fnv1a( info->name);
   avip = mulle_concurrent_hashmap_lookup( &avi_fds, hash);
   if( ! avip)
   {
      avip = gwavi_open( info->name, 1024, 768)
   }
   MulleUIWriteImageToAVIFile( info->bitmapImage, info->name);

   [info->bitmapImage autorelease];
   mulle_free( info->name);
   mulle_free( info);
}


void   MulleUIWriteImageToAVIFileAsync( id image, char *name)
{
   struct mulle_ui_thread_info   tmp;
   struct mulle_ui_thread_info   *info;

   if( ! image)
      return;

   tmp.bitmapImage = [[image bitmapImage] retain];
   if( ! tmp.bitmapImage)
      abort();

   tmp.name = mulle_strdup( name);
   if( ! tmp.name || ! * tmp.name)
      abort();

   info = mulle_malloc( sizeof( *info));
   memcpy( info, &tmp, sizeof(  *info));

   //
   // now run this in own thread
   //
   [NSThread mulleDetachNewThreadWithFunction:async_save_avi
                                     argument:info];
}


@end

#endif