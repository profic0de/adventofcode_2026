TARGET = day_1

run: build/$(TARGET)
	@echo ----------
	@./build/$(TARGET)

build/$(TARGET): src/$(TARGET).c
	@mkdir build/ 2>/dev/null || true
	cc src/$(TARGET).c -o build/$(TARGET) -Wall -fsanitize=address -g

clean:
	rm -rf build/

git:
	git add .
	git commit -m "$(shell date +%d/%m/%Y)"
	git push

.phony: clean git
