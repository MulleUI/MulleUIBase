//
//  UITextTypes.m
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
#import "UITextTypes.h"

#import "import-private.h"


NS_ENUM_TABLE( UITextAlignment, 3) =
{
   NS_ENUM_ITEM( UITextAlignmentLeft),
   NS_ENUM_ITEM( UITextAlignmentRight),
   NS_ENUM_ITEM( UITextAlignmentCenter)
};


NS_ENUM_TABLE( UITextVerticalAlignment, 5) =
{
   NS_ENUM_ITEM( UITextAlignmentBaseline),
   NS_ENUM_ITEM( UITextAlignmentTop),
   NS_ENUM_ITEM( UITextAlignmentBottom),
   NS_ENUM_ITEM( UITextAlignmentMiddle),
   NS_ENUM_ITEM( UITextAlignmentFill)
};


NS_ENUM_TABLE( NSLineBreakMode, 2) =
{
   NS_ENUM_ITEM( NSLineBreakByClipping),
   NS_ENUM_ITEM( NSLineBreakByWordWrapping)
};
