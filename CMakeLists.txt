cmake_minimum_required(VERSION 3.19)

project(AccountCtrl LANGUAGES C CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "AccountCtrl currently only builds on Linux")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

# JUCE 3.0.8 and yaml-cpp 0.2.5 predate C++17 (yaml-cpp uses std::auto_ptr).
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

# Debug builds get JUCE_DEBUG (assertions, leak detector) automatically, because
# JUCE enables it whenever NDEBUG is not defined.

include(cmake/JUCE.cmake)

# --- yaml-cpp 0.2.5 (vendored) -------------------------------------------------
file(GLOB YAML_CPP_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/yaml-cpp-0.2.5/src/*.cpp")
add_library(yaml-cpp STATIC ${YAML_CPP_SOURCES})
# SYSTEM: don't report warnings from yaml-cpp's headers in the app's code.
target_include_directories(yaml-cpp SYSTEM
    PUBLIC  "${PROJECT_SOURCE_DIR}/yaml-cpp-0.2.5/include")
target_include_directories(yaml-cpp
    PRIVATE "${PROJECT_SOURCE_DIR}/yaml-cpp-0.2.5/src")
target_compile_options(yaml-cpp PRIVATE -w)

# --- The application -----------------------------------------------------------
add_executable(AccountCtrl
    Source/Account.cpp
    Source/AccountOverview.cpp
    Source/AccountView.cpp
    Source/AddAccountDialog.cpp
    Source/ApplyBudgetDialog.cpp
    Source/Budget.cpp
    Source/DataBase.cpp
    Source/DateComp.cpp
    Source/dateObj.cpp
    Source/DeleteAccountDialog.cpp
    Source/Main.cpp
    Source/MainComponent.cpp
    Source/MainWindow.cpp
    Source/MoveMoneyDialog.cpp
    Source/NewPostCom.cpp
    Source/NewPostDialog.cpp
    Source/Options.cpp
    Source/Post.cpp
    Source/PostSection.cpp
    Source/PostView.cpp
    Source/RenameAccountDialog.cpp
    Source/TransactionView.cpp
    Source/UnboundGroup.cpp)

target_link_libraries(AccountCtrl PRIVATE juce yaml-cpp)

# The version shown in the app comes from git (see cmake/GitVersion.cmake).
# Checked on every build, so a new tag or uncommitted changes show up at once.
set(ACCOUNTCTRL_VERSION_HEADER "${PROJECT_BINARY_DIR}/generated/AccountCtrlVersion.h")
add_custom_target(accountctrl_version
    COMMAND "${CMAKE_COMMAND}"
            -DSOURCE_DIR=${PROJECT_SOURCE_DIR}
            -DOUTPUT=${ACCOUNTCTRL_VERSION_HEADER}
            -P "${PROJECT_SOURCE_DIR}/cmake/GitVersion.cmake"
    BYPRODUCTS "${ACCOUNTCTRL_VERSION_HEADER}"
    COMMENT "Reading the AccountCtrl version from git")
add_dependencies(AccountCtrl accountctrl_version)
target_include_directories(AccountCtrl PRIVATE "${PROJECT_BINARY_DIR}/generated")

# `cmake --build build --target run` builds and starts the app from the
# repository root with the data file below (passed as --data, so the DataFile
# in the user's settings is not used). Set it to an empty string to use the
# DataFile from the settings instead.
set(ACCOUNTCTRL_RUN_DATA "${PROJECT_SOURCE_DIR}/data.yml" CACHE STRING
    "Data file the run target starts AccountCtrl with (empty: use the settings' DataFile)")

if(ACCOUNTCTRL_RUN_DATA)
    set(_run_args --data "${ACCOUNTCTRL_RUN_DATA}")
    set(_run_comment "Running AccountCtrl with ${ACCOUNTCTRL_RUN_DATA}")
else()
    set(_run_args)
    set(_run_comment "Running AccountCtrl with the DataFile from its settings")
endif()

add_custom_target(run
    COMMAND AccountCtrl ${_run_args}
    DEPENDS AccountCtrl
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    USES_TERMINAL
    COMMENT "${_run_comment}")
