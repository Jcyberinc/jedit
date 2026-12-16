OS := $(shell uname)

jedit: src/*.c src/*.h
ifeq ($(OS),Darwin)
	gcc src/*.c -DMAC -o jedit
else
	gcc src/*.c -o jedit
endif


clean:
	rm jedit test


test: jedit
	./test.sh
