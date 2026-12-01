#!/usr/bin/env sh

CC=clang CC_LD=lld CXX=clang++ meson setup buildrelease --buildtype=release --reconfigure
cd buildrelease

meson compile
./aoc $@

cd ..