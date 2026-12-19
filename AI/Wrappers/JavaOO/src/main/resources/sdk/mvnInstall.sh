#!/bin/sh

mvn install:install-file -DpomFile=@pomFile@ -Dfile=@file@ -Dsources=@sources@

