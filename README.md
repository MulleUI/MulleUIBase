# MulleUIBase

#### 💺 MulleUIBase adds Objective-C to mulle-geometry and friends


# MulleUIBase

#### 💺 MulleUIBase adds Objective-C to mulle-geometry and friends

It forms the basis for MulleCG, MulleCA, MulleUIApplication.





| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/MulleUI/MulleUIBase.svg) [![Build Status](https://github.com/MulleUI/MulleUIBase/workflows/CI/badge.svg)](//github.com/MulleUI/MulleUIBase/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for MulleUIBase](https://deepwiki.com/MulleUI/MulleUIBase)






### You are here

![Overview](overview.dot.svg)





## Add

Use [mulle-sde](//github.com/mulle-sde) to add MulleUIBase to your project:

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

Use [mulle-sde](//github.com/mulle-sde) to build and install MulleUIBase and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/MulleUI/MulleUIBase/archive/latest.tar.gz
```

### Legacy Installation

Install the requirements:

| Requirements                                 | Description
|----------------------------------------------|-----------------------
| [mulle-gfx](https://github.com/mulle-gfx/mulle-gfx)             | 
| [MulleObjC](https://github.com/mulle-objc/MulleObjC)             | 💎 A collection of Objective-C root classes for mulle-objc
| [mulle-objc-list](https://github.com/mulle-objc/mulle-objc-list)             | 📒 Lists mulle-objc runtime information contained in executables.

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



