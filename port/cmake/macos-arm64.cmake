# Macs with Apple's own processors, from macOS 11 on. Made on a Mac with Xcode or its command line tools.
set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "")
set(CMAKE_OSX_DEPLOYMENT_TARGET 11.0 CACHE STRING "")
# macOS keeps the lowest 4 GB from programs (psp/address.h).
set(CCC_ADDRESS_START 0x100000000)
set(CCC_PROGRAM_PLACE 0x03400000)
