
project.name = "AccountCtrl"
project.bindir = "build"
project.libdir = "build"

project.configs = { "Debug", "Release" }

package = newpackage()
package.name = "AccountCtrl"
package.kind = "winexe"
package.language = "c++"

package.objdir = "build/intermediate"
package.config["Debug"].objdir   = "build/intermediate/Debug"
package.config["Release"].objdir = "build/intermediate/Release"

package.config["Debug"].defines     = { "LINUX=1", "DEBUG=1", "_DEBUG=1" };
package.config["Debug"].buildoptions = { "-D_DEBUG -ggdb" }

package.config["Release"].defines   = { "LINUX=1", "NDEBUG=1" };

package.target = "AccountCtrl"

package.includepaths = { 
    "/usr/include",
    "/usr/include/freetype2",
    "../../../../yaml-cpp-0.2.5/include",
    "../../../../yaml-cpp-0.2.5/src"
}

package.libpaths = { 
    "/usr/X11R6/lib/",
    "../../../../bin"
}

package.config["Debug"].links = { 
    "freetype", "pthread", "rt", "X11", "GL", "GLU", "Xinerama", "asound"
}

package.config["Release"].links = { 
    "freetype", "pthread", "rt", "X11", "GL", "GLU", "Xinerama", "asound"
}

package.linkflags = { "static-runtime" }

package.files = { matchfiles (
    "../../src/*.h",
    "../../src/*.cpp",
    "../../../../yaml-cpp-0.2.5/src/*.cpp",
    "../../../../yaml-cpp-0.2.5/src/*.h"
    )
}
