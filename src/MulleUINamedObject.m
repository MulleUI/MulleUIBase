//
//  MulleUINamedObject.m
//  MulleUIBase
//
//  Copyright (c) <|YEAR|> Nat! - Mulle kybernetiK.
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
#import "MulleUINamedObject.h"

#import "import-private.h"

#import <MulleObjC/NSDebug.h>


PROTOCOLCLASS_IMPLEMENTATION( MulleUINamedObject)


static char  *MulleUINamedObjectUTF8String( MulleUINamedObject *self)
{
   Class   cls;
   char    *s;
   char    *name;

   cls  = [self class];
   name = [self nameUTF8String];

   mulle_buffer_do_autoreleased_string( buffer, NULL, s)
   {
      mulle_buffer_sprintf( buffer, "<%s", MulleObjCClassGetNameUTF8String( cls));
      if( name)
         mulle_buffer_sprintf( buffer, " \"%s\"", name);
      else
         if( ! MulleObjCDebugElideAddressOutput)
            mulle_buffer_sprintf( buffer, " %p", self);
      mulle_buffer_add_string( buffer, ">");
   }
   return( s);
}


- (char *) nonLockingUTF8String
{
   return( MulleUINamedObjectUTF8String( self));
}


- (char *) UTF8String
{
   return( MulleUINamedObjectUTF8String( self));
}


- (char *) colorizerPrefixUTF8String
{
   char        *name;
   uintptr_t   hash;
   int         color;

   // use a random color for this thread, thats not blackish or whitish
   // based on pointer address or preferably name
   name = [self nameUTF8String];
   if( name)
      hash = _mulle_string_hash( name);
   else
      hash  = mulle_pointer_hash( self);

   color = (hash % (230 - 22)) + 22;
   return( MulleObjC_asprintf( "\033[38;5;%dm", color));
}

PROTOCOLCLASS_END()

