#include "atomic_file.h"
#include "json.h"
#include "search_text.h"
#include "text_util.h"

#include <cstdio>
#include <string>

static int g_failed = 0;

#define CHECK(expr) do { if (!(expr)) { ++g_failed; std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); } } while (0)

int main() {
    std::string error;
    CHECK(Json::parse("{\"a\":1}", &error).get("a").asInt() == 1);
    CHECK(Json::parse("01", &error).isNull());
    CHECK(Json::parse("1e999", &error).isNull());
    CHECK(Json::parse("\"\\uD800\"", &error).isNull());
    CHECK(wide("\xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82") == L"Привет");
    CHECK(utf8(L"Привет") == "\xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82");
    CHECK(trim("  x \n") == "x");
    CHECK(buildSearchSnippet("one two three", 4, 7).find("«two»") != std::string::npos);
    wchar_t dir[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, dir);
    std::wstring path = std::wstring(dir, n) + L"win32-common-test.tmp";
    std::wstring writeError;
    CHECK(writeFileAtomicUtf8(path, "ok", &writeError));
    std::string data;
    CHECK(readFileUtf8(path, data) && data == "ok");
    DeleteFileW(path.c_str());
    std::printf("%s\n", g_failed ? "common tests failed" : "common tests passed");
    return g_failed ? 1 : 0;
}
