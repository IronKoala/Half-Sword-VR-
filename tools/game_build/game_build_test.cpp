// Linux check of game_build.cpp's pure parts: g++ -std=c++17 -I mod/HalfSwordVR/src tools/game_build/game_build_test.cpp mod/HalfSwordVR/src/game_build.cpp
#include "game_build.hpp"
#include <cstdio>
#include <cstdlib>

static int fails = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++fails; } } while (0)

int main()
{
    using namespace hsvr;
    const char* acf =
        "\"AppState\"\n{\n\t\"appid\"\t\t\"2397300\"\n\t\"Universe\"\t\t\"1\"\n\t\"name\"\t\t\"Half Sword\"\n"
        "\t\"installdir\"\t\t\"Half Sword\"\n\t\"buildid\"\t\t\"16543210\"\n\t\"TargetBuildID\"\t\t\"0\"\n"
        "\t\"InstalledDepots\"\n\t{\n\t\t\"2397301\"\n\t\t{\n\t\t\t\"manifest\"\t\t\"99\"\n\t\t\t\"buildid\"\t\t\"7\"\n\t\t}\n\t}\n"
        "\t\"UserConfig\"\n\t{\n\t\t\"language\"\t\t\"english\"\n\t}\n}\n";
    std::string appid, dir, build;
    CHECK(acf_read(acf, appid, dir, build));
    CHECK(appid == "2397300");
    CHECK(dir == "Half Sword");
    CHECK(build == "16543210");
    CHECK(!acf_read("\"AppState\"\n{\n\t\"appid\"\t\"1\"\n}\n", appid, dir, build));

    auto list = split_fingerprints(" steam:16543210 , EXE:ABCDEF0123456789aa,,");
    CHECK(list.size() == 2 && list[0] == "steam:16543210" && list[1] == "exe:abcdef0123456789aa");

    int src = -1;
    CHECK(game_build_decide(list, "16543210", "", src) == 1 && src == 2);
    CHECK(game_build_decide(list, "16543211", "abcdef0123456789aa00", src) == 0 && src == 2); // Steam decides even if the exe matches
    CHECK(game_build_decide(list, "", "abcdef0123456789aaff", src) == 1 && src == 1);
    CHECK(game_build_decide(list, "", "abcdef0123456789ab", src) == 0 && src == 1);
    CHECK(game_build_decide(split_fingerprints("exe:abc"), "", "abc999", src) == 0); // under 12 digits never matches
    CHECK(game_build_decide(list, "", "", src) == 0 && src == 0);
    std::printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails ? 1 : 0;
}
