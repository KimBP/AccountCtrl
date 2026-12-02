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
    Source/PostView.cpp
    Source/RenameAccountDialog.cpp
    Source/TransactionView.cpp
    Source/UnboundGroup.cpp)

target_link_libraries(AccountCtrl PRIVATE juce yaml-cpp)

# The app reads res/.accCtrl.res and data.yml relative to the current working
# directory, so `cmake --build build --target run` starts it from the
# repository root.
add_custom_target(run
    COMMAND AccountCtrl
    DEPENDS AccountCtrl
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    USES_TERMINAL
    COMMENT "Running AccountCtrl in ${PROJECT_SOURCE_DIR}")
