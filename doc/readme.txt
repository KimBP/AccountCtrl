In order to compile the following none-standard packages have to be installed:

* libfreetype6-dev
* libxinerama-dev
* libxcursor-dev
* libgl1-mesa-dev
* libasound2-dev
* libglu-dev 

To compile from within eclipse, import as C++ Make project.
In properties->Builder settings->build location add build/linux to build directory


While adding new files, the Make file must be rebuild using build/linux/runpremake
