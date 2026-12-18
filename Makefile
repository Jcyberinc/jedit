OS := $(shell uname)

jedit: src/*.c src/*.h
ifeq ($(OS),Darwin)
	gcc src/*.c -DMAC -o jedit
else
	gcc src/*.c -o jedit
endif


experimental: src/*.c src/exp/*.c src/*.h src/exp/*.h
	gcc src/*.c src/exp/*.c -DMAC -DEXPERIMENTAL -o jedit


clean:
	rm jedit test


test: jedit
	./test.sh
