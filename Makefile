jedit: src/*.c src/*.h
	gcc src/*.c -o jedit

clean:
	rm jedit test

test: jedit
	./test.sh
