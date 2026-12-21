CXX = i686-w64-mingw32-g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0501 -DWINVER=0x0501 -Isrc
BUILD ?= build

TEST_SRC := src/json.cpp src/atomic_file.cpp src/text_util.cpp src/search_text.cpp

.PHONY: test clean
test: $(BUILD)/test_common.exe
	@echo "Run under Wine: wine $(BUILD)/test_common.exe"

$(BUILD)/test_common.exe: tests/test_common.cpp $(TEST_SRC) src/*.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -mconsole -static -static-libgcc -static-libstdc++ -o $@ tests/test_common.cpp $(TEST_SRC)

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)
