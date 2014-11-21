#!/bin/bash

#overwrite or create build/
rm -rf build/
mkdir build

#copy all *.cpp and *.h to build/
cp source/*.cpp build/
cp source/*.h build/

#change current directory to build,
#keeping track of current dir.
pushd build/

#compile object files
clang++ -std=c++11 -stdlib=libc++ -O3 -Wall -c *.cpp -I/usr/local/include/

#make static library in lib/
mkdir lib/
ar rcs lib/libLST.a *.o

#remove object files and .cpp files from build.
rm *.o
rm *.cpp

#move headers into include directory
mkdir include/
mkdir include/LST/
mv *.h include/LST/

#list objects in library
ar -t lib/libLST.a

#return to where we started
popd
