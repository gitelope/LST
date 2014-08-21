#!/bin/bash
#make sure build exists
mkdir build/
#clean out build/
rm build/*
#copy all *.cpp and *.h to build/
cp *.cpp build/
cp *.h build/
#change current directory to build/
pushd build/
#compile object files
clang++ -std=c++11 -stdlib=libc++ -O3 -Wall -c *.cpp
#create lib/ if it does not exist
mkdir lib/
#clean out lib/
rm -rf lib/*
#make static library
ar rcs lib/libLST.a *.o
#remove object files and .cpp files from build.
rm *.o
rm *.cpp
#make sure include/ exists
mkdir include/
#clean out include/
rm -rf include/*
#copy headers there
mv *.h include/
#list objects in library
ar -t lib/libLST.a
popd
