#!/bin/bash

DEMO_FILE=demo.cpp
EXECUTABLE=demo

INCLUDE_FLAGS="-I/usr/local -I../build/include/LST"
LIBRARY_FLAGS="-L/usr/local/lib -L../build"
LINKER_FLAGS="-lportaudio -lsndfile -lLST"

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

if [ $OS == 'unsupported' ]; then
	echo 'Unsupported OS: '$OSTYPE
	exit 1
fi

echo
echo 'Building for' $OS 'with' $COMPILER
echo

#compile demo
$COMPILER $DEMO_FILE -std=c++11 -stdlib=libc++ -O3 -Wall \
$INCLUDE_FLAGS $LIBRARY_FLAGS $LINKER_FLAGS \
-o $EXECUTABLE
