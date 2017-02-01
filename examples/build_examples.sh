#!/bin/bash

executable="examples"
source="examples.cpp"

LST_libraryPath="../build"
LST_headerPath="../build/include/LST"
linkerFlags="-lLST -lportaudio -lsndfile"

languageStandard="c++11"
optimization="-O3"
warningFlags="-Wall -Wsign-compare"

extraFlags=""

#platform-specific flags
case "$OSTYPE" in

    darwin*) 
    OS="OS X"
    compiler="clang++"
    externalLibraryPath="/usr/local/lib"
    extraFlags="-stdlib=libc++"
    ;;
    
    linux*)   
    OS="Linux"
    compiler="g++"
    externalLibraryPath="/usr/lib"
    ;;
  
    #cygwin*)
    #OS="CYGWIN";;
    #msys*)  
    #OS="MSYS";;
    
    *)        
    OS="unsupported";;

esac

if [ "$OS" == "unsupported" ]; then
  echo "Unsupported OS: $OSTYPE"
  exit 1
fi

echo
echo "Building $executable for $OS with $compiler"

includeFlags="-I$LST_headerPath"
libraryFlags="-L$externalLibraryPath -L$LST_libraryPath"

#compile demo
$compiler $source \
-std=$languageStandard \
$includeFlags $libraryFlags $linkerFlags \
$optimization $warningFlags $extraFlags \
-o $executable

echo
