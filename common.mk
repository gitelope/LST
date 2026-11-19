
NAME := LST

CXX := clang++

CXX_STANDARD := -std=c++20
STDLIB := -stdlib=libc++ #LLVM/clang C++ standard library implementation.
WARNINGS := -Wall -Wextra -Wsign-compare -Wimplicit-int-conversion \
            -Wimplicit-int-float-conversion -Wshadow-all -Wreorder -Wpedantic -Wnarrowing \
            -Wconversion -Wcast-align -Wcast-qual -Wold-style-cast \
            -Wunused-but-set-variable -Wunused-but-set-parameter -Wredundant-decls \
            -Wzero-as-null-pointer-constant -Wuninitialized -Wunreachable-code -Wundef \
            -Wmissing-field-initializers -Wtype-limits -Wsign-promo -Wnon-virtual-dtor \
            -Wdouble-promotion -Wformat-nonliteral -Wredundant-move -Wdocumentation \
            -Wmissing-braces -Wcomma -Wrange-loop-analysis -Wconditional-uninitialized \
            -Wswitch-enum -Wcovered-switch-default -Wdeprecated

# -MMD, --write-user-dependencies:
# "Write a depfile containing user headers"
CXXFLAGS := $(CXX_STANDARD) $(STDLIB) $(WARNINGS) -MMD -MP

OPT_DEBUG := -O0
OPT_RELEASE := -O3

SOURCE_DIR := source
EXAMPLE_DIR := examples
TEST_DIR := tests

BUILD_DIR := build/make

# static library
LIB_DIR := $(BUILD_DIR)/lib

LIB_DEBUG_SUFFIX := _Debug

LIB_NAME := lib$(NAME).a
LIB_NAME_DEBUG := lib$(NAME)$(LIB_DEBUG_SUFFIX).a

LIB_TARGET := $(LIB_DIR)/$(LIB_NAME)
LIB_TARGET_DEBUG := $(LIB_DIR)/$(LIB_NAME_DEBUG)

INCLUDE_DIR := include

LDLIB_THIS := -l$(NAME)
LDLIB_THIS_DEBUG := $(LDLIB_THIS)$(LIB_DEBUG_SUFFIX)

LDLIB_PORTAUDIO := -lportaudio

PORTAUDIO_LIB_PATH := /opt/local/lib
PORTAUDIO_HEADER_PATH := /opt/local/include
# Assuming Macports default install location

WAVPLUSPLUS_HEADER_PATH := build/xcode-dependencies/include
# header-only library
