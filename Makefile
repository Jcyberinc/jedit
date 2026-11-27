jedit:
	gcc ./src/jedit.c -o jedit

clean:
	rm jedit test

test: jedit
	./test.sh
