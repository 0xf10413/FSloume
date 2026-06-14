ALL_SOURCES=$(wildcard ../game/*.cpp) ../build/rc/*.c ../main.cpp

all: cpplist
	-TERM=dumb gradle assembleDebug

cpplist: $(ALL_SOURCES)
	-echo "LOCAL_SRC_FILES := " $(ALL_SOURCES) > CppList.mk

clean:
	-rm .externalNativeBuild -rf
	-rm .gradle -rf

mrproper: clean
	-rm CppList.mk -f
	-rm build -rf
	-rm app/build -rf
