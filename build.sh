#!/bin/bash

clang-format -i src/*.* include/*.*
rm -rf build
mkdir build
pushd build > /dev/null 2>&1
cmake ../
cmake --build . --config Release
echo
./NetworkMonitor --verbose
popd > /dev/null 2>&1
