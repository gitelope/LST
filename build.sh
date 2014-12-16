#!/bin/bash

LIBRARY_NAME="libLST.a"
BUILD_DIRECTORY="build"
SOURCE_DIRECTORY="source"
LANGUAGE_STANDARD="-std=c++11"
OPTIMIZATION="-O3"
WARNING_FLAGS="-Wall -Wsign-compare"

#platform-specific flags
case "$OSTYPE" in
    
    darwin*) 
    OS="OSX"
    COMPILER="clang++"
    HEADER_SEARCH_FLAG="-I/usr/local/include"
    STANDARD_LIBRARY="-stdlib=libc++"
    ;;
    
    linux*)   
    OS="LINUX"
    COMPILER="g++"
    HEADER_SEARCH_FLAG="-I/usr/include"
    STANDARD_LIBRARY="-stdlib=libstdc++"
    ;;
  
    cygwin*)
    OS="CYGWIN"
    COMPILER="g++"
    ;;
    
    msys*)  
    OS="MSYS"
    COMPILER="g++"
    ;;
    
  	*)        
  	OS="unsupported";;
esac

if [ $OS == "unsupported" ]
then
  echo "Unsupported OS: "$OSTYPE
  exit 1
fi

echo
echo "Building LST for" $OS "with" $COMPILER

rm -rf $BUILD_DIRECTORY/*
mkdir -p $BUILD_DIRECTORY
pushd $BUILD_DIRECTORY > /dev/null

#compile object files
$COMPILER -c ../$SOURCE_DIRECTORY/*.cpp  \
$LANGUAGE_STANDARD $STANDARD_LIBRARY \
$HEADER_SEARCH_FLAG \
$OPTIMIZATION $WARNING_FLAGS

#make static library from object files
ar rcs $LIBRARY_NAME *.o
rm *.o

#copy headers into include directory
mkdir -p include/
mkdir -p include/LST/
cp ../$SOURCE_DIRECTORY/*.h include/LST/

#if file exists
if [ -f $FILE ];
then
    echo
    echo "$LIBRARY_NAME built in $BUILD_DIRECTORY/"
    echo
else
    echo
    echo "$LIBRARY_NAME failed to build."
    echo
fi

popd > /dev/null
