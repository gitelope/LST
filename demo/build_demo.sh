#!/bin/bash

DEMO_FILE="demo.cpp"
EXECUTABLE="demo"
LST_LIBRARY_FLAG="-L../build"
LST_HEADER_FLAG="-I../build/include/LST"
OPTIMIZATION='-O3'
LANGUAGE_STANDARD='-std=c++11'
LINKER_FLAGS='-lportaudio -lsndfile -lLST'
WARNING_FLAGS='-Wall -Wsign-compare'

#platform-specific flags
case "$OSTYPE" in

    darwin*) 
    OS='OSX'
    COMPILER='clang++'
    LIBRARY_FLAGS="-L/usr/local/lib $LST_LIBRARY_FLAG"
    INCLUDE_FLAGS="-I/usr/local $LST_HEADER_FLAG"
    STANDARD_LIBRARY="-stdlib=libc++";;
    
    linux*)   
    OS='LINUX'
    COMPILER='g++'
    LIBRARY_FLAGS="-L/usr/lib $LST_LIBRARY_FLAG"
    INCLUDE_FLAGS="-I/usr $LST_HEADER_FLAG"
    STANDARD_LIBRARY="-stdlib=libstdc++";;
  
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
  echo "Unsupported OS: $OSTYPE"
  exit 1
fi

echo
echo "Building $EXECUTABLE for $OS with $COMPILER."
echo

#compile demo
$COMPILER $DEMO_FILE \
$LANGUAGE_STANDARD $STANDARD_LIBRARY \
$INCLUDE_FLAGS $LIBRARY_FLAGS $LINKER_FLAGS \
$OPTIMIZATION $WARNING_FLAGS \
-o $EXECUTABLE
