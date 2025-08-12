#!/usr/bin/env bash

PREFIX=build

mkdir $PREFIX/iso
mkdir $PREFIX/iso/boot
mkdir $PREFIX/iso/boot/grub

cp $PREFIX/kernel_img.bin $PREFIX/iso/boot
cp grub.cfg $PREFIX/iso/boot/grub

grub-mkrescue -o $PREFIX/os.iso $PREFIX/iso

