
NAME := LST

CXX := clang++

LANG := -std=c++23
STDLIB := -stdlib=libc++ #LLVM/clang C++ standard library implementation.
WARNINGS := -Wall -Wextra -Wsign-compare -Wimplicit-int-conversion -Wimplicit-int-float-conversion -Wshadow -Wreorder

# -MMD, --write-user-dependencies:
# "Write a depfile containing user headers"
CXXFLAGS := $(LANG) $(STDLIB) $(WARNINGS) -MMD -MP

OPT_DEBUG := -O0
OPT_RELEASE := -O3

SOURCE_DIR := source
EXAMPLE_DIR := examples
TEST_DIR := tests

# static library
LIB_DIR := lib

LIB_DEBUG_SUFFIX := _Debug

LIB_NAME := lib$(NAME).a
LIB_NAME_DEBUG := lib$(NAME)$(LIB_DEBUG_SUFFIX).a

LIB_TARGET := $(LIB_DIR)/$(LIB_NAME)
LIB_TARGET_DEBUG := $(LIB_DIR)/$(LIB_NAME_DEBUG)

INCLUDE_PARENT := include
# all library headers copied into this folder:
INCLUDE_DIR := $(INCLUDE_PARENT)/$(NAME)

LDLIB_THIS := -l$(NAME)
LDLIB_THIS_DEBUG := $(LDLIB_THIS)$(LIB_DEBUG_SUFFIX)

LDLIB_PORTAUDIO := -lportaudio

PORTAUDIO_LIB_PATH := /opt/local/lib
PORTAUDIO_HEADER_PATH := /opt/local/include
# Assuming Macports default install location

WAVPLUSPLUS_HEADER_PATH := wav-plus-plus/include
# header-only library
