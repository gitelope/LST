#!/bin/bash

libraryName="libLST.a"
buildDirectory="build"
sourceDirectory="source"

languageStandard="c++11"
optimization="-O3"
warningFlags="-Wall -Wsign-compare"

extraFlags=""
#extraFlags="-DNDEBUG" # disable assertions

#platform-specific flags
case "$OSTYPE" in

    darwin*) 
    OS="OSX"
    compiler="clang++"
    headerSearchPath="/usr/local/include/"
    extraFlags="-stdlib=libc++"
    ;;
    
    linux*)   
    OS="LINUX"
    compiler="g++"
    headerSearchPath="/usr/include"
    ;;
  
    #cygwin*)
    #OS="CYGWIN";;
    #msys*)  
    #OS="MSYS";;
    
  	*)        
  	OS="unsupported";;
  	
esac

if [ $OS == "unsupported" ]
then
  echo "Unsupported OS: $OSTYPE"
  exit 1
fi

echo
echo "Building LST for $OS with $compiler"
echo

rm -rf $buildDirectory/*
mkdir -p $buildDirectory
pushd $buildDirectory > /dev/null

#compile object files
$compiler -c ../$sourceDirectory/*.cpp  \
-std=$languageStandard \
-I$headerSearchPath \
$optimization $warningFlags $extraFlags

#make static library from object files
ar rcs $libraryName *.o
rm *.o

#copy headers into include directory
mkdir -p include/
mkdir -p include/LST/
cp ../$sourceDirectory/*.h include/LST/
cp ../$sourceDirectory/*.hpp include/LST/

#if library exists
if [ -f "$libraryName" ]
then
    echo
    echo "$libraryName built in $buildDirectory/"
    echo
else
    echo
    echo "$libraryName failed to build."
    echo
fi

popd > /dev/null
