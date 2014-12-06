#!/bin/bash

COMPILER=clang++
LIBRARY_NAME=libLST.a

BUILD_DIRECTORY=build/

#enable/disable DEMO
RUN_DEMO=1

mkdir -p build/

#copy all *.cpp and *.h to build/
cp source/*.cpp $BUILD_DIRECTORY
cp source/*.h $BUILD_DIRECTORY

#change current directory to build,
#keeping track of current dir.
cd $BUILD_DIRECTORY

echo
echo "Building LST..."

#compile object files
$COMPILER -std=c++11 -stdlib=libc++ -O3 -Wall -c *.cpp -I/usr/local/include/

#make static library
ar rcs $LIBRARY_NAME *.o

echo "$LIBRARY_NAME built in $BUILD_DIRECTORY."
echo "$PWD"

#remove object files, .cpp files, and headers from build.
rm *.o *.cpp *.h

#move headers into include directory
mkdir -p include/
mkdir -p include/LST/
#mv *.h include/LST/
cp ../source/*.h include/LST/ #just in case there's other junk headers in build

#return to where we started
cd ..

echo "-"
echo "Demo:"
echo "   building..."
cd demo/
./build_demo.sh
cd ..

echo "   running..."
cd demo/
./demo
cd ..

echo "Build script completed."
echo
