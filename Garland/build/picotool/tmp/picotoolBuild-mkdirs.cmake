# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/liston/Documents/Pico_Projects/Garland/build/_deps/picotool-src"
  "/home/liston/Documents/Pico_Projects/Garland/build/_deps/picotool-build"
  "/home/liston/Documents/Pico_Projects/Garland/build/_deps"
  "/home/liston/Documents/Pico_Projects/Garland/build/picotool/tmp"
  "/home/liston/Documents/Pico_Projects/Garland/build/picotool/src/picotoolBuild-stamp"
  "/home/liston/Documents/Pico_Projects/Garland/build/picotool/src"
  "/home/liston/Documents/Pico_Projects/Garland/build/picotool/src/picotoolBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/liston/Documents/Pico_Projects/Garland/build/picotool/src/picotoolBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/liston/Documents/Pico_Projects/Garland/build/picotool/src/picotoolBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
