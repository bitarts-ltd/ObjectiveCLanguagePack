# The Objective-C pack in C, built with AemberLanguageKit's C/pack.mk,
# which has the targets (all, all-platforms, pack, pack-macos, data,
# check, clean). AemberLanguageKit is expected beside this repository;
# make SDK=path/to/AemberLanguageKit/C to use another copy.

SDK ?= ../../AemberLanguageKit/C
NAME = objective-c
VERSION = 1.0.0
DISPLAY_NAME = Objective-C
SUMMARY = Objective-C files, with clangd from the C Family pack
LANGUAGES = objc
PACK_SOURCES = objc_pack.c
GRAMMAR_SOURCES = ../Grammar/src/parser.c

include $(SDK)/pack.mk
