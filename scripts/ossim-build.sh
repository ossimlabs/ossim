#!/bin/bash

pushd $(dirname ${BASH_SOURCE[0]}) > /dev/null
OSSIMCI_SCRIPT_DIR=`pwd -P`
popd >/dev/null
# The repository directory is not necessarily named "ossim" (a release tarball
# unpacks to "ossim-<version>"), so resolve it from this script's location.
OSSIM_SOURCE_ROOT=$( cd "$OSSIMCI_SCRIPT_DIR/.." && pwd -P )

source $OSSIMCI_SCRIPT_DIR/ossim-env.sh

if [ "$BUILD_OMS" == "ON" ] ; then
   pushd $OSSIM_DEV_HOME/ossim-oms/joms/build_scripts/linux
   ./setup.sh
   if [ $? -ne 0 ]; then
     echo; echo "ERROR: Build SETUP for OSSIM."
     exit 1
   fi
   popd
fi

if [ -d $OSSIM_SOURCE_ROOT/scripts ] ; then
   pushd $OSSIM_SOURCE_ROOT/scripts
   ./build.sh
   if [ $? -ne 0 ]; then
     echo; echo "ERROR: Build failed for OSSIM."
     exit 1
   fi
   popd
else
   echo "ERROR: OSSIM module not found.  We at least need ossim module to build the baseline"
   exit 1
fi

if [ "$BUILD_OMS" == "ON" ] ; then
   echo; echo "### BUILD_OMS = $BUILD_OMS ###"; echo
   pushd $OSSIM_DEV_HOME/ossim-oms/joms/build_scripts/linux
   ./build.sh
      if [ $? -ne 0 ]; then
        echo; echo "ERROR: Build failed for JOMS."
        exit 1
      fi
   popd
fi
