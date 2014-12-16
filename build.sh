#!/bin/bash

LIBRARY_NAME="libLST.a"
BUILD_DIRECTORY="build"
SOURCE_DIRECTORY="source/"
LANGUAGE_STANDARD='-std=c++11'
OPTIMIZATION='-O3'
WARNING_FLAGS='-Wall -Wsign-compare'
COMMON_COMPILER_FLAGS="-c $LANGUAGE_STANDARD $OPTIMIZATION $WARNING_FLAGS"
#detect platform
case "$OSTYPE" in
    
    darwin*) 
    OS='OSX'
    COMPILER='clang++'
    HEADER_SEARCH_FLAG='-I/usr/local/include/'
    COMPILER_FLAGS="$COMMON_COMPILER_FLAGS $HEADER_SEARCH_FLAG"
    COMPILER_FLAGS+=" -stdlib=libc++"
    ;;
    
    linux*)   
    OS='LINUX'
    COMPILER='g++'
    HEADER_SEARCH_FLAG='-I/usr/include/'
    COMPILER_FLAGS="$COMMON_COMPILER_FLAGS $HEADER_SEARCH_FLAG"
    ;;
  
    cygwin*)
    OS='CYGWIN'
    COMPILER='g++';;
    
    msys*)  
    OS='MSYS'
    COMPILER='g++';;
    
  *)        
  OS='unsupported';;
esac

if [ $OS == 'unsupported' ]
then
  echo 'Unsupported OS: '$OSTYPE
  exit 1
fi

echo
echo 'Building LST for' $OS 'with' $COMPILER
echo

rm -rf $BUILD_DIRECTORY/*
mkdir -p $BUILD_DIRECTORY
pushd $BUILD_DIRECTORY > /dev/null

#compile object files
#echo "COMPILER_FLAGS=\"$COMPILER_FLAGS\""
$COMPILER ../$SOURCE_DIRECTORY/*.cpp $COMPILER_FLAGS

#make static library
ar rcs $LIBRARY_NAME *.o
rm *.o

#copy headers into include directory
mkdir -p include/
mkdir -p include/LST/
cp ../$SOURCE_DIRECTORY/*.h include/LST/

if [ -f $FILE ];
then
    echo "$LIBRARY_NAME built in $BUILD_DIRECTORY."
    echo
else
    echo "$LIBRARY_NAME failed to build."
    echo
fi



popd > /dev/null
