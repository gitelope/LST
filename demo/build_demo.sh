#!/bin/bash

executable="demo"
demoFile="demo.cpp"

LST_libraryPath="../build"
LST_headerPath="../build/include/LST"
linkerFlags="-lportaudio -lsndfile -lLST"

languageStandard="c++11"
optimization="-O3"
warningFlags="-Wall -Wsign-compare"

extraFlags=""

#platform-specific flags
case "$OSTYPE" in

    darwin*) 
    OS="OSX"
    compiler="clang++"
    externalLibraryPath="/usr/local/lib"
    externalIncludePath="/usr/local"
    extraFlags="-stdlib=libc++"
    ;;
    
    linux*)   
    OS="LINUX"
    compiler="g++"
    externalLibraryPath="/usr/lib"
    externalIncludePath="/usr/include"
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
echo "Building $executable for $OS with $compiler"

includeFlags="-I$externalIncludePath -I$LST_headerPath"
libraryFlags="-L$externalLibraryPath -L$LST_libraryPath"

#compile demo
$compiler $demoFile \
-std=$languageStandard \
$includeFlags $libraryFlags $linkerFlags \
$optimization $warningFlags $extraFlags \
-o $executable

echo
