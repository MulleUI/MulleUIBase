### 0.1.1








* depend on mulle-objc-tools instead of mulle-objc-list
* `find_package()` consumers now link MulleUIBase's dependencies transitively, so linking only the library no longer leaves undefined dependency symbols
* `add_subdirectory()` consumers now get the second compile stage's dependency include directories and build ordering, fixing header lookup for external source builds
* force-link all-load libraries into consumers on CMake 3.24 and newer

## 0.1.0





* **BREAKING** `fillRect` now accepts a `CGRect rect` rather than a `CGPoint position`, so callers must pass a full rectangle


### 0.0.1

Various small improvements
