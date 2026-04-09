CXX = x86_64-w64-mingw32-g++

CXXFLAGS = -Wall -O2 -m64 -static

DLL_TARGET = hook64.dll
EXE_TARGET = injector64.exe

all: $(DLL_TARGET) $(EXE_TARGET)

$(DLL_TARGET): hook64.cpp
	$(CXX) -shared -o $(DLL_TARGET) hook64.cpp $(CXXFLAGS) -luser32

$(EXE_TARGET): injector64.cpp
	$(CXX) -o $(EXE_TARGET) injector64.cpp $(CXXFLAGS)

clean:
	rm -f $(DLL_TARGET) $(EXE_TARGET)
