## 0.2.0








* README now shows how to pull in MulleUIBase and its dependencies via CMake FetchContent and link against the MulleUIBase target
* the `#include `<MulleUIBase/MulleUIBase.h>`` include path and mulle-sde add workflow are still covered



* Replace the CMake FetchContent subproject instructions with `mulle-sde add github:MulleUI/MulleUIBase`
* Document adding sources via `clib install` and compiling with `-isystem src/MulleUI`
* Point the install and add sections at the mulle-sde documentation site

feature: add UIGraphicsUseColorEmoji graphics option

* new `UIGraphicsUseColorEmoji` flag enables a color emoji atlas (the application must supply an emoji font)
* `UIGraphicsDefaultOptions` now includes `UIGraphicsUseColorEmoji` by default


### 0.1.1








* depend on mulle-objc-tools instead of mulle-objc-list
* `find_package()` consumers now link MulleUIBase's dependencies transitively, so linking only the library no longer leaves undefined dependency symbols
* `add_subdirectory()` consumers now get the second compile stage's dependency include directories and build ordering, fixing header lookup for external source builds
* force-link all-load libraries into consumers on CMake 3.24 and newer

## 0.1.0





* **BREAKING** `fillRect` now accepts a `CGRect rect` rather than a `CGPoint position`, so callers must pass a full rectangle


### 0.0.1

Various small improvements
