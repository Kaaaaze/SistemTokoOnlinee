#ifndef UI_H
#define UI_H

#include <string>
#include <vector>

namespace ui {

enum StatusType {
    STATUS_INFO,
    STATUS_SUCCESS,
    STATUS_WARNING,
    STATUS_ERROR
};

struct MenuItem {
    std::string key;
    std::string label;
    std::string hint;
    int id;
};

struct DashboardStats {
    int totalKategori;
    int totalProduk;
    int totalStok;
    long long totalAset;
};

void initTerminal();
bool supportsColor();
bool supportsUtf8();
bool isInteractiveTty();

void clearScreen();
void pauseScreen(const std::string& message = "Tekan Enter untuk kembali ke menu...");

// Formatting helpers
std::string formatRupiah(long long amount);
int displayWidth(const std::string& utf8Str);
std::string padRight(const std::string& text, int width);
std::string padLeft(const std::string& text, int width);
std::string repeatStr(const std::string& s, int count);

// Styling helpers
std::string bold(const std::string& text);
std::string dim(const std::string& text);
std::string cyan(const std::string& text);
std::string green(const std::string& text);
std::string yellow(const std::string& text);
std::string red(const std::string& text);

// UI Components
void renderHeader(const std::string& breadcrumb = "");
void renderStatsBar(const DashboardStats& stats);
void renderDivider(int width = 68);
void renderSectionTitle(const std::string& title);
void renderStatus(StatusType type, const std::string& message);
void renderCard(const std::string& title, const std::vector<std::string>& lines, StatusType type = STATUS_INFO);

// Input & Navigation
std::string promptText(const std::string& label, const std::string& example = "");
bool promptInt(const std::string& label, int& outValue, const std::string& example = "");
bool confirmAction(const std::string& message);
int showInteractiveMenu(const std::vector<MenuItem>& items, const DashboardStats& stats, int initialIndex = 0);

} // namespace ui

#endif
