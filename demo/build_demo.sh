#!/bin/bash

EXECUTABLE="demo"
DEMO_FILE="demo.cpp"

LST_LIBRARY_PATH="../build"
LST_HEADER_PATH="../build/include/LST"
LINKER_FLAGS="-lportaudio -lsndfile -lLST"

LANGUAGE_STANDARD="c++11"
OPTIMIZATION="-O3"
WARNING_FLAGS="-Wall -Wsign-compare"

EXTRA_FLAGS=""

#platform-specific flags
case "$OSTYPE" in

    darwin*) 
    OS="OSX"
    COMPILER="clang++"
    EXTERNAL_LIBRARY_PATH="/usr/local/lib"
    EXTERNAL_INCLUDE_PATH="/usr/local"
    EXTRA_FLAGS="-stdlib=libc++"
    ;;
    
    linux*)   
    OS="LINUX"
    COMPILER="g++"
    EXTERNAL_LIBRARY_PATH="/usr/lib"
    EXTERNAL_INCLUDE_PATH="/usr"
    ;;
  
    #cygwin*)
    #OS="CYGWIN";;
    #msys*)  
    #OS="MSYS";;
    
    *)        
    OS="unsupported";;

esac

if [ $OS == "unsupported" ]; then
  echo "Unsupported OS: $OSTYPE"
  exit 1
fi

echo
echo "Building $EXECUTABLE for $OS with $COMPILER"

INCLUDE_FLAGS="-I$EXTERNAL_INCLUDE_PATH -I$LST_HEADER_PATH"
LIBRARY_FLAGS="-L$EXTERNAL_LIBRARY_PATH -L$LST_LIBRARY_PATH"

#compile demo
$COMPILER $DEMO_FILE \
-std=$LANGUAGE_STANDARD \
$INCLUDE_FLAGS $LIBRARY_FLAGS $LINKER_FLAGS \
$OPTIMIZATION $WARNING_FLAGS $EXTRA_FLAGS \
-o $EXECUTABLE

echo
