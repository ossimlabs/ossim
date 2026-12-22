//----------------------------------------------------------------------------
//
// License:  MIT
//
// See LICENSE.txt file in the top level directory for more details.
//
// Description: libFuzzer harness for ossimTiffInfo.
//
// Each input is treated as the bytes of a tiff file and is run through both
// print paths, getNumberOfIfds, getTileInfo and getStripInfo.  Exceptions (for
// example std::bad_alloc) are swallowed so the run keeps going; memory errors
// are left for AddressSanitizer to report.
//
// See README.md in this directory for how to build and run it.
//
//----------------------------------------------------------------------------

#include <ossim/base/ossimConstants.h>
#include <ossim/base/ossimIoStream.h>
#include <ossim/support_data/ossimTiffInfo.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
   const std::string buffer(reinterpret_cast<const char*>(data), size);

   // The path used when a file is opened: open(stream) then print(out).
   try
   {
      ossimTiffInfo info;
      std::shared_ptr<ossim::istream> str =
         std::make_shared<std::istringstream>(buffer);
      std::ostringstream out;
      if (info.open(str, std::string("fuzz-input")))
      {
         info.print(out);
         info.getNumberOfIfds();

         std::vector<ossim_uint64> offsets;
         std::vector<ossim_uint64> byteCounts;
         for (ossim_uint32 ifd = 0; ifd < 2; ++ifd)
         {
            info.getTileInfo(ifd, offsets, byteCounts);
            info.getStripInfo(ifd, offsets, byteCounts);
         }
      }
   }
   catch (...)
   {
   }

   // The path used for an embedded tiff: print(inStr, outStr).
   try
   {
      ossimTiffInfo info;
      std::istringstream in(buffer);
      std::ostringstream out;
      info.print(in, out);
   }
   catch (...)
   {
   }

   return 0;
}
