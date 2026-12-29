#if defined(_WIN32)

#define NOMINMAX
#include <windows.h>

#include "core.h"

#include <chrono>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
const std::string manifest_url =
    "https://api.github.com/repos/Owenb135/THE-MULTIVERSE/contents/upds/manifest.json?ref=main";

std::string trim(std::string value) {
    while (!value.empty() && std::isspace(static_cast<unsigned char>(value.back()))) {
        value.pop_back();
    }
    size_t first = 0;
    while (first < value.size() && std::isspace(static_cast<unsigned char>(value[first]))) ++first;
    value.erase(0, first);
    return value;
}

std::string json_value(const std::string& json, const std::string& key) {
    size_t pos = json.find("\"" + key + "\"");
    if (pos == std::string::npos) return "";
    pos = json.find(':', pos + key.size() + 2);
    if (pos == std::string::npos) return "";
    pos = json.find_first_not_of(" \t\r\n", pos + 1);
    if (pos == std::string::npos || json[pos] != '"') return "";

    std::string value;
    for (++pos; pos < json.size(); ++pos) {
        if (json[pos] == '"') return value;
        if (json[pos] != '\\') {
            value += json[pos];
            continue;
        }
        if (++pos >= json.size()) return "";
        switch (json[pos]) {
        case '"': value += '"'; break;
        case '\\': value += '\\'; break;
        case '/': value += '/'; break;
        case 'b': value += '\b'; break;
        case 'f': value += '\f'; break;
        case 'n': value += '\n'; break;
        case 'r': value += '\r'; break;
        case 't': value += '\t'; break;
        default: return "";
        }
    }
    return "";
}

std::string json_object(const std::string& json, const std::string& key) {
    const size_t key_position = json.find("\"" + key + "\"");
    if (key_position == std::string::npos) return "";
    const size_t start = json.find('{', key_position + key.size() + 2);
    if (start == std::string::npos) return "";

    bool in_string = false;
    bool escaped = false;
    size_t depth = 0;
    for (size_t i = start; i < json.size(); ++i) {
        const char ch = json[i];
        if (in_string) {
            if (escaped) escaped = false;
            else if (ch == '\\') escaped = true;
            else if (ch == '"') in_string = false;
            continue;
        }
        if (ch == '"') in_string = true;
        else if (ch == '{') ++depth;
        else if (ch == '}' && --depth == 0) return json.substr(start, i - start + 1);
    }
    return "";
}

bool parse_version(const std::string& version, unsigned int parts[3]) {
    std::istringstream input(version);
    char first_dot, second_dot;
    if (!(input >> parts[0] >> first_dot >> parts[1] >> second_dot >> parts[2]) ||
        first_dot != '.' || second_dot != '.') return false;
    return input.peek() == std::char_traits<char>::eof();
}

int compare_versions(const std::string& first, const std::string& second) {
    unsigned int a[3], b[3];
    if (!parse_version(first, a) || !parse_version(second, b)) return 0;
    for (int i = 0; i < 3; ++i) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

std::string path_utf8(const std::filesystem::path& path) {
    const auto value = path.u8string();
    return std::string(reinterpret_cast<const char*>(value.data()), value.size());
}

std::wstring utf8_to_wide(const std::string& value) {
    if (value.empty()) return {};
    const int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                         value.data(), static_cast<int>(value.size()),
                                         nullptr, 0);
    if (size <= 0) return {};
    std::wstring result(static_cast<size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(),
                        static_cast<int>(value.size()), result.data(), size);
    return result;
}

std::wstring quote_argument(const std::wstring& argument) {
    std::wstring result = L"\"";
    size_t slashes = 0;
    for (wchar_t ch : argument) {
        if (ch == L'\\') {
            ++slashes;
        } else if (ch == L'"') {
            result.append(slashes * 2 + 1, L'\\');
            result += ch;
            slashes = 0;
        } else {
            result.append(slashes, L'\\');
            slashes = 0;
            result += ch;
        }
    }
    result.append(slashes * 2, L'\\');
    result += L'"';
    return result;
}

int run_process(const std::vector<std::string>& arguments,
                std::string* output = nullptr,
                bool detached = false,
                const std::filesystem::path* working_directory = nullptr) {
    if (arguments.empty()) return -1;
    std::wstring command_line;
    for (const auto& argument : arguments) {
        const auto wide = utf8_to_wide(argument);
        if (wide.empty() && !argument.empty()) return -1;
        if (!command_line.empty()) command_line += L' ';
        command_line += quote_argument(wide);
    }

    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE read_pipe = nullptr;
    HANDLE write_pipe = nullptr;
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    if (output) {
        if (!CreatePipe(&read_pipe, &write_pipe, &security, 0)) return -1;
        SetHandleInformation(read_pipe, HANDLE_FLAG_INHERIT, 0);
        startup.dwFlags |= STARTF_USESTDHANDLES;
        startup.hStdOutput = write_pipe;
        startup.hStdError = write_pipe;
        startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    }

    PROCESS_INFORMATION process{};
    const DWORD flags = detached ? CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP : CREATE_NO_WINDOW;
    const std::wstring working_directory_native =
        working_directory ? working_directory->native() : std::wstring{};
    const BOOL created = CreateProcessW(nullptr, command_line.data(), nullptr, nullptr,
                                        output ? TRUE : FALSE, flags, nullptr,
                                        working_directory ? working_directory_native.c_str() : nullptr,
                                        &startup, &process);
    if (write_pipe) CloseHandle(write_pipe);
    if (!created) {
        if (read_pipe) CloseHandle(read_pipe);
        std::cerr << "[Updater] Could not start " << arguments.front()
                  << " (Windows error " << GetLastError() << ").\n";
        return -1;
    }

    if (detached) {
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        if (read_pipe) CloseHandle(read_pipe);
        return 0;
    }

    if (output) {
        char buffer[2048];
        DWORD count = 0;
        while (ReadFile(read_pipe, buffer, sizeof(buffer), &count, nullptr) && count > 0) {
            output->append(buffer, count);
        }
        CloseHandle(read_pipe);
    }
    WaitForSingleObject(process.hProcess, INFINITE);
    DWORD exit_code = 1;
    GetExitCodeProcess(process.hProcess, &exit_code);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return static_cast<int>(exit_code);
}

class TemporaryDirectory {
public:
    TemporaryDirectory() {
        const auto base = std::filesystem::temp_directory_path();
        const auto ticks = std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = base / ("multiverse-update-" +
                        std::to_string(GetCurrentProcessId()) + "-" +
                        std::to_string(ticks));
        std::error_code error;
        if (!std::filesystem::create_directory(path_, error) || error) path_.clear();
    }

    ~TemporaryDirectory() { cleanup(); }
    bool valid() const { return !path_.empty(); }
    const std::filesystem::path& path() const { return path_; }
    void preserve() { preserve_ = true; }
    void cleanup() {
        if (path_.empty() || preserve_) return;
        std::error_code error;
        std::filesystem::remove_all(path_, error);
        if (error) {
            std::cerr << "[Updater] Could not remove temporary update files: "
                      << error.message() << '\n';
        }
        path_.clear();
    }

private:
    std::filesystem::path path_;
    bool preserve_ = false;
};

bool download_file(const std::string& url, const std::filesystem::path& destination,
                   bool is_manifest = false) {
    std::vector<std::string> command = {
        "curl.exe", "--fail", "--location", "--silent", "--show-error",
        "--retry", "2", "--connect-timeout", "10", "--max-time", "120"
    };
    if (is_manifest) {
        command.insert(command.end(), {"--header", "Accept: application/vnd.github.raw",
                                       "--header", "X-GitHub-Api-Version: 2022-11-28"});
    }
    command.insert(command.end(), {"--output", path_utf8(destination), url});
    return run_process(command) == 0;
}

bool valid_filename(const std::string& filename) {
    if (filename.empty()) return false;
    for (unsigned char ch : filename) {
        if (!(std::isalnum(ch) || ch == '.' || ch == '_' || ch == '-')) return false;
    }
    return filename.size() >= 4 && filename.substr(filename.size() - 4) == ".zip";
}

bool trusted_url(const std::string& url) {
    const std::string prefix =
        "https://github.com/Owenb135/THE-MULTIVERSE/releases/download/latest/";
    return url.rfind(prefix, 0) == 0;
}

bool read_version(const std::filesystem::path& path, std::string& version) {
    std::ifstream input(path);
    if (!input || !std::getline(input, version)) return false;
    version = trim(version);
    return !version.empty();
}

std::string powershell_literal(const std::string& value) {
    std::string result = "'";
    for (char ch : value) {
        result += ch;
        if (ch == '\'') result += '\'';
    }
    return result + "'";
}

std::filesystem::path running_executable() {
    std::wstring buffer(32768, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, buffer.data(),
                                             static_cast<DWORD>(buffer.size()));
    if (length == 0 || length >= buffer.size()) return {};
    buffer.resize(length);
    return std::filesystem::path(buffer);
}

bool schedule_windows_install(const std::filesystem::path& extracted,
                              const std::filesystem::path& install_directory,
                              const std::filesystem::path& temporary_directory) {
    const std::string nonce = std::to_string(GetCurrentProcessId()) + "-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
    const auto parent = install_directory.parent_path();
    const auto stage_name = install_directory.filename().native() + L".update-stage-" +
                            utf8_to_wide(nonce);
    const auto stage_directory = parent / stage_name;
    std::error_code error;
    std::filesystem::copy(extracted, stage_directory,
                          std::filesystem::copy_options::recursive, error);
    if (error) {
        std::cerr << "[Updater] Could not stage the Windows update beside the installation: "
                  << error.message() << '\n';
        return false;
    }

    const auto script = temporary_directory / "install-update.ps1";
    std::ofstream output(script);
    if (!output) {
        std::filesystem::remove_all(stage_directory);
        std::cerr << "[Updater] Could not create the Windows update helper script.\n";
        return false;
    }
    output.write("\xEF\xBB\xBF", 3);
    output << "$ErrorActionPreference = 'Stop'\n"
           << "$ParentPid = " << GetCurrentProcessId() << "\n"
           << "$InstallDir = " << powershell_literal(path_utf8(install_directory)) << "\n"
           << "$StageDir = " << powershell_literal(path_utf8(stage_directory)) << "\n"
           << "$TempDir = " << powershell_literal(path_utf8(temporary_directory)) << "\n"
           << "$BackupDir = $InstallDir + '.update-backup'\n"
           << "$LogPath = Join-Path $TempDir 'install-update.log'\n"
           << "try {\n"
           << "while (Get-Process -Id $ParentPid -ErrorAction SilentlyContinue) { "
              "Start-Sleep -Milliseconds 250 }\n"
           << "if (Test-Path -LiteralPath $BackupDir) { throw 'Update backup already exists.' }\n"
           << "Move-Item -LiteralPath $InstallDir -Destination $BackupDir\n"
           << "try {\n"
           << "  Move-Item -LiteralPath $StageDir -Destination $InstallDir\n"
           << "  Start-Process -FilePath (Join-Path $InstallDir 'MultiverseApp.exe') "
              "-WorkingDirectory $InstallDir\n"
           << "} catch {\n"
           << "  if (Test-Path -LiteralPath $InstallDir) { "
              "Remove-Item -LiteralPath $InstallDir -Recurse -Force }\n"
           << "  if (Test-Path -LiteralPath $BackupDir) { "
              "Move-Item -LiteralPath $BackupDir -Destination $InstallDir }\n"
           << "  throw\n"
           << "}\n"
           << "Remove-Item -LiteralPath $BackupDir -Recurse -Force\n"
           << "Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue\n"
           << "} catch {\n"
           << "  $Failure = $_\n"
           << "  $Details = \"[{0}] Windows update installation failed:`n{1}\" -f "
              "(Get-Date -Format o), ($Failure | Out-String -Width 4096)\n"
           << "  if ($Failure.ScriptStackTrace) { "
              "$Details += \"Script stack:`n$($Failure.ScriptStackTrace)`n\" }\n"
           << "  [System.IO.File]::AppendAllText($LogPath, $Details + "
              "[Environment]::NewLine)\n"
           << "  exit 1\n"
           << "}\n";
    output.close();
    if (!output) {
        std::filesystem::remove_all(stage_directory);
        std::cerr << "[Updater] Could not finish writing the Windows update helper.\n";
        return false;
    }

    if (run_process({"powershell.exe", "-NoProfile", "-NonInteractive",
                     "-ExecutionPolicy", "Bypass", "-File", path_utf8(script)},
                    nullptr, true, &parent) != 0) {
        std::filesystem::remove_all(stage_directory);
        std::cerr << "[Updater] Could not start the Windows update helper.\n";
        return false;
    }
    return true;
}

void handle_windows_updates_impl() {
    std::cout << "[Updater] Checking for updates...\n";
    TemporaryDirectory temporary;
    if (!temporary.valid()) {
        std::cerr << "[Updater] Could not create a temporary update directory.\n";
        return;
    }

    const auto manifest_path = temporary.path() / "manifest.json";
    if (!download_file(manifest_url, manifest_path, true)) {
        std::cout << "[Updater] Could not reach the update manifest; continuing offline.\n\n";
        return;
    }
    std::ifstream manifest_file(manifest_path);
    if (!manifest_file) {
        std::cerr << "[Updater] Could not read the downloaded update manifest.\n";
        return;
    }
    const std::string manifest((std::istreambuf_iterator<char>(manifest_file)),
                               std::istreambuf_iterator<char>());
    const std::string latest = json_value(manifest, "latest_version");
    const std::string notes = json_value(manifest, "release_notes");
    unsigned int parts[3];
    if (!parse_version(latest, parts)) {
        std::cerr << "[Updater] The update manifest contains an invalid version.\n";
        return;
    }
    const int comparison = compare_versions(latest, get_version());
    if (comparison <= 0) {
        if (comparison == 0) std::cout << "[Updater] Version check passed (v" << get_version() << ").\n";
        else std::cerr << "[Updater] The manifest version is older than this build; ignoring it.\n";
        return;
    }

    const std::string platform = json_object(manifest, "windows");
    const std::string url = json_value(platform, "url");
    const std::string filename = json_value(platform, "filename");
    if (platform.empty() || !trusted_url(url) || !valid_filename(filename)) {
        std::cerr << "[Updater] The manifest contains invalid Windows update settings.\n";
        return;
    }

    std::cout << "\n=============================================\n"
              << "UPDATE AVAILABLE: New version v" << latest << " is ready!\n";
    if (!notes.empty()) std::cout << "Changelog: " << notes << '\n';
    std::cout << "=============================================\n"
              << "Would you like to download and install this update? (y/n): ";
    char choice = 'n';
    if (!(std::cin >> choice) || (choice != 'y' && choice != 'Y')) return;

    const auto package = temporary.path() / filename;
    if (!download_file(url, package)) {
        std::cerr << "[Updater] Windows update download failed.\n";
        return;
    }

    const auto extracted = temporary.path() / "extracted";
    std::error_code error;
    if (!std::filesystem::create_directory(extracted, error) || error) {
        std::cerr << "[Updater] Could not create the Windows extraction directory: "
                  << error.message() << '\n';
        return;
    }
    const std::string extract_command =
        "$ErrorActionPreference = 'Stop'; "
        "Add-Type -AssemblyName System.IO.Compression.FileSystem; "
        "$archive = [IO.Compression.ZipFile]::OpenRead(" +
        powershell_literal(path_utf8(package)) + "); "
        "try { foreach ($entry in $archive.Entries) { "
        "$name = $entry.FullName.Replace('\\', '/'); "
        "if ($name.StartsWith('/') -or $name -match '^[A-Za-z]:' -or "
        "$name.Split('/') -contains '..' -or "
        "(($entry.ExternalAttributes -shr 16) -band 0xF000) -eq 0xA000) "
        "{ throw 'Unsafe ZIP entry.' } } } finally { $archive.Dispose() }; "
        "[IO.Compression.ZipFile]::ExtractToDirectory(" +
        powershell_literal(path_utf8(package)) + "," +
        powershell_literal(path_utf8(extracted)) + ")";
    std::string extraction_output;
    if (run_process({"powershell.exe", "-NoProfile", "-NonInteractive",
                     "-ExecutionPolicy", "Bypass", "-Command", extract_command},
                    &extraction_output) != 0) {
        std::cerr << "[Updater] Could not safely extract the Windows update archive.\n";
        if (!extraction_output.empty()) std::cerr << extraction_output << '\n';
        return;
    }

    std::string archive_version;
    if (!read_version(extracted / "VERSION", archive_version) || archive_version != latest ||
        !std::filesystem::is_regular_file(extracted / "MultiverseApp.exe") ||
        !std::filesystem::is_regular_file(extracted / "sfml-audio-2.dll") ||
        !std::filesystem::is_regular_file(extracted / "sfml-system-2.dll") ||
        !std::filesystem::is_regular_file(extracted / "openal32.dll") ||
        !std::filesystem::is_regular_file(extracted / "libgcc_s_seh-1.dll") ||
        !std::filesystem::is_regular_file(extracted / "libstdc++-6.dll") ||
        !std::filesystem::is_regular_file(extracted / "libwinpthread-1.dll") ||
        !std::filesystem::is_regular_file(extracted / "rsc/music/chiptune.ogg")) {
        std::cerr << "[Updater] The Windows archive identity or contents do not match "
                     "the update manifest.\n";
        return;
    }

    const auto executable = running_executable();
    const auto install_directory = executable.parent_path();
    std::string installed_version;
    if (!read_version(install_directory / "VERSION", installed_version) ||
        installed_version != get_version()) {
        std::cerr << "[Updater] Automatic updates require an extracted Windows installation "
                     "with a matching VERSION marker.\n";
        return;
    }
    if (!schedule_windows_install(extracted, install_directory, temporary.path())) return;

    temporary.preserve();
    std::cout << "[Updater] Update staged. Closing this app to replace its files and restart it.\n";
    std::exit(0);
}
}

void handle_windows_updates() {
    handle_windows_updates_impl();
}

#endif
