#!/bin/bash

LIBRARY_NAME=libLST.a
BUILD_DIRECTORY=build/
SOURCE_DIRECTORY=source/

#detect platform
case "$OSTYPE" in
  	darwin*) 
  	OS='OSX'
  	COMPILER='clang++';;
  	
  	linux*)   
	OS='LINUX'
	COMPILER='g++';;
	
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
$COMPILER ../$SOURCE_DIRECTORY/*.cpp -std=c++11 -stdlib=libc++ -O3 -Wall -c \
-I/usr/local/include/

#make static library
ar rcs $LIBRARY_NAME *.o
rm *.o

#copy headers into include directory
mkdir -p include/
mkdir -p include/LST/
cp ../$SOURCE_DIRECTORY/*.h include/LST/

echo "$LIBRARY_NAME built in $BUILD_DIRECTORY."
echo

popd > /dev/null
