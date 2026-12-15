TARGET = day_2

run: build/$(TARGET)
	@echo ----------
	@./build/$(TARGET)

build/$(TARGET): src/$(TARGET).c
	@mkdir build/ 2>/dev/null || true
	cc src/$(TARGET).c -o build/$(TARGET) -Wall -fsanitize=address -g

src/$(TARGET).c:
	mkdir src -p
	printf "#include <stdio.h>\n\nint main() {\n\n\treturn 0;\n}" > src/$(TARGET).c

clean:
	rm -rf build/

git:
	git add .
	git commit -m "$(shell date +%d/%m/%Y)"
	git push

.phony: clean git new
