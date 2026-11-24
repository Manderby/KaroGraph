cmake_minimum_required(VERSION 3.13)
project(KaroGraph)



# ######### define target ################

set(TARGET_NAME KaroGraph)

set(BUNDLE_IDENTIFIER_PREFIX "ch.manderim.")
set(BUNDLE_IDENTIFIER_MAC "hueslipapier")

set(VERSION_STRING 2.2.0)
set(BUILD_NUMBER_STRING 2.2.0)

if(MSVC)
  add_executable(${TARGET_NAME} WIN32 src/Application/main.c)
elseif(APPLE)
  add_executable(${TARGET_NAME})
endif()



# ######### compiler settings ################

set_target_properties(${TARGET_NAME} PROPERTIES LINKER_LANGUAGE CXX)

set(CMAKE_CXX_STANDARD 99)
set(CMAKE_CXX_STANDARD_REQUIRED True)



# ######### Define package settings ################

if(MSVC)
  add_definitions(-DNA_USE_WINDOWS_COMMON_CONTROLS_6=1)
  
  # Multi processor compilation
  target_compile_options(${TARGET_NAME} PRIVATE /MP)
  # Unicode. Theoretically, needs _MBCS to be undefined, but cmake does that.
  add_definitions(-D_UNICODE)

  # working directory
  set_property(TARGET ${TARGET_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY $(OutDir))

  set(OUTPUT_DIRECTORY $(OutDir))

else()

  set(OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$(CONFIGURATION)/${TARGET_NAME}.app/Contents/Resources/)

endif()

#message("varname: ${OUTPUT_DIRECTORY}") 

# ######### Copying resources ################

add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy
      ${CMAKE_CURRENT_SOURCE_DIR}/res/KaroGraphChangelog.txt
      \"${OUTPUT_DIRECTORY}KaroGraphChangelog.txt\"
)

if(MSVC)
  add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/win/icon.png
        \"${OUTPUT_DIRECTORY}icon.png\"
  )

elseif(APPLE)
  add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/Document.icns
        \"${OUTPUT_DIRECTORY}Document.icns\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/KaroGraph.icns
        \"${OUTPUT_DIRECTORY}KaroGraph.icns\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/da.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}da.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/de.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}de.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/en.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}en.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/es.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}es.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/fr.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}fr.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/hi.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}hi.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/jp.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}jp.lproj/InfoPlist.strings\"
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/res/mac/zh.lproj/InfoPlist.strings
        \"${OUTPUT_DIRECTORY}zh.lproj/InfoPlist.strings\"
  )



  # Karo Graph has an old id used in the app store
  set(BUNDLE_IDENTIFIER "${BUNDLE_IDENTIFIER_PREFIX}${BUNDLE_IDENTIFIER_MAC}")

  set_target_properties(${TARGET_NAME} PROPERTIES
      MACOSX_BUNDLE YES
      MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/res/mac/Info.plist"
      XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER ${BUNDLE_IDENTIFIER}
#      MACOSX_BUNDLE_BUNDLE_NAME $(PRODUCT_NAME)
#      MACOSX_BUNDLE_GUI_IDENTIFIER ${BUNDLE_IDENTIFIER}
#      MACOSX_BUNDLE_COPYRIGHT "Tobias Stamm"
    # Uncomment the following lines when you are planning to archive and upload.
    # Beware: The debug build will not have the proper resource folder copied
    # but the archive will contain it.
    # Line 1. has been proven to be obsolete but is left here for information
    # purposes.
    # 1. XCODE_ATTRIBUTE_CONFIGURATION_BUILD_DIR "$(inherited)"
    #ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/out/library
    #XCODE_ATTRIBUTE_INSTALL_PATH "$(LOCAL_APPS_DIR)"
    #XCODE_ATTRIBUTE_SKIP_INSTALL "No"
  )

#  set_target_properties(${TARGET_NAME} PROPERTIES
#    MACOSX_BUNDLE YES
#    MACOSX_BUNDLE_BUNDLE_NAME $(PRODUCT_NAME)
#    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER ${BUNDLE_IDENTIFIER}
#    MACOSX_BUNDLE_GUI_IDENTIFIER ${BUNDLE_IDENTIFIER}
#    MACOSX_BUNDLE_SHORT_VERSION_STRING ${VERSION_STRING}
#    MACOSX_BUNDLE_BUNDLE_VERSION ${BUILD_NUMBER_STRING}
#    MACOSX_BUNDLE_ICON_FILE "KaroGraph.icns"
#    XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY ""
#    XCODE_ATTRIBUTE_INSTALL_PATH "$(LOCAL_APPS_DIR)"
#    XCODE_ATTRIBUTE_DEBUG_INFORMATION_FORMAT "dwarf-with-dsym"
#    XCODE_ATTRIBUTE_GCC_GENERATE_DEBUGGING_SYMBOLS "YES"
#    XCODE_ATTRIBUTE_DEPLOYMENT_POSTPROCESSING "YES"
#    XCODE_ATTRIBUTE_SKIP_INSTALL "NO"
#    
#    # Uncomment the following line when you are planning to archive and upload.
#    # Beware: The debug build will not have the proper resource folder copied
#    # but the archive will contain it.
#     XCODE_ATTRIBUTE_CONFIGURATION_BUILD_DIR "$(inherited)"
#  )
  
endif()



# ######### Sources ################

set(resourceFiles
  res/KaroGraphChangelog.txt
  res/KaroGraphStrings_dan.h
  res/KaroGraphStrings_deu.h
  res/KaroGraphStrings_eng.h
  res/KaroGraphStrings_fra.h
  res/KaroGraphStrings_hin.h
  res/KaroGraphStrings_jpn.h
  res/KaroGraphStrings_spa.h
  res/KaroGraphStrings_zho.h
  res/todoKaroGraph.txt
)

set(macResourceFiles
  res/mac/Document.icns
  res/mac/KaroGraph.icns
  res/mac/Info.plist
)

set(winResourceFiles
  res/win/icon.png
)

include(src/Application/CMakeSrcList.txt)
include(src/Business/CMakeSrcList.txt)
include(src/Data/CMakeSrcList.txt)
include(src/Presentation/CMakeSrcList.txt)

# ######### Group sources in project browser ################

source_group("res" FILES ${resourceFiles})
target_sources(${TARGET_NAME} PRIVATE ${resourceFiles})

source_group("res/mac" FILES ${macResourceFiles})
target_sources(${TARGET_NAME} PRIVATE ${macResourceFiles})

source_group("res/win" FILES ${winResourceFiles})
target_sources(${TARGET_NAME} PRIVATE ${winResourceFiles})



# ######### Macro definitions ################

add_definitions(-DKG_VERSION_STRING=\"${VERSION_STRING}\")
add_definitions(-DKG_BUILD_NUMBER_STRING=\"${BUILD_NUMBER_STRING}\")



# ######### Linking to NALib ################

# Define GUI and OpenGL to be in use and hide the CMake GUI options.
add_definitions(-DNA_COMPILE_GUI=1)
add_definitions(-DNA_COMPILE_OPENGL=1)
set(COMPILE_NALIB_GUI 1 CACHE INTERNAL "GUI required")
set(COMPILE_NALIB_OPENGL 1 CACHE INTERNAL "OpenGL required")

if(APPLE)
  add_definitions(-DNA_COMPILE_METAL=1)
  set(COMPILE_NALIB_METAL 1 CACHE INTERNAL "Metal required")
endif()

set(NALIB_DIR "../../lib/NALib/code/NALib")
target_include_directories(${TARGET_NAME} PRIVATE ${NALIB_DIR}/src)
add_subdirectory(${NALIB_DIR} NALib)
target_link_libraries(${TARGET_NAME} PRIVATE NALib)



# ######### Linking to other libraries ################

find_package(OpenGL REQUIRED)
target_link_libraries(${TARGET_NAME} PRIVATE ${OPENGL_gl_LIBRARY})

if(MSVC)
  target_link_libraries(${TARGET_NAME} PRIVATE ComCtl32.lib)
else()
  FIND_LIBRARY(CARBON_FRAMEWORK Carbon)
  FIND_LIBRARY(COCOA_FRAMEWORK Cocoa)
  FIND_LIBRARY(QUARTZ_FRAMEWORK Quartz)
  FIND_LIBRARY(METAL_FRAMEWORK Metal)
  FIND_LIBRARY(UTYPE_FRAMEWORK UniformTypeIdentifiers)
  target_link_libraries(${TARGET_NAME} PRIVATE ${CARBON_FRAMEWORK})
  target_link_libraries(${TARGET_NAME} PRIVATE ${COCOA_FRAMEWORK})
  target_link_libraries(${TARGET_NAME} PRIVATE ${QUARTZ_FRAMEWORK})
  target_link_libraries(${TARGET_NAME} PRIVATE ${METAL_FRAMEWORK})
  target_link_libraries(${TARGET_NAME} PRIVATE ${UTYPE_FRAMEWORK})  
endif()



# this hack removes the xxx-CMakeForceLinker.cxx dummy file
set_target_properties(${TARGET_NAME} PROPERTIES LINKER_LANGUAGE C)



# Copyright Tobias Stamm
#
# Permission is hereby granted, free of charge, to any person obtaining a
# copy of this software and associated documentation files (the “Software”),
# to deal in the Software without restriction, including without limitation
# the rights to use, copy, modify, merge, publish, distribute, sublicense,
# and/or sell copies of the Software, and to permit persons to whom the
# Software is furnished to do so, subject to the following conditions:
# 
# The above copyright notice and this permission notice shall be included
# in all copies or substantial portions of the Software.
# 
# THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS
# OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
# THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
# FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
# DEALINGS IN THE SOFTWARE.
