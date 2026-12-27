#
# simulator_windows.py
# PlatformIO pre: script for the Windows simulator build
#
# Adds C++-only warning flags. PlatformIO has no ini option for C++-only flags,
# and build_flags also reach C files, where GCC warns that the flag is C++-only.
# The flags apply to the libraries too (MarlinSimUI includes Marlin's headers).
#

import pioutil
if pioutil.is_pio_build():
    pioutil.env.Append(CXXFLAGS=[ "-Wno-non-c-typedef-for-linkage" ])
