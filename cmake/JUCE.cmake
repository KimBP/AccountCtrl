# Provides the `juce` static library target, built from the JUCE modules this
# application uses.
#
# JUCE comes from a fork that carries AccountCtrl's fixes on top of JUCE 3.0.8.
# At configure time it is checked out into ACCOUNTCTRL_JUCE_DIR (default:
# <project root>/juce):
#   * if the folder doesn't exist, the fork is cloned into it with full history;
#   * if it exists, it is moved to the requested version (it must be a git
#     checkout, and it is never changed while it has uncommitted changes).
# As in Zephyr's west, the requested version is kept on the local branch
# `manifest-rev` and checked out as a detached HEAD.

# --- Which JUCE to use ----------------------------------------------------------
# The version can be a branch, a tag or a full 40-character commit id. A commit
# id gives reproducible builds (and needs no network once it is present); a
# branch is fetched again on every configure.
set(ACCOUNTCTRL_JUCE_DEFAULT_URL "https://github.com/KimBP/JUCE.git")
set(ACCOUNTCTRL_JUCE_DEFAULT_REF "d30cc6e127cf4d3b18c09f89f3cc3016f22e4b3b") # shift-tab-fix: JUCE 3.0.8 + fixes

# Override with -D...=; remove an override again with -U... (overrides are
# remembered in the build folder's cache).
if(NOT DEFINED ACCOUNTCTRL_JUCE_URL)
    set(ACCOUNTCTRL_JUCE_URL "${ACCOUNTCTRL_JUCE_DEFAULT_URL}")
endif()
if(NOT DEFINED ACCOUNTCTRL_JUCE_REF)
    set(ACCOUNTCTRL_JUCE_REF "${ACCOUNTCTRL_JUCE_DEFAULT_REF}")
endif()
if(NOT DEFINED ACCOUNTCTRL_JUCE_DIR)
    set(ACCOUNTCTRL_JUCE_DIR "${PROJECT_SOURCE_DIR}/juce")
endif()
get_filename_component(JUCE_DIR "${ACCOUNTCTRL_JUCE_DIR}" ABSOLUTE BASE_DIR "${PROJECT_SOURCE_DIR}")

find_package(Git REQUIRED)

# Runs git in JUCE_DIR. Stops with an error if it fails, unless RESULT is given.
function(_juce_git)
    cmake_parse_arguments(arg "" "OUTPUT;RESULT;ERROR" "ARGS" ${ARGN})
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" -C "${JUCE_DIR}" ${arg_ARGS}
        RESULT_VARIABLE result
        OUTPUT_VARIABLE output
        ERROR_VARIABLE  error
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_STRIP_TRAILING_WHITESPACE)
    if(arg_RESULT)
        set(${arg_RESULT} "${result}" PARENT_SCOPE)
    elseif(NOT result EQUAL 0)
        string(REPLACE ";" " " cmd "${arg_ARGS}")
        message(FATAL_ERROR "'git ${cmd}' failed in ${JUCE_DIR}:\n${error}")
    endif()
    if(arg_OUTPUT)
        set(${arg_OUTPUT} "${output}" PARENT_SCOPE)
    endif()
    if(arg_ERROR)
        set(${arg_ERROR} "${error}" PARENT_SCOPE)
    endif()
endfunction()

function(_accountctrl_checkout_juce)
    set(url "${ACCOUNTCTRL_JUCE_URL}")
    set(ref "${ACCOUNTCTRL_JUCE_REF}")

    # A full commit id? (CMake regexes have no {n} repetition, so check the length.)
    set(is_commit_id FALSE)
    string(LENGTH "${ref}" ref_length)
    if(ref MATCHES "^[0-9a-fA-F]+$")
        if(NOT ref_length EQUAL 40)
            message(FATAL_ERROR "JUCE: use the full 40-character commit id, not '${ref}'")
        endif()
        set(is_commit_id TRUE)
    endif()

    # 1. Make sure JUCE_DIR is a git repository of its own.
    if(NOT EXISTS "${JUCE_DIR}")
        message(STATUS "JUCE: creating ${JUCE_DIR}")
        file(MAKE_DIRECTORY "${JUCE_DIR}")
        _juce_git(ARGS init --quiet)
        _juce_git(ARGS remote add origin "${url}")
    elseif(NOT EXISTS "${JUCE_DIR}/.git")
        message(FATAL_ERROR
            "JUCE: ${JUCE_DIR} exists but is not a git checkout. "
            "Remove it to have it fetched again, or set ACCOUNTCTRL_JUCE_DIR.")
    endif()
    # Guard against ever running checkout in an enclosing repository.
    _juce_git(ARGS rev-parse --show-toplevel OUTPUT toplevel)
    file(REAL_PATH "${toplevel}" toplevel)
    file(REAL_PATH "${JUCE_DIR}" real_dir)
    if(NOT toplevel STREQUAL real_dir)
        message(FATAL_ERROR "JUCE: ${JUCE_DIR} is not the root of a git checkout")
    endif()

    # Nothing checked out yet (new folder, or an earlier attempt failed)?
    _juce_git(ARGS rev-parse --verify --quiet "HEAD^{commit}" RESULT r OUTPUT head)
    if(r EQUAL 0)
        set(fresh FALSE)
    else()
        set(fresh TRUE)
        set(head "")
    endif()

    _juce_git(ARGS rev-parse --is-shallow-repository OUTPUT shallow)
    set(unshallow "")
    if(shallow STREQUAL "true")
        set(unshallow --unshallow)
    endif()

    _juce_git(ARGS remote get-url origin RESULT r OUTPUT origin_url)
    set(use_origin FALSE)
    if(r EQUAL 0 AND origin_url STREQUAL url)
        set(use_origin TRUE)
    endif()

    # 2. Find the commit to check out, fetching only when necessary.
    set(target "")
    if(is_commit_id AND NOT unshallow)
        _juce_git(ARGS cat-file -e "${ref}^{commit}" RESULT have_commit)
        if(have_commit EQUAL 0)
            set(target "${ref}")
        endif()
    endif()

    if(NOT target AND use_origin)
        # Fetch all branches and tags with their full history, like a clone.
        if(fresh)
            message(STATUS "JUCE: cloning ${url} (full history, this takes a while)")
        else()
            message(STATUS "JUCE: fetching ${url}")
        endif()
        _juce_git(ARGS fetch --quiet --tags ${unshallow} origin RESULT r ERROR error)
        if(NOT r EQUAL 0)
            if(fresh)
                message(FATAL_ERROR "JUCE: could not fetch ${url}:\n${error}")
            endif()
            message(WARNING
                "JUCE: could not fetch ${url}, using what is already in ${JUCE_DIR}:\n${error}")
        endif()
        set(fetched "${r}")

        # A branch is looked up on the fork first, then as a tag, then as a
        # local branch (work that hasn't been pushed yet).
        if(is_commit_id)
            set(candidates "${ref}")
        else()
            set(candidates "refs/remotes/origin/${ref}" "refs/tags/${ref}" "refs/heads/${ref}")
        endif()
        foreach(candidate IN LISTS candidates)
            _juce_git(ARGS rev-parse --verify --quiet "${candidate}^{commit}" RESULT r OUTPUT sha)
            if(r EQUAL 0)
                set(target "${sha}")
                break()
            endif()
        endforeach()

        # A commit that isn't on any branch or tag can still be fetched by id.
        if(NOT target AND is_commit_id AND fetched EQUAL 0)
            _juce_git(ARGS fetch --quiet origin "${ref}" RESULT r)
            if(r EQUAL 0)
                _juce_git(ARGS rev-parse "FETCH_HEAD^{commit}" OUTPUT target)
            endif()
        endif()
        if(NOT target)
            message(FATAL_ERROR
                "JUCE: '${ref}' was not found in ${url}. "
                "If it is a commit id, has it been pushed?")
        endif()
    elseif(NOT target)
        # A repository other than origin: fetch just this ref, with its history.
        message(STATUS "JUCE: fetching ${ref} from ${url}")
        _juce_git(ARGS fetch --quiet ${unshallow} "${url}" "${ref}" RESULT r ERROR error)
        if(r EQUAL 0)
            _juce_git(ARGS rev-parse "FETCH_HEAD^{commit}" OUTPUT target)
        elseif(NOT is_commit_id AND NOT fresh)
            message(WARNING "JUCE: could not fetch '${ref}', keeping the current checkout ${head}:\n${error}")
            set(target "${head}")
        else()
            message(FATAL_ERROR
                "JUCE: could not fetch '${ref}' from ${url}. "
                "If it is a commit id, has it been pushed?\n${error}")
        endif()
    endif()

    # 3. Check it out (as a detached HEAD, like west in Zephyr), unless it
    #    already is.
    set(changes "")
    if(NOT fresh)
        _juce_git(ARGS status --porcelain --untracked-files=no OUTPUT changes)
    endif()

    if(head STREQUAL target)
        if(changes)
            message(WARNING "JUCE: ${JUCE_DIR} has uncommitted changes; building with them")
        endif()
    else()
        if(changes)
            message(FATAL_ERROR
                "JUCE: ${JUCE_DIR} must be moved from ${head} to ${target} (${ref}), "
                "but it has uncommitted changes. Commit, stash or discard them, "
                "then configure again.")
        endif()
        _juce_git(ARGS symbolic-ref --quiet --short HEAD RESULT r OUTPUT branch)
        message(STATUS "JUCE: checking out ${target}")
        _juce_git(ARGS -c advice.detachedHead=false checkout --quiet --detach "${target}")
        if(NOT fresh AND r EQUAL 0 AND NOT branch STREQUAL "manifest-rev")
            message(STATUS "JUCE: left branch '${branch}' behind at ${head}")
        endif()
    endif()

    # 4. Record the requested version on the manifest-rev branch.
    _juce_git(ARGS update-ref -m "AccountCtrl: ${ref}" refs/heads/manifest-rev "${target}")
    message(STATUS "JUCE: ${JUCE_DIR} at ${target} (${ref}), branch manifest-rev")
endfunction()

_accountctrl_checkout_juce()

# --- The library ----------------------------------------------------------------
# The modules enabled in JuceLibraryCode/AppConfig.h. Each JUCE 3 module is a
# single translation unit that #includes the rest of the module.
set(ACCOUNTCTRL_JUCE_MODULES
    juce_core
    juce_cryptography
    juce_data_structures
    juce_events
    juce_graphics
    juce_gui_basics
    juce_gui_extra
    juce_opengl)

add_library(juce STATIC)
foreach(module IN LISTS ACCOUNTCTRL_JUCE_MODULES)
    target_sources(juce PRIVATE "${JUCE_DIR}/modules/${module}/${module}.cpp")
endforeach()

# SYSTEM: don't report warnings from JUCE's headers in the app's code.
target_include_directories(juce SYSTEM
    PUBLIC
        "${JUCE_DIR}/modules"                    # <juce_core/juce_core.h> etc.
        "${PROJECT_SOURCE_DIR}/JuceLibraryCode") # AppConfig.h, JuceHeader.h

# Third-party code: keep the build log readable.
target_compile_options(juce PRIVATE -w)

set(OpenGL_GL_PREFERENCE GLVND)
find_package(X11 REQUIRED)
find_package(Freetype REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

foreach(component Xext Xinerama)
    if(NOT TARGET X11::${component})
        message(FATAL_ERROR "X11 ${component} development files not found")
    endif()
endforeach()

# JUCE loads Xcursor and Xrender at runtime but needs their headers.
target_link_libraries(juce
    PUBLIC
        X11::X11
        X11::Xext
        X11::Xinerama
        Freetype::Freetype
        OpenGL::GL
        Threads::Threads
        ${CMAKE_DL_LIBS}
        rt)
