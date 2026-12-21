#---
# File: FindOSSIM.cmake
#
# Find OSSIM(Open Source Software Image Map) includes and libraries.
#
# This module defines:
#
#  OSSIM_INCLUDE_DIR, Where to find ossimVersion.h, etc.
#  OSSIM_LIBRARIES, Libraries to link against to use OSSIM.
#  OSSIM_FOUND,  True if found, false if one of the above are not found.
# also defined, but not for general use are
#  OSSIM_LIBRARY, where to find the OSSIM library.
#---

#---
# This module lives in <ossim source root>/cmake/CMakeModules.  The source root
# is not necessarily called "ossim" (a release tarball unpacks to
# "ossim-<version>"), so resolve the include directory relative to this file
# before falling back to the legacy ${OSSIM_DEV_HOME}/ossim location.  When the
# module is used from an install tree the relative directory does not exist and
# is skipped.
#---
get_filename_component(OSSIM_MODULE_SOURCE_INCLUDE_DIR
                       "${CMAKE_CURRENT_LIST_DIR}/../../include" ABSOLUTE)

# If building in the same CMake project, prefer the ossim target directly
if (TARGET ossim)
  # Use known include path from the dev tree if available
  if (EXISTS "${OSSIM_MODULE_SOURCE_INCLUDE_DIR}/ossim/base/ossimConstants.h")
    set(OSSIM_INCLUDE_DIR "${OSSIM_MODULE_SOURCE_INCLUDE_DIR}")
  elseif (DEFINED OSSIM_DEV_HOME)
    set(OSSIM_INCLUDE_DIR "${OSSIM_DEV_HOME}/ossim/include")
  elseif(DEFINED ENV{OSSIM_DEV_HOME})
    set(OSSIM_INCLUDE_DIR "$ENV{OSSIM_DEV_HOME}/ossim/include")
  endif()
  set(OSSIM_LIBRARY ossim)
  set(OSSIM_LIBRARIES ossim)
else()
  #---
  # Find include path:
  #---
  set(CMAKE_FIND_FRAMEWORK "LAST")
  find_path(OSSIM_INCLUDE_DIR ossim/ossimVersion.h ossimVersion.h
            PATHS
            ${OSSIM_MODULE_SOURCE_INCLUDE_DIR}
            $ENV{OSSIM_DEV_HOME}/ossim/include
            $ENV{OSSIM_INSTALL_PREFIX}/include )

  set(OSSIM_NAMES ${OSSIM_NAMES} ossim libossim)
  find_library(OSSIM_LIBRARY NAMES ${OSSIM_NAMES}
               PATHS
               $ENV{OSSIM_BUILD_DIR}/lib64
               $ENV{OSSIM_BUILD_DIR}/lib
               $ENV{OSSIM_INSTALL_PREFIX}/lib64
               $ENV{OSSIM_INSTALL_PREFIX}/lib)
  set(OSSIM_LIBRARIES ${OSSIM_LIBRARY})
endif()

#---
# This function sets OSSIM_FOUND if variables are valid.
#---
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args( ossim DEFAULT_MSG
                                   OSSIM_LIBRARY
                                   OSSIM_INCLUDE_DIR )

if(OSSIM_FOUND)
   set( OSSIM_INCLUDES  ${OSSIM_INCLUDE_DIR} )
else()
   if( NOT OSSIM_FIND_QUIETLY )
      message( WARNING "Could not find OSSIM" )
   endif()
endif()

if( NOT OSSIM_FIND_QUIETLY )
   message( STATUS "OSSIM_INCLUDE_DIR=${OSSIM_INCLUDE_DIR}" )
   message( STATUS "OSSIM_LIBRARY=${OSSIM_LIBRARY}" )
endif( NOT OSSIM_FIND_QUIETLY )

MARK_AS_ADVANCED(OSSIM_INCLUDES OSSIM_INCLUDE_DIR OSSIM_LIBRARY)
