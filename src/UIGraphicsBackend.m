//
//  UIGraphicsBackend.m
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
#import "UIGraphicsBackend.h"

#import "import-private.h"


NS_ENUM_TABLE( UIGraphicsBackend, 12) = 
{
   NS_ENUM_ITEM( UIGraphicsBackendNone),
   NS_ENUM_ITEM( UIGraphicsBackendDefault),

   NS_ENUM_ITEM( UIGraphicsBackendGL3),
   NS_ENUM_ITEM( UIGraphicsBackendGL3_2),
   NS_ENUM_ITEM( UIGraphicsBackendGL3Forward),     // no glVertex calls and so on
   NS_ENUM_ITEM( UIGraphicsBackendGL3_2Forward),   // s.o. no deprecated calls
   NS_ENUM_ITEM( UIGraphicsBackendGLES2),
   NS_ENUM_ITEM( UIGraphicsBackendGLES3),
// future   
   NS_ENUM_ITEM( UIGraphicsBackendVulkan1),
   NS_ENUM_ITEM( UIGraphicsBackendMetal2),
   NS_ENUM_ITEM( UIGraphicsBackendDirectX11),
   NS_ENUM_ITEM( UIGraphicsBackendDirectX12)
};

