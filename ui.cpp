#include "ui.h"

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <unistd.h>
#endif

namespace ui {

namespace {
bool g_colorEnabled = false;
bool g_utf8Enabled = false;
bool g_ttyInput = false;
bool g_ttyOutput = false;
bool g_initialized = false;

std::string trimCopy(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string styleWrap(const std::string& code, const std::string& text) {
    if (!g_colorEnabled) return text;
    return "\033[" + code + "m" + text + "\033[0m";
}

std::string boxTopLeft()     { return g_utf8Enabled ? "\xE2\x94\x8C" : "+"; } // ┌
std::string boxTopRight()    { return g_utf8Enabled ? "\xE2\x94\x90" : "+"; } // ┐
std::string boxBottomLeft()  { return g_utf8Enabled ? "\xE2\x94\x94" : "+"; } // └
std::string boxBottomRight() { return g_utf8Enabled ? "\xE2\x94\x98" : "+"; } // ┘
std::string boxHoriz()       { return g_utf8Enabled ? "\xE2\x94\x80" : "-"; } // ─
std::string boxVert()        { return g_utf8Enabled ? "\xE2\x94\x82" : "|"; } // │
std::string arrowRight()     { return g_utf8Enabled ? "\xE2\x96\xB8" : ">"; } // ▸
std::string breadcrumbSep()  { return g_utf8Enabled ? " \xE2\x80\xBA " : " > "; } // ›
std::string dotSep()         { return g_utf8Enabled ? " \xC2\xB7 " : " | "; } // ·
} // namespace

void initTerminal() {
    if (g_initialized) return;
    g_initialized = true;

    const char* noColor = std::getenv("NO_COLOR");
    const char* term = std::getenv("TERM");
    bool dumbTerm = (term != nullptr && std::string(term) == "dumb");
    bool forbidColor = (noColor != nullptr && noColor[0] != '\0') || dumbTerm;

#ifdef _WIN32
    g_ttyInput = (_isatty(_fileno(stdin)) != 0);
    g_ttyOutput = (_isatty(_fileno(stdout)) != 0);

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    g_utf8Enabled = !dumbTerm;

    if (!forbidColor && g_ttyOutput) {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD mode = 0;
            if (GetConsoleMode(hOut, &mode)) {
                if (SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
                    g_colorEnabled = true;
                }
            }
        }
    }
#else
    g_ttyInput = (isatty(STDIN_FILENO) != 0);
    g_ttyOutput = (isatty(STDOUT_FILENO) != 0);
    g_utf8Enabled = !dumbTerm;
    g_colorEnabled = !forbidColor && g_ttyOutput;
#endif
}

bool supportsColor() { return g_colorEnabled; }
bool supportsUtf8() { return g_utf8Enabled; }
bool isInteractiveTty() { return g_ttyInput && g_ttyOutput; }

void clearScreen() {
    if (!g_ttyOutput) return;
    if (g_colorEnabled) {
        std::cout << "\033[2J\033[H" << std::flush;
    } else {
#ifdef _WIN32
        std::system("cls");
#else
        std::cout << "\033[2J\033[H" << std::flush;
#endif
    }
}

void pauseScreen(const std::string& message) {
    if (!g_ttyInput) return;
    std::cout << "\n  " << dim(message) << std::flush;
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        _getch();
    }
    std::cout << "\n";
#else
    std::string dummy;
    std::getline(std::cin, dummy);
#endif
}

std::string formatRupiah(long long amount) {
    bool negative = (amount < 0);
    unsigned long long absVal = negative
        ? static_cast<unsigned long long>(-(amount + 1)) + 1ULL
        : static_cast<unsigned long long>(amount);

    std::ostringstream oss;
    oss << absVal;
    std::string digits = oss.str();

    std::string formatted;
    int count = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        if (count > 0 && count % 3 == 0) {
            formatted = "." + formatted;
        }
        formatted = digits[static_cast<size_t>(i)] + formatted;
        ++count;
    }
    return std::string(negative ? "-Rp " : "Rp ") + formatted;
}

int displayWidth(const std::string& utf8Str) {
    int width = 0;
    for (size_t i = 0; i < utf8Str.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(utf8Str[i]);
        if (c == 0x1B && i + 1 < utf8Str.size() && utf8Str[i + 1] == '[') {
            i += 2;
            while (i < utf8Str.size() && utf8Str[i] != 'm') {
                ++i;
            }
            continue;
        }
        if ((c & 0xC0) != 0x80) {
            ++width;
        }
    }
    return width;
}

std::string repeatStr(const std::string& s, int count) {
    std::string out;
    for (int i = 0; i < count; ++i) {
        out += s;
    }
    return out;
}

std::string padRight(const std::string& text, int width) {
    int w = displayWidth(text);
    if (w >= width) return text;
    return text + std::string(static_cast<size_t>(width - w), ' ');
}

std::string padLeft(const std::string& text, int width) {
    int w = displayWidth(text);
    if (w >= width) return text;
    return std::string(static_cast<size_t>(width - w), ' ') + text;
}

std::string bold(const std::string& text)   { return styleWrap("1", text); }
std::string dim(const std::string& text)    { return styleWrap("2", text); }
std::string cyan(const std::string& text)   { return styleWrap("36", text); }
std::string green(const std::string& text)  { return styleWrap("32", text); }
std::string yellow(const std::string& text) { return styleWrap("33", text); }
std::string red(const std::string& text)    { return styleWrap("31", text); }

void renderDivider(int width) {
    std::cout << "  " << dim(repeatStr(boxHoriz(), width)) << "\n";
}

std::string padCenter(const std::string& text, int width) {
    int w = displayWidth(text);
    if (w >= width) return text;
    int totalPad = width - w;
    int leftPad = totalPad / 2;
    int rightPad = totalPad - leftPad;
    return std::string(static_cast<size_t>(leftPad), ' ') + text + std::string(static_cast<size_t>(rightPad), ' ');
}

void renderHeader(const std::string& breadcrumb) {
    const int innerWidth = 66;
    std::string title = bold(cyan("TOKO SAYUR ONLINE")) + "  " + dim("Kelompok 7");
    if (!breadcrumb.empty()) {
        title += dim(breadcrumbSep()) + bold(breadcrumb);
    }

    std::cout << "\n";
    std::cout << "  " << dim(boxTopLeft() + repeatStr(boxHoriz(), innerWidth) + boxTopRight()) << "\n";
    std::cout << "  " << dim(boxVert()) << " " << padCenter(title, innerWidth - 2) << " " << dim(boxVert()) << "\n";
    std::cout << "  " << dim(boxBottomLeft() + repeatStr(boxHoriz(), innerWidth) + boxBottomRight()) << "\n";
}

void renderStatsBar(const DashboardStats& stats) {
    std::ostringstream oss;
    oss << dim("Kategori: ") << bold(std::to_string(stats.totalKategori))
        << dim(dotSep())
        << dim("Jenis Sayur: ") << bold(std::to_string(stats.totalProduk))
        << dim(dotSep())
        << dim("Total Stok: ") << bold(std::to_string(stats.totalStok))
        << dim(dotSep())
        << dim("Aset: ") << green(bold(formatRupiah(stats.totalAset)));

    std::cout << "  " << oss.str() << "\n";
    renderDivider(68);
}

void renderSectionTitle(const std::string& title) {
    std::cout << "\n  " << bold(cyan(title)) << "\n";
}

void renderStatus(StatusType type, const std::string& message) {
    std::string badge;
    switch (type) {
        case STATUS_SUCCESS:
            badge = green(bold(g_utf8Enabled ? "\xE2\x9C\x93" : "[OK]"));
            std::cout << "\n  " << badge << " " << green(message) << "\n";
            break;
        case STATUS_WARNING:
            badge = yellow(bold("!"));
            std::cout << "\n  " << badge << " " << yellow(message) << "\n";
            break;
        case STATUS_ERROR:
            badge = red(bold(g_utf8Enabled ? "\xE2\x9C\x97" : "[ERROR]"));
            std::cout << "\n  " << badge << " " << red(message) << "\n";
            break;
        case STATUS_INFO:
        default:
            badge = cyan(bold(g_utf8Enabled ? "\xE2\x84\xB9" : "[INFO]"));
            std::cout << "\n  " << badge << " " << message << "\n";
            break;
    }
}

void renderCard(const std::string& title, const std::vector<std::string>& lines, StatusType type) {
    int maxLen = displayWidth(title);
    for (size_t i = 0; i < lines.size(); ++i) {
        int w = displayWidth(lines[i]);
        if (w > maxLen) maxLen = w;
    }
    int innerWidth = maxLen + 4;
    if (innerWidth < 46) innerWidth = 46;

    std::string styledTitle = title;
    if (type == STATUS_SUCCESS) styledTitle = green(bold(title));
    else if (type == STATUS_WARNING) styledTitle = yellow(bold(title));
    else if (type == STATUS_ERROR) styledTitle = red(bold(title));
    else styledTitle = cyan(bold(title));

    std::cout << "\n";
    std::cout << "  " << dim(boxTopLeft() + repeatStr(boxHoriz(), innerWidth) + boxTopRight()) << "\n";
    std::cout << "  " << dim(boxVert()) << "  " << padRight(styledTitle, innerWidth - 4) << "  " << dim(boxVert()) << "\n";
    std::cout << "  " << dim(boxVert() + repeatStr(boxHoriz(), innerWidth) + boxVert()) << "\n";
    for (size_t i = 0; i < lines.size(); ++i) {
        std::cout << "  " << dim(boxVert()) << "  " << padRight(lines[i], innerWidth - 4) << "  " << dim(boxVert()) << "\n";
    }
    std::cout << "  " << dim(boxBottomLeft() + repeatStr(boxHoriz(), innerWidth) + boxBottomRight()) << "\n";
}

std::string promptText(const std::string& label, const std::string& example) {
    std::cout << "\n  " << bold(label);
    if (!example.empty()) {
        std::cout << " " << dim("(" + example + ")");
    }
    std::cout << "\n  " << cyan(arrowRight()) << " " << std::flush;

    std::string input;
    if (!std::getline(std::cin, input)) {
        return "";
    }
    return trimCopy(input);
}

bool promptInt(const std::string& label, int& outValue, const std::string& example) {
    std::string input = promptText(label, example);
    if (input.empty()) return false;
    for (size_t i = 0; i < input.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(input[i]))) {
            return false;
        }
    }
    try {
        outValue = std::stoi(input);
        return true;
    } catch (...) {
        return false;
    }
}

bool confirmAction(const std::string& message) {
    std::cout << "\n  " << yellow("!") << " " << bold(message) << " " << dim("[y/N]") << " " << std::flush;
    std::string input;
    if (!std::getline(std::cin, input)) {
        return false;
    }
    input = trimCopy(input);
    if (input.empty()) return false;
    char c = static_cast<char>(std::tolower(static_cast<unsigned char>(input[0])));
    return (c == 'y');
}

namespace {
void drawMenuFrame(const std::vector<MenuItem>& items, const DashboardStats& stats, int selectedIdx) {
    if (g_colorEnabled) {
        std::cout << "\033[H";
    } else {
        clearScreen();
    }

    renderHeader("Menu Utama");
    renderStatsBar(stats);
    std::cout << "\n";

    for (size_t i = 0; i < items.size(); ++i) {
        bool selected = (static_cast<int>(i) == selectedIdx);
        std::string keyBadge = "[" + items[i].key + "]";
        std::string labelCol = padRight(items[i].label, 30);

        if (selected) {
            std::cout << "  " << cyan(bold(arrowRight())) << " "
                      << cyan(bold(padRight(keyBadge, 4))) << " "
                      << bold(labelCol) << " "
                      << dim(items[i].hint) << "\n";
        } else {
            std::cout << "    "
                      << dim(padRight(keyBadge, 4)) << " "
                      << labelCol << " "
                      << dim(items[i].hint) << "\n";
        }
    }

    std::cout << "\n";
    renderDivider(68);
    if (g_utf8Enabled) {
        std::cout << "  " << dim("\xE2\x86\x91/\xE2\x86\x93 Navigasi" + dotSep() +
                                  "Enter Pilih" + dotSep() +
                                  "1-9 / B / L Cepat" + dotSep() +
                                  "Q / 0 Keluar") << "\n";
    } else {
        std::cout << "  " << dim("W/S Navigasi | Enter Pilih | 1-9/B/L Cepat | Q/0 Keluar") << "\n";
    }

    if (g_colorEnabled) {
        std::cout << "\033[J" << std::flush;
    }
}
} // namespace

int showInteractiveMenu(const std::vector<MenuItem>& items, const DashboardStats& stats, int initialIndex) {
    if (items.empty()) return 0;

    int selected = initialIndex;
    if (selected < 0 || selected >= static_cast<int>(items.size())) {
        selected = 0;
    }

#ifdef _WIN32
    if (isInteractiveTty()) {
        clearScreen();
        while (true) {
            drawMenuFrame(items, stats, selected);
            int ch = _getch();

            if (ch == 0 || ch == 224) {
                int ext = _getch();
                if (ext == 72) { // Up
                    selected = (selected - 1 + static_cast<int>(items.size())) % static_cast<int>(items.size());
                } else if (ext == 80) { // Down
                    selected = (selected + 1) % static_cast<int>(items.size());
                }
                continue;
            }

            if (ch == 13 || ch == 10) { // Enter
                return items[static_cast<size_t>(selected)].id;
            }
            if (ch == 27 || ch == 'q' || ch == 'Q') { // Esc / Q
                return 0;
            }
            if (ch == 'w' || ch == 'W' || ch == 'k' || ch == 'K') {
                selected = (selected - 1 + static_cast<int>(items.size())) % static_cast<int>(items.size());
                continue;
            }
            if (ch == 's' || ch == 'S' || ch == 'j' || ch == 'J') {
                selected = (selected + 1) % static_cast<int>(items.size());
                continue;
            }

            char upperCh = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            std::string keyStr(1, upperCh);
            for (size_t i = 0; i < items.size(); ++i) {
                std::string itemKey = items[i].key;
                for (size_t k = 0; k < itemKey.size(); ++k) {
                    itemKey[k] = static_cast<char>(std::toupper(static_cast<unsigned char>(itemKey[k])));
                }
                if (itemKey == keyStr) {
                    return items[i].id;
                }
            }
        }
    }
#endif

    // Non-TTY / POSIX fallback: numbered input
    renderHeader("Menu Utama");
    renderStatsBar(stats);
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << "  [" << items[i].id << "] " << items[i].label << "\n";
    }
    int choice = -1;
    if (!promptInt("Pilih menu", choice, "0-11")) {
        if (std::cin.eof()) return 0;
        return -1;
    }
    return choice;
}

} // namespace ui
