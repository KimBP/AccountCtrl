# AccountCtrl

A small desktop app for household budgeting. Every payment is posted to a
**real** account (bank account, credit card) and to a **virtual** account (an
"envelope" such as food, car or holidays). The app keeps both sides balanced and
shows any money that hasn't been assigned to an envelope as *Unbound*.

It is written in C++ with [JUCE](https://juce.com), using a fork based on JUCE
3.0.8 (see [below](#how-the-right-juce-version-is-used)), and stores its data
as YAML using a bundled copy of yaml-cpp 0.2.5. It builds and runs on Linux.

## Building

### 1. Install the build dependencies

Debian/Ubuntu:

```sh
sudo apt install build-essential cmake ninja-build git \
    libx11-dev libxext-dev libxinerama-dev libxcursor-dev libxrender-dev \
    libfreetype-dev libgl-dev
```

`ninja-build` is optional; without it, leave out `-G Ninja` below. On older
releases the FreeType package is called `libfreetype6-dev`.

### 2. Configure and build

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

The first configure clones JUCE, with its full history, into `juce/` in the
project root (see [the next section](#how-the-right-juce-version-is-used)).
That needs network access and takes about 300 MB. After that, the folder is
reused, also by other build folders.

The default build type is `Release`. For a debug build, which enables JUCE's
assertions and leak detector:

```sh
cmake -S . -B build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
```

The program is written to `build/AccountCtrl`.

### 3. Run

The app uses these files:

| File | Contents |
|------|----------|
| `~/.config/AccountCtrl/accCtrl.res` | Settings: window sizes, data file name (`DataFile`) and language file (`Language`). Uses `$XDG_CONFIG_HOME` instead of `~/.config` if that is set. Created on first exit. |
| `data.yml` | Accounts and posts. The name comes from `DataFile` in the settings, default `data.yml`. A relative name is looked up in the **current directory**. |
| `res/dk-trans` | Danish translation. Enable it with `Language: ./res/dk-trans` in the settings file (keep the `./`, or use an absolute path, otherwise Debug builds hit a JUCE assertion). |

Older versions kept the settings in `res/.accCtrl.res` in the current
directory. If the new settings file doesn't exist yet, that file is read once
and copied to the new location. The old file is left alone.

Run it directly:

```sh
./build/AccountCtrl                         # DataFile from the settings
./build/AccountCtrl --data data.yml.test    # another data file, for this run only
```

`--data <file>` (or `--data=<file>`) uses another data file for one run, for
example to test without touching your real data. A relative path is taken from
the current directory. The file is not stored in the settings, and the window
title shows which file is open. If the file doesn't exist, the app starts with
an empty database and creates the file when you save.

Or run it through CMake, which builds it first if needed:

```sh
cmake --build build --target run            # or: cmake --build build -t run
```

This starts the app from the repository root with `data.yml` in the repository
root, passed as `--data`, so it doesn't depend on `DataFile` in your settings.
To use another file, or to use `DataFile` from the settings (empty value), set
`ACCOUNTCTRL_RUN_DATA` for that build folder:

```sh
cmake -S . -B build -DACCOUNTCTRL_RUN_DATA="$PWD/data.yml.test"   # a test file
cmake -S . -B build -DACCOUNTCTRL_RUN_DATA=                       # DataFile from the settings
cmake -S . -B build -UACCOUNTCTRL_RUN_DATA                        # back to the default
```

`data.yml` holds personal data, so it is listed in `.gitignore` and never
committed.

### Clean build

To compile everything again but keep the build folder's settings:

```sh
cmake --build build --target clean
cmake --build build
```

To also forget the cached settings (build type and `-D` overrides), either
reconfigure with `--fresh` (CMake 3.24 or later):

```sh
cmake --fresh -S . -B build -G Ninja
cmake --build build
```

or remove the build folder and start from scratch:

```sh
rm -rf build
cmake -S . -B build -G Ninja
cmake --build build
```

None of these touch `juce/`, which lives outside the build folder, so JUCE is
not downloaded again. To get a fresh JUCE clone too, also remove `juce/`. The
next configure then clones it again (network access, about 300 MB). Any local
branches or commits you made in `juce/` are lost, so push them to the fork
first.

## How the right JUCE version is used

The JUCE version is whatever [`cmake/JUCE.cmake`](cmake/JUCE.cmake) specifies:
a branch, tag or commit of the fork <https://github.com/KimBP/JUCE> (see
[Choosing the version](#choosing-the-version)).

It currently pins commit `d30cc6e1` on the `shift-tab-fix` branch. That is
JUCE 3.0.8 with these commits on top:

| Commit | Why |
|--------|-----|
| Fixed problem with shift-tab not working | Makes Shift+Tab move focus backwards on Linux. |
| Fix "cannot bind packed field" errors with modern GCC | JUCE 3.0.8 doesn't compile with GCC 9 or later without it. |
| Fix build with FreeType 2.13.3 and later | JUCE 3.0.8 doesn't compile against FreeType 2.13.3 or later without it. |

### Automatic (default)

Nothing to do. Every time you configure, [`cmake/JUCE.cmake`](cmake/JUCE.cmake)
makes sure `juce/` in the project root holds the right version:

- **`juce/` doesn't exist:** the fork is cloned into it: all branches and
  tags with their full history, so `git log` works as usual.
- **`juce/` exists:** if the requested version is a commit id that is already
  there, no network access is needed. Otherwise the fork is fetched again
  first. Then the requested version is checked out, unless it already is. If
  the folder has uncommitted changes, CMake stops instead of overwriting them.

`juce/` is a normal git checkout, listed in `.gitignore`. It works like
`west` in Zephyr: the requested version is put on the local branch
**`manifest-rev`** and checked out as a detached `HEAD`. So `git log
manifest-rev` always shows what AccountCtrl builds against, and the fork's
branches are available as `origin/...`. Don't commit on `manifest-rev`
itself; CMake moves it whenever the requested version changes.

### Choosing the version

The version is pinned at the top of `cmake/JUCE.cmake`:

```cmake
set(ACCOUNTCTRL_JUCE_DEFAULT_URL "https://github.com/KimBP/JUCE.git")
set(ACCOUNTCTRL_JUCE_DEFAULT_REF "d30cc6e127cf4d3b18c09f89f3cc3016f22e4b3b") # shift-tab-fix: JUCE 3.0.8 + fixes
```

`ACCOUNTCTRL_JUCE_DEFAULT_REF` can be a **full 40-character commit id**, a
**branch name** or a **tag**:

- A commit id gives reproducible builds: everyone gets exactly that commit,
  and if it's already present no network access is needed. This is the default.
- A branch name is fetched again on every configure, so you follow the branch.
  It is looked up on the fork first (`origin/<name>`), then as a tag, then as
  a local branch in `juce/`, so unpushed work can be built too. If the fetch
  fails (for example when offline), what was fetched last time is used, with
  a warning.

To move to a new JUCE commit, push it to the fork first, then put its id in
`cmake/JUCE.cmake` and commit that change. Every build folder picks it up on
its next build, because changing the file makes CMake reconfigure. The app
itself is written against the JUCE 3 API.

To try another version without editing the file, override it for one build
folder:

```sh
cmake -S . -B build -DACCOUNTCTRL_JUCE_REF=shift-tab-fix      # a branch
cmake -S . -B build -UACCOUNTCTRL_JUCE_REF                    # back to the pinned one
```

The same works for `ACCOUNTCTRL_JUCE_URL` (another repository, including a
local path like `file:///home/me/juce`) and `ACCOUNTCTRL_JUCE_DIR` (another
folder). Overrides are remembered in that build folder until you remove them
with `-U`.

### Working on JUCE itself

Make a branch in `juce/` and work there as in any clone:

```sh
cd juce
git switch -c my-fix manifest-rev     # or: git switch shift-tab-fix
```

While `HEAD` is still at the requested version, configuring builds with your
uncommitted changes (with a warning). Once you commit, `HEAD` has moved
away, so the next configure goes back to the requested version and tells you
it left your branch behind, just as `west update` does. Your commits stay on
your branch. To build your branch instead, request it:

```sh
cmake -S . -B build -DACCOUNTCTRL_JUCE_REF=my-fix
```

When it's ready, push it to the fork and pin the new commit in
`cmake/JUCE.cmake`. CMake never moves `juce/` to another commit while it has
uncommitted changes.

## Project layout

| Path               | Contents |
|--------------------|----------|
| `Source/`          | The application. |
| `JuceLibraryCode/` | `AppConfig.h` (JUCE module settings) and `JuceHeader.h`, originally generated by the Introjucer. |
| `yaml-cpp-0.2.5/`  | yaml-cpp 0.2.5, unmodified upstream source. |
| `cmake/JUCE.cmake` | Fetching, checking out and verifying JUCE, and building it as a library. |
| `juce/`            | JUCE clone managed by CMake (not part of this repository). |
| `res/`             | Danish translation file. |
| `doc/`             | Old notes: bugs and feature backlog in `features.txt`. |

## History

Developed in Mercurial from 2009 to 2014 and converted to git in 2026 with all
history kept. An empty "Close branch" commit from Mercurial (rev 37) is kept as
the tag `hg-closed-head-r37`.

Until the switch to CMake, the project was built with an Introjucer project
(`AccountCtrl.jucer`, `Builds/Linux/Makefile`) from Eclipse, with JUCE expected
in a sibling `../juce` folder. Those files were then removed and are still
available in the git history.
