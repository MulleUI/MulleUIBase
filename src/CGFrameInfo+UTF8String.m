//
//  CGFrameInfo+UTF8String.m
//  MulleUIBase
//
//  Copyright (c) 2025 Nat! - Mulle kybernetiK.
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
#import "CGFrameInfo+UTF8String.h"

#import "import-private.h"


char   *CGWindowInfoUTF8String( struct CGWindowInfo *info)
{
   auto char  *s;

   if( ! info)
      return( "nil");

   s = MulleObjC_asprintf( 
"(frame = %.2f %.2f %.2f %.2f,"
" framebufferSize = %td %td,"
" UIScale = %.2f %.2f,"
" pixelRatio = %.2f )",
   info->frame.origin.x, info->frame.origin.y, 
   info->frame.size.width, info->frame.size.height, 
   info->framebufferSize.width, info->framebufferSize.height, 
   info->UIScale.dx, info->UIScale.dy,
   info->pixelRatio);

   return( s);
}


char   *CGFrameInfoUTF8String( struct CGFrameInfo *info)
{
   auto char  *s;

   if( ! info)
      return( "nil");

   s = MulleObjC_asprintf( 
"(frame = %.2f %.2f %.2f %.2f,"
" framebufferSize = %td %td,"
" UIScale = %.2f %.2f,"
" pixelRatio = %.2f,"
" viewportFrame = %td %td %td %td,"
" alpha = %.6f,"
" now = %.6f )",
   info->window.frame.origin.x, info->window.frame.origin.y, 
   info->window.frame.size.width, info->window.frame.size.height, 
   info->window.framebufferSize.width, info->window.framebufferSize.height, 
   info->window.UIScale.dx, info->window.UIScale.dy,
   info->window.pixelRatio,
   info->viewportFrame.origin.x, 
   info->viewportFrame.origin.y, 
   info->viewportFrame.size.width, 
   info->viewportFrame.size.height, 
   info->alpha,
   info->now);

   return( s);
}

