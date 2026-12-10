# MulleUIBase

#### Part of [MulleUI](https://github.com/MulleUI) — UIKit-shaped modular GUI libraries for mulle-objc.

MulleUIBase is the common foundation of MulleUI. It adds Objective-C
convenience around the base C types of mulle-geometry and friends (like
`UIEdgeInsets`), plus the input, text, resource-map and logging types that
MulleCG, MulleCA and MulleUIApplication all share. Its `UIGraphicsDrawing`
protocol defines the drawing operations that a graphics backend implements.



| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/MulleUI/MulleUIBase.svg) [![Build Status](https://github.com/MulleUI/MulleUIBase/workflows/CI/badge.svg)](//github.com/MulleUI/MulleUIBase/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for MulleUIBase](https://deepwiki.com/MulleUI/MulleUIBase)




## Documentation & Guides

* [API Summary](asset/dox/api/toc)
* [Coder Guide](asset/howto/coder/mulle-ui-base)
* [Debugger Guide](asset/howto/debugger/mulle-ui-base)
* [Verifier Guide](asset/howto/verifier/mulle-ui-base)

## Usage

The geometry structs from mulle-geometry become printable with the
`*UTF8String` helpers, which is handy for logging and UI code:

``` objc
#import <MulleUIBase/MulleUIBase.h>

int  main( void)
{
   CGRect     frame;
   CGPoint    origin;
   CGSize     size;

   frame  = CGRectMake( 10.0, 20.0, 300.0, 150.0);
   origin = CGRectGetOrigin( frame);
   size   = CGRectGetSize( frame);

   printf( "frame  %s\n", CGRectUTF8String( frame));
   printf( "origin %s\n", CGPointUTF8String( origin));
   printf( "size   %s\n", CGSizeUTF8String( size));
   return( 0);
}
```

MulleUIBase also provides `UIEdgeInsets`, `CGFrameInfo`, `MullePointHistory`
and the `MulleUIResourceMap` protocol that the other MulleUI projects build on.


### You are here

![Overview](overview.dot.svg)





## Add





### Add MulleUIBase as a cmake subproject

In your code include its header:

``` c
#include <MulleUIBase/MulleUIBase.h>
```

Add MulleUIBase and its dependencies to your `CMakeLists.txt` with
[FetchContent](https://cmake.org/cmake/help/latest/module/FetchContent.html):

``` cmake
include( FetchContent)

include_directories( SYSTEM "${CMAKE_BINARY_DIR}/include")

set( STDTHREADS_TAG "master" CACHE STRING "branch or tag to fetch stdthreads from")

FetchContent_Declare( STDTHREADS
   GIT_REPOSITORY 
   GIT_TAG        "${STDTHREADS_TAG}")
FetchContent_MakeAvailable( STDTHREADS)

set( PTHREAD_TAG "master" CACHE STRING "branch or tag to fetch pthread from")

FetchContent_Declare( PTHREAD
   GIT_REPOSITORY 
   GIT_TAG        "${PTHREAD_TAG}")
FetchContent_MakeAvailable( PTHREAD)

set( MULLE__CORE_TAG "master" CACHE STRING "branch or tag to fetch mulle-core from")

FetchContent_Declare( MULLE__CORE
   GIT_REPOSITORY https://github.com/mulle-core/mulle-core.git
   GIT_TAG        "${MULLE__CORE_TAG}")
FetchContent_MakeAvailable( MULLE__CORE)

set( ZLIB_TAG "master" CACHE STRING "branch or tag to fetch zlib from")

FetchContent_Declare( ZLIB
   GIT_REPOSITORY https://github.com/madler/zlib.git
   GIT_TAG        "${ZLIB_TAG}")
FetchContent_MakeAvailable( ZLIB)

set( MULLE__GFX_TAG "master" CACHE STRING "branch or tag to fetch mulle-gfx from")

FetchContent_Declare( MULLE__GFX
   GIT_REPOSITORY https://github.com/mulle-gfx/mulle-gfx.git
   GIT_TAG        "${MULLE__GFX_TAG}")
FetchContent_MakeAvailable( MULLE__GFX)

set( MULLE__CORE__ALL__LOAD_TAG "master" CACHE STRING "branch or tag to fetch mulle-core-all-load from")

FetchContent_Declare( MULLE__CORE__ALL__LOAD
   GIT_REPOSITORY https://github.com/mulle-core/mulle-core-all-load.git
   GIT_TAG        "${MULLE__CORE__ALL__LOAD_TAG}")
FetchContent_MakeAvailable( MULLE__CORE__ALL__LOAD)

set( MULLE__OBJC__RUNTIME_TAG "master" CACHE STRING "branch or tag to fetch mulle-objc-runtime from")

FetchContent_Declare( MULLE__OBJC__RUNTIME
   GIT_REPOSITORY https://github.com/mulle-objc/mulle-objc-runtime.git
   GIT_TAG        "${MULLE__OBJC__RUNTIME_TAG}")
FetchContent_MakeAvailable( MULLE__OBJC__RUNTIME)

set( MULLE__OBJC__DEBUG_TAG "master" CACHE STRING "branch or tag to fetch mulle-objc-debug from")

FetchContent_Declare( MULLE__OBJC__DEBUG
   GIT_REPOSITORY https://github.com/mulle-objc/mulle-objc-debug.git
   GIT_TAG        "${MULLE__OBJC__DEBUG_TAG}")
FetchContent_MakeAvailable( MULLE__OBJC__DEBUG)

set( MULLE__OBJC__CC_TAG "master" CACHE STRING "branch or tag to fetch mulle-objc-cc from")

FetchContent_Declare( MULLE__OBJC__CC
   GIT_REPOSITORY https://github.com/mulle-cc/mulle-objc-cc.git
   GIT_TAG        "${MULLE__OBJC__CC_TAG}")
FetchContent_MakeAvailable( MULLE__OBJC__CC)

set( MULLEOBJC_TAG "master" CACHE STRING "branch or tag to fetch MulleObjC from")

FetchContent_Declare( MULLEOBJC
   GIT_REPOSITORY https://github.com/mulle-objc/MulleObjC.git
   GIT_TAG        "${MULLEOBJC_TAG}")
FetchContent_MakeAvailable( MULLEOBJC)

set( MULLE__OBJC__TOOLS_TAG "master" CACHE STRING "branch or tag to fetch mulle-objc-tools from")

FetchContent_Declare( MULLE__OBJC__TOOLS
   GIT_REPOSITORY https://github.com/mulle-objc/mulle-objc-tools.git
   GIT_TAG        "${MULLE__OBJC__TOOLS_TAG}")
FetchContent_MakeAvailable( MULLE__OBJC__TOOLS)

set( MULLEUIBASE_TAG "master" CACHE STRING "branch or tag to fetch MulleUIBase from")

FetchContent_Declare( MULLEUIBASE
   GIT_REPOSITORY https://github.com/MulleUI/MulleUIBase.git
   GIT_TAG        "${MULLEUIBASE_TAG}")
FetchContent_MakeAvailable( MULLEUIBASE)

target_link_libraries( ${PROJECT_NAME} PUBLIC MulleUIBase)
```

Or add to your mulle-sde project with:

``` sh
mulle-sde add github:MulleUI/MulleUIBase
```

## Install

Use [mulle-sde](https://mulle-sde.github.io/) to build and install MulleUIBase and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/MulleUI/MulleUIBase/archive/latest.tar.gz
```

### Manual Installation

Install the requirements:

| Requirements                                 | Description
|----------------------------------------------|-----------------------
| [mulle-gfx](https://github.com/mulle-gfx/mulle-gfx)             | 🧰 The amalgamated mulle-gfx libraries
| [MulleObjC](https://github.com/mulle-objc/MulleObjC)             | 💎 A collection of Objective-C root classes for mulle-objc
| [mulle-objc-tools](https://github.com/mulle-objc/mulle-objc-tools)             | 📒 Lists mulle-objc runtime information contained in executables.

Download the latest [tar](https://github.com/MulleUI/MulleUIBase/archive/refs/tags/latest.tar.gz) or [zip](https://github.com/MulleUI/MulleUIBase/archive/refs/tags/latest.zip) archive and unpack it.

Install **MulleUIBase** into `/usr/local` with [cmake](https://cmake.org):

``` sh
PREFIX_DIR="/usr/local"
cmake -B build                               \
      -DMULLE_SDK_PATH="${PREFIX_DIR}"       \
      -DCMAKE_INSTALL_PREFIX="${PREFIX_DIR}" \
      -DCMAKE_PREFIX_PATH="${PREFIX_DIR}"    \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


## Author

[Nat!](https://mulle-kybernetik.com/weblog) for Mulle kybernetiK  



