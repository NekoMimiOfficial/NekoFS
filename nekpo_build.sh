#!/bin/bash

VERSION="1.0.0"

mkdir -p build
mkdir -p ./build/nekofs_${VERSION}_amd64/usr/bin/
mkdir -p ./build/nekofs_${VERSION}_amd64/DEBIAN/
rm -rf ./build/nekofs_${VERSION}_amd64/usr/bin/*

cmake -L .
make -j4
mv NekoFS nekofs

cp -r ./debian/* ./build/nekofs_${VERSION}_amd64/DEBIAN/
cp ./nekofs ./build/nekofs_${VERSION}_amd64/usr/bin/

dpkg-deb --build ./build/nekofs_${VERSION}_amd64
