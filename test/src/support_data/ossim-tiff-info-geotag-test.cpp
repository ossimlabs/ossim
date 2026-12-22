//----------------------------------------------------------------------------
//
// License:  MIT
//
// See LICENSE.txt file in the top level directory for more details.
//
// Description: Test of ossimTiffInfo::isGeoTagValueUsable.
//
// The three GeoTIFF tags are read as shorts, doubles and chars.  This checks
// that a tag is only accepted when the data type it declares has that width,
// and that an implausibly long key directory is refused.  It needs no input
// file.
//
//----------------------------------------------------------------------------

#include <ossim/base/ossimConstants.h>
#include <ossim/base/ossimTiffConstants.h>
#include <ossim/init/ossimInit.h>
#include <ossim/support_data/ossimTiffInfo.h>

#include <iostream>

namespace
{
   int failures = 0;

   void check(bool result, bool expected, const char* description)
   {
      if (result == expected)
      {
         std::cout << "PASSED: " << description << "\n";
      }
      else
      {
         std::cout << "FAILED: " << description << "\n";
         ++failures;
      }
   }
}

int main(int argc, char* argv[])
{
   ossimInit::instance()->initialize(argc, argv);

   const ossimTiffInfo info;

   // Big tiff only types, not in ossimTiffConstants.h.
   const ossim_uint16 TIFF_LONG8 = 16;
   const ossim_uint16 UNKNOWN_TYPE = 65535;

   const ossim_uint16 KEYS    = ossim::GEO_KEY_DIRECTORY_TAG;
   const ossim_uint16 DOUBLES = ossim::GEO_DOUBLE_PARAMS_TAG;
   const ossim_uint16 ASCII   = ossim::GEO_ASCII_PARAMS_TAG;

   // Longest key directory: four shorts per key, 65536 keys.
   const ossim_uint64 MAX_KEY_SHORTS = 4 * 65536;

   std::cout << "--- GeoKeyDirectory (34735), read as shorts ---\n";
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SHORT, 32), true,
         "SHORT is accepted");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SSHORT, 32), true,
         "SSHORT, the same width, is accepted");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_BYTE, 32), false,
         "BYTE, narrower than a short, is refused");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_ASCII, 32), false,
         "ASCII, narrower than a short, is refused");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_LONG, 32), false,
         "LONG, wider than a short, is refused");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_DOUBLE, 32), false,
         "DOUBLE, wider than a short, is refused");
   check(info.isGeoTagValueUsable(KEYS, UNKNOWN_TYPE, 32), false,
         "an unknown type is refused");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SHORT, 0), true,
         "an empty directory is accepted");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SHORT, MAX_KEY_SHORTS), true,
         "the longest possible directory is accepted");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SHORT, MAX_KEY_SHORTS + 1), false,
         "one short more than the longest directory is refused");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SHORT, 0x80000000ULL), false,
         "a count of 2^31 is refused");
   check(info.isGeoTagValueUsable(KEYS, ossim::TIFF_SHORT, 0xffffffffffffffffULL), false,
         "the largest 64 bit count is refused");

   std::cout << "\n--- GeoDoubleParams (34736), read as doubles ---\n";
   check(info.isGeoTagValueUsable(DOUBLES, ossim::TIFF_DOUBLE, 6), true,
         "DOUBLE is accepted");
   check(info.isGeoTagValueUsable(DOUBLES, TIFF_LONG8, 6), true,
         "LONG8, the same width, is accepted");
   check(info.isGeoTagValueUsable(DOUBLES, ossim::TIFF_FLOAT, 6), false,
         "FLOAT, narrower than a double, is refused");
   check(info.isGeoTagValueUsable(DOUBLES, ossim::TIFF_BYTE, 6), false,
         "BYTE, narrower than a double, is refused");
   check(info.isGeoTagValueUsable(DOUBLES, ossim::TIFF_SHORT, 6), false,
         "SHORT, narrower than a double, is refused");
   check(info.isGeoTagValueUsable(DOUBLES, UNKNOWN_TYPE, 6), false,
         "an unknown type is refused");

   std::cout << "\n--- GeoAsciiParams (34737), read as chars ---\n";
   check(info.isGeoTagValueUsable(ASCII, ossim::TIFF_ASCII, 40), true,
         "ASCII is accepted");
   check(info.isGeoTagValueUsable(ASCII, ossim::TIFF_BYTE, 40), true,
         "BYTE, the same width, is accepted");
   check(info.isGeoTagValueUsable(ASCII, ossim::TIFF_UNDEFINED, 40), true,
         "UNDEFINED, the same width, is accepted");
   check(info.isGeoTagValueUsable(ASCII, ossim::TIFF_SHORT, 40), false,
         "SHORT, wider than a char, is refused");
   check(info.isGeoTagValueUsable(ASCII, ossim::TIFF_DOUBLE, 40), false,
         "DOUBLE, wider than a char, is refused");
   check(info.isGeoTagValueUsable(ASCII, UNKNOWN_TYPE, 40), false,
         "an unknown type is refused");

   std::cout << "\n--- other tags ---\n";
   check(info.isGeoTagValueUsable(ossim::TIFFTAG_IMAGEWIDTH, ossim::TIFF_SHORT, 1), false,
         "a tag that is not a GeoTIFF tag is refused");

   if (failures == 0)
   {
      std::cout << "\nAll tests PASSED\n";
      return 0;
   }

   std::cout << "\n" << failures << " test(s) FAILED\n";
   return 1;
}
