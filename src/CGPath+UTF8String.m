//
//  CGPath+UTF8String.m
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
#import "CGPath+UTF8String.h"

#import "import-private.h"



void   mulle_buffer_add_cgpath_utf8string( struct mulle_buffer *buffer, CGPath *path)
{
   float          *f;
   unsigned int   n;
   float          *sentinel;
   int            cmd;
   int            element_count = 0;
   int            current_element = 0;

   if (!path)
   {
      mulle_buffer_add_string(buffer, "(null)");
      return;
   }

   n        = _mulle_floatarray_get_count(&path->_floats);
   f        = _mulle_floatarray_get_floats(&path->_floats);
   sentinel = &f[n];

   // First pass: count elements
   float *temp_f = f;
   while (temp_f < sentinel)
   {
      cmd = (int) *temp_f++;
      element_count++;

      switch (cmd)
      {
      case CGPathMoveCommand:
      case CGPathLineCommand:
         temp_f += 2;
         break;
      case CGPathArcCommand:
         temp_f += 6;
         break;
      case CGPathQuadCommand:
         temp_f += 4;
         break;
      case CGPathBezierCommand:
         temp_f += 6;
         break;
      case CGPathCloseSubpathCommand:
         break;
      case CGPathFillStyleCommand:
         temp_f++;
         break;
      }
   }

   // Format based on element count
   if (element_count == 0)
   {
      mulle_buffer_add_string(buffer, "[]");
      return;
   }

   if (element_count == 1)
   {
      mulle_buffer_add_string(buffer, "[ ");
   }
   else
   {
      mulle_buffer_add_string(buffer, "[\n");
   }

   // Second pass: format elements
   while (f < sentinel)
   {
      cmd = (int) *f++;

      if (element_count > 1)
         mulle_buffer_add_string(buffer, "   ");

      switch (cmd)
      {
      case CGPathMoveCommand:
         mulle_buffer_sprintf(buffer, "M %.2f %.2f", *f, *(f+1));
         f += 2;
         break;

      case CGPathLineCommand:
         mulle_buffer_sprintf(buffer, "L %.2f %.2f", *f, *(f+1));
         f += 2;
         break;

      case CGPathArcCommand:
         mulle_buffer_sprintf(buffer, "A %.2f %.2f %.2f %.2f %.2f %.2f",
                             *f, *(f+1), *(f+2), *(f+3), *(f+4), *(f+5));
         f += 6;
         break;

      case CGPathQuadCommand:
         mulle_buffer_sprintf(buffer, "Q %.2f %.2f %.2f %.2f",
                             *f, *(f+1), *(f+2), *(f+3));
         f += 4;
         break;

      case CGPathBezierCommand:
         mulle_buffer_sprintf(buffer, "C %.2f %.2f %.2f %.2f %.2f %.2f",
                             *f, *(f+1), *(f+2), *(f+3), *(f+4), *(f+5));
         f += 6;
         break;

      case CGPathCloseSubpathCommand:
         mulle_buffer_add_byte(buffer, 'Z');
         break;

      case CGPathFillStyleCommand:
         mulle_buffer_sprintf(buffer, "W %d", (int) *f);
         f++;
         break;

      default:
         mulle_buffer_sprintf(buffer, "? %d", cmd);
         break;
      }

      current_element++;

      if (element_count == 1)
      {
         mulle_buffer_add_string(buffer, " ]");
      }
      else if (current_element < element_count)
      {
         mulle_buffer_add_string(buffer, ",\n");
      }
      else
      {
         mulle_buffer_add_string(buffer, "\n]");
      }
   }
}


char   *CGPathUTF8String( CGPath *p)
{
   char   *s;

   mulle_buffer_do_autoreleased_string( buffer, NULL, s)
   {
      mulle_buffer_add_cgpath_utf8string(buffer, p);
   }
   return(s);
}
