################ template makefile ##############
# We don't know what compiler to use to build fltk on this machine - but fltk-config does...
CC  = $(shell fltk-config --cc)
CXX = $(shell fltk-config --cxx)

# Set the flags for compiler: fltk-config knows the basic settings, then we can add our own...
CFLAGS   = $(shell fltk-config --cflags) -Wall -O3
CXXFLAGS = $(shell fltk-config --cxxflags) -Wall -O3

# We don't know what libraries to link with: fltk-config does...
LINKFLTK = $(shell fltk-config --ldstaticflags)

# Possible steps to run after linking...
STRIP      = strip
POSTBUILD  = fltk-config --post # Required on OSX, does nothing on other platforms, so safe to call


# Define what your target application is called
all: rman

# Define how to build the various object files...

main.o: main.cxx # a C++ file
	$(CXX) -c $< $(CXXFLAGS)

# Now define how to link the final app - let's assume it needs image and OpenGL support
rman: main.o
	$(CXX) -o $@ main.o $(LINKFLTK)
	$(STRIP) $@
	$(POSTBUILD) $@  # only required on OSX, but call it anyway for portability


############### end #################
