# MulleUIBase

Part of [MulleUI](https://github.com/MulleUI) — UIKit-shaped modular GUI libraries for mulle-objc.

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

Use [mulle-sde](https://mulle-sde.github.io/) to add MulleUIBase to your project:

``` sh
mulle-sde add github:MulleUI/MulleUIBase
```

To only add the sources of MulleUIBase with dependency
sources use [clib](https://github.com/clibs/clib):


``` sh
clib install --out src/MulleUI MulleUI/MulleUIBase
```

Add `-isystem src/MulleUI` to your `CFLAGS` and compile all the sources that were downloaded with your project.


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



