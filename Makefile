jedit:
	gcc jedit.c -o jedit

clean:
	find . -maxdepth 1 -type f -not -name 'test.sh' -not -name 'script.jed' -not -name 'jedit.c' -not -name 'Makefile' -not -name 'README.md' -delete

test: jedit
	./test.sh
