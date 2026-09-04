//
//  CGGeometry+UTF8String.m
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
#import "CGGeometry+UTF8String.h"

#import "import-private.h"

// TODO: is this a good idea, to make it variable ?
#define CGUTF8StringPrecision   2


// MEMO: the coding with respect to 0 is somewhat counterintuitive, but 
// at least for glibc this will produce numbers with precision as expected.
// You might ifdef for different platforms or C libraries.
//
// The g_width calculates the number to pass for precision to %g, which 
// includes the number of leading integer digits if non-zero (sic)
//
static int   g_width( double num, int precision) 
{
   // Handle negative numbers
   num = fabs(num);
    
   if( num == 0) 
      return( precision);
    
    // For numbers >= 1, log10(num) + 1 gives the digit count
    // For numbers < 1, the integer part is 0, so return 1
    return( num < 1 ? precision : (int) log10( num) + 1 + precision);
}


char   *CGFloat2UTF8String( CGFloat2 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*g %.*g", 
                            g_width( value.v0, CGUTF8StringPrecision),
                            value.v0,
                            g_width( value.v1, CGUTF8StringPrecision),
                            value.v1);
   return( s);
}


char   *CGFloat3UTF8String( CGFloat3 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*g %.*g %.*g",
                            g_width( value.v0, CGUTF8StringPrecision),
                            value.v0,
                            g_width( value.v1, CGUTF8StringPrecision),
                            value.v1,
                            g_width( value.v2, CGUTF8StringPrecision),
                            value.v2);
   return( s);
}



char   *CGFloat4UTF8String( CGFloat4 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*g %.*g %.*g %.*g",
            g_width( value.v0, CGUTF8StringPrecision),
            value.v0,
            g_width( value.v1, CGUTF8StringPrecision),
            value.v1,
            g_width( value.v2, CGUTF8StringPrecision),
            value.v2,
            g_width( value.v3, CGUTF8StringPrecision),
            value.v3);
   return( s);
}
