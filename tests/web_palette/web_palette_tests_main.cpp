// Tests the SanityPrint palette in the shipped web bundles under
// resources/web. The Send Print dialog is a native window that shows
// resources/web/sendToPrinterPage in a webview; its toggles are Element
// Plus switches whose "on" colour comes from --el-switch-on-color (#29).
#include <catch_main.hpp>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <regex>
#include <string>
#include <vector>

namespace sfs = std::filesystem;

namespace {

// The SanityPrint accent, from the palette in scripts/recolor_blue_steel.py.
const std::string sanityprint_accent = "#3498db";

std::string read_file(const sfs::path &p)
{
    std::ifstream f(p, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

std::string lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return s;
}

// Every JavaScript bundle under resources/web/<page>/assets.
std::vector<sfs::path> web_bundles()
{
    std::vector<sfs::path> out;
    for (const auto &page : sfs::directory_iterator(WEB_RESOURCES_DIR)) {
        const sfs::path assets = page.path() / "assets";
        if (!sfs::is_directory(assets))
            continue;
        for (const auto &f : sfs::directory_iterator(assets))
            if (f.path().extension() == ".js")
                out.push_back(f.path());
    }
    return out;
}

} // namespace

TEST_CASE("every web bundle's switched-on toggle uses the SanityPrint accent", "[web_palette]")
{
    const std::regex on_color(R"(--el-switch-on-color:\s*(#[0-9a-fA-F]{3,8}))");
    int send_page_settings = 0;
    for (const sfs::path &bundle : web_bundles()) {
        const std::string text = read_file(bundle);
        for (std::sregex_iterator it(text.begin(), text.end(), on_color), end; it != end; ++it) {
            if (bundle.parent_path().parent_path().filename() == "sendToPrinterPage")
                ++send_page_settings;
            INFO(bundle.generic_string());
            CHECK(lower((*it)[1].str()) == sanityprint_accent);
        }
    }
    // Positive control: the scan reached the Send Print page's toggle colour.
    REQUIRE(send_page_settings > 0);
}

TEST_CASE("the Send Print page has none of the Creality greens the owner ruled blue", "[web_palette]")
{
    // Gabe, 2026-12-11 (#31): "make it blue" for each of these greens on the
    // Send Print page: checked radio button, disabled Start button, status
    // text, filament select box, send tips, link colour.
    const std::vector<std::string> ruled_greens = {"#30e730", "#8ae0ac", "#18c159", "#32be70", "#309a57", "#00bd7e"};
    int send_page_bundles = 0;
    for (const sfs::path &bundle : web_bundles()) {
        if (bundle.parent_path().parent_path().filename() != "sendToPrinterPage")
            continue;
        ++send_page_bundles;
        const std::string text = lower(read_file(bundle));
        for (const std::string &green : ruled_greens) {
            INFO(bundle.generic_string() << " still holds " << green);
            CHECK(text.find(green) == std::string::npos);
        }
    }
    // Positive control: the scan reached the Send Print page's bundles.
    REQUIRE(send_page_bundles > 0);
}

TEST_CASE("the device page has none of the Creality greens the owner ruled blue", "[web_palette]")
{
    // Gabe, 2026-12-11 (#33): "yes, device page too, make it blue".
    const std::vector<std::string> ruled_greens = {"#30e730", "#8ae0ac", "#18c159", "#32be70", "#309a57", "#00bd7e"};
    int device_page_bundles = 0;
    for (const sfs::path &bundle : web_bundles()) {
        if (bundle.parent_path().parent_path().filename() != "deviceMgr")
            continue;
        ++device_page_bundles;
        const std::string text = lower(read_file(bundle));
        for (const std::string &green : ruled_greens) {
            INFO(bundle.generic_string() << " still holds " << green);
            CHECK(text.find(green) == std::string::npos);
        }
    }
    // Positive control: the scan reached the device page's bundles.
    REQUIRE(device_page_bundles > 0);
}

TEST_CASE("the Send Print and device pages style nothing with the CSS colour name green", "[web_palette]")
{
    // Gabe, 2026-12-11 (#31, #33): "make it blue". The plate selector, the
    // device page's arrow and its checked radio used the named colour.
    const std::regex named_green(R"([;{\s](?:color|border-color|background-color|background|fill|stroke)\s*:\s*green\b)");
    int pages_scanned = 0;
    for (const sfs::path &bundle : web_bundles()) {
        const sfs::path page = bundle.parent_path().parent_path().filename();
        if (page != "sendToPrinterPage" && page != "deviceMgr")
            continue;
        ++pages_scanned;
        const std::string text = lower(read_file(bundle));
        for (std::sregex_iterator it(text.begin(), text.end(), named_green), end; it != end; ++it) {
            INFO(bundle.generic_string() << " has " << it->str());
            CHECK(false);
        }
    }
    // Positive control: the regex matches the form the bundles used.
    REQUIRE(std::regex_search(std::string("x{border-color:green;"), named_green));
    REQUIRE(pages_scanned > 0);
}
