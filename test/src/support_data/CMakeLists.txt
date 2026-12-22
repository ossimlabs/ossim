# $Id: CMakeLists.txt 23496 2015-08-28 15:26:18Z okramer $

OSSIM_SETUP_APPLICATION(ossim-aux-dot-xml-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-aux-dot-xml-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-envi-hdr-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-envi-hdr-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-fgdc-txt-doc-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-fgdc-txt-doc-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-quickbird-metadata-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-quickbird-metadata-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-srtm-support-data-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-srtm-support-data-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-tiff-info-geotag-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-tiff-info-geotag-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-tiff-info-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-tiff-info-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-wavelength-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-wavelength-test.cpp)

OSSIM_SETUP_APPLICATION(ossim-nitf-generic-tag-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-generic-tag-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-nitf-bandsb-mask-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-bandsb-mask-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-nitf-comnta-tag-testINSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-comnta-tag-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-nitf-ichipb-tag-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-ichipb-tag-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-nitf-irepband-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-irepband-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-nitf-glas-des-defaults-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-glas-des-defaults-test.cpp)
OSSIM_SETUP_APPLICATION(ossim-nitf-header-conformance-test INSTALL COMMAND_LINE COMPONENT_NAME ossim SOURCE_FILES ossim-nitf-header-conformance-test.cpp)
