#!/bin/sh

runcomm() {
	echo "$1"
	$1
}

CC="cc"
CFLAGS="-Wall -Wextra -Werror -Wno-error=unused-variable -pedantic -ansi -O3 -ggdb"
CLIBS="-lm"

rule() {
  CHANGED=false
  TARGET=$1
  DEPENDENCIES=$2
  COMMAND=$3
  for DEP in $DEPENDENCIES; do
    if [ $TARGET -o $DEP ]; then
	  CHANGED=true
	fi
  done

  if [ $CHANGED = true ]; then
    runcomm "$COMMAND"
  fi
}

rule "test.c" "acyacsl.h" \
  "$CC $CFLAGS -o test test.c $CLIBS"
