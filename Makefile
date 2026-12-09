.PHONY: all clean
all:
	cmake -S . -B build/cli
	cmake --build build/cli
clean:
	cmake --build build/cli --target clean
