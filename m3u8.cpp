#include <iostream>
#include <vector>
#include <filesystem>
#include <windows.h>

namespace fs = std::filesystem;

void findM3u8Directories(const fs::path& basePath, std::vector<fs::path>& result) {
    try {
        for (const auto& entry : fs::directory_iterator(basePath)) {
            if (entry.is_directory()) {
                for (const auto& file : fs::directory_iterator(entry.path())) {
                    if (file.is_regular_file() && file.path().extension() == ".m3u8") {
                        result.push_back(entry.path());
                        break;
                    }
                }
                findM3u8Directories(entry.path(), result);
            }
        }
    }
    catch (const fs::filesystem_error& e) {
        std::cerr << "查找目录失败: " << e.what() << std::endl;
    }
}

int main() {
    std::cout << "正在扫描包含 .m3u8 的子目录..." << std::endl;

    fs::path currentPath = fs::current_path();
    std::vector<fs::path> m3u8Dirs;
    findM3u8Directories(currentPath, m3u8Dirs);

    if (m3u8Dirs.empty()) {
        std::cout << "未找到包含 .m3u8 文件的目录" << std::endl;
        return 0;
    }

    std::cout << "找到 " << m3u8Dirs.size() << " 个目录，开始合并..." << std::endl;

    for (const auto& dir : m3u8Dirs) {
        std::string outputName = dir.filename().string() + ".mp4";
        std::string outputFullPath = (currentPath / outputName).string();

        std::string cmd = "cd /d \"" + dir.string() + "\" && ffmpeg -y -i playlist.m3u8 -c copy \"" + outputFullPath + "\"";

        std::cout << "  合并: " << dir.filename().string() << " -> " << outputName << std::endl;

        ShellExecuteA(NULL, "open", "cmd.exe", ("/c " + cmd).c_str(), NULL, SW_HIDE);
    }

    std::cout << "所有任务已启动！" << std::endl;
    return 0;
}