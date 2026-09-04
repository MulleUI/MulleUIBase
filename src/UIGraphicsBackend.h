//
//  UIGraphicsBackend.h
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
#import "import.h"


// assume: GL3 and GL3_2 are pure supersets of OpenGLES
//         
typedef NS_ENUM( NSUInteger, UIGraphicsBackend)
{
   UIGraphicsBackendNone         = -1,
   UIGraphicsBackendDefault      = 0,

   UIGraphicsBackendGL3          = 0x1,
   UIGraphicsBackendGL3Forward   = 0x3,       // no glVertex calls and so on
   UIGraphicsBackendGL3_2        = 0x5,
   UIGraphicsBackendGL3_2Forward = 0x7,       // s.o. no deprecated calls
   UIGraphicsBackendGLES2        = 0x18,
   UIGraphicsBackendGLES3        = 0x28,
// future   
   UIGraphicsBackendVulkan1      = 0x40,
   UIGraphicsBackendMetal2       = 0x80,
   UIGraphicsBackendDirectX11    = 0x100,
   UIGraphicsBackendDirectX12    = 0x300,

   UIGraphicsBackendTerminal     = 0x10000   // this doesn't do any 3D stuff
};


#define UIGraphicsBackendIsGL3Bit      0x1
#define UIGraphicsBackendIsForwardBit  0x2
#define UIGraphicsBackendIsGLESBit     0x8
#define UIGraphicsBackendIsDirectXBit  0x100


MULLE_UI_BASE_GLOBAL
NS_ENUM_TABLE( UIGraphicsBackend, 12);



static inline char *
   UIGraphicsBackendUTF8String( UIGraphicsBackend backend)
{
   return( NS_ENUM_PRINT( UIGraphicsBackend, backend));
}



static inline int  
   UIGraphicsBackendSupportsOpenGL3( UIGraphicsBackend backend)
{
   return( (backend & UIGraphicsBackendIsGL3Bit) ? 1 : 0);
}

// UIGraphicsBackendSupportsOpenGL
static inline int
   UIGraphicsBackendSupportsOpenGL( UIGraphicsBackend backend)
{
   return( (backend & (UIGraphicsBackendIsGL3Bit|UIGraphicsBackendIsGLESBit)) ? 1 : 0);
}


static inline int  
   UIGraphicsBackendSupportsOpenGLES( UIGraphicsBackend backend)
{
   return( (backend & UIGraphicsBackendIsGLESBit) ? 1 : 0);
}


static inline int  
   UIGraphicsBackendSupportsDeprecatedOpenGL( UIGraphicsBackend backend)
{
   return( backend == UIGraphicsBackendGL3 || backend == UIGraphicsBackendGL3_2);
}


@protocol UIOSGraphicsContext

@property( assign, readonly) UIGraphicsBackend   backend;

@optional
- (void *) backendDevicePointer;   // D3D11 device, Vulkan device, etc.

@end

