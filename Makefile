jv.so: jv.c
	$(CC) -shared -g -fPIC -o $@ -ljq $<

.PHONY: clean test
clean:
	rm -f jv.so

test: jv.so
	$(MAKE) -f test.mk
