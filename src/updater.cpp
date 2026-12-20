#include "updater.h"
#include "core.h"

#include <iostream>
#include <string>

#if defined(__linux__)
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>
#include <cerrno>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {
#if defined(__linux__)
const std::string MANIFEST_URL =
    "https://api.github.com/repos/Owenb135/THE-MULTIVERSE/contents/upds/manifest.json?ref=main";

std::string parse_json_value(const std::string& json, const std::string& key) {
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

std::string parse_json_object(const std::string& json, const std::string& key) {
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
    char dot1, dot2;
    if (!(input >> parts[0] >> dot1 >> parts[1] >> dot2 >> parts[2]) ||
        dot1 != '.' || dot2 != '.') {
        return false;
    }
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

class TemporaryDirectory {
public:
    TemporaryDirectory() {
        char path[] = "/tmp/multiverse-update-XXXXXX";
        char* created = mkdtemp(path);
        if (created) path_ = created;
    }

    ~TemporaryDirectory() { cleanup(); }

    const std::string& path() const { return path_; }
    bool valid() const { return !path_.empty(); }

    void cleanup() {
        if (path_.empty()) return;
        std::error_code error;
        std::filesystem::remove_all(path_, error);
        if (error) {
            std::cerr << "[Updater] Could not remove temporary update files from "
                      << path_ << ": " << error.message() << '\n';
        }
        path_.clear();
    }

private:
    std::string path_;
};

int run_process(const std::vector<std::string>& arguments, std::string* output = nullptr) {
    if (arguments.empty()) return -1;

    int pipe_fds[2] = {-1, -1};
    if (output && pipe(pipe_fds) != 0) {
        std::cerr << "[Updater] Could not create a process output pipe: "
                  << std::strerror(errno) << '\n';
        return -1;
    }

    const pid_t child = fork();
    if (child < 0) {
        if (output) {
            close(pipe_fds[0]);
            close(pipe_fds[1]);
        }
        std::cerr << "[Updater] Could not start " << arguments[0] << ": "
                  << std::strerror(errno) << '\n';
        return -1;
    }

    if (child == 0) {
        if (output) {
            close(pipe_fds[0]);
            if (dup2(pipe_fds[1], STDOUT_FILENO) < 0) _exit(126);
            close(pipe_fds[1]);
        }
        std::vector<char*> argv;
        argv.reserve(arguments.size() + 1);
        for (const auto& argument : arguments) {
            argv.push_back(const_cast<char*>(argument.c_str()));
        }
        argv.push_back(nullptr);
        execvp(argv[0], argv.data());
        _exit(errno == ENOENT ? 127 : 126);
    }

    if (output) {
        close(pipe_fds[1]);
        char buffer[1024];
        ssize_t count;
        while ((count = read(pipe_fds[0], buffer, sizeof(buffer))) > 0) {
            output->append(buffer, static_cast<size_t>(count));
        }
        close(pipe_fds[0]);
    }

    int status = 0;
    while (waitpid(child, &status, 0) < 0) {
        if (errno == EINTR) continue;
        std::cerr << "[Updater] Could not wait for " << arguments[0] << ": "
                  << std::strerror(errno) << '\n';
        return -1;
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128;
}

bool download_file(const std::string& url, const std::string& destination,
                   bool is_manifest = false) {
    std::vector<std::string> command = {
        "curl", "--fail", "--location", "--silent", "--show-error",
        "--retry", "2", "--connect-timeout", "10", "--max-time", "120"
    };
    if (is_manifest) {
        command.insert(command.end(), {"--header", "Accept: application/vnd.github.raw",
                                       "--header", "X-GitHub-Api-Version: 2022-11-28"});
    }
    command.insert(command.end(), {"--output", destination, url});
    return run_process(command) == 0;
}

bool valid_download_filename(const std::string& filename) {
    if (filename.empty()) return false;
    for (unsigned char ch : filename) {
        if (!(std::isalnum(ch) || ch == '.' || ch == '_' || ch == '-')) return false;
    }
    return true;
}

void trim(std::string& value) {
    while (!value.empty() && std::isspace(static_cast<unsigned char>(value.back()))) {
        value.pop_back();
    }
    size_t first = 0;
    while (first < value.size() && std::isspace(static_cast<unsigned char>(value[first]))) ++first;
    value.erase(0, first);
}

bool read_version_file(const std::filesystem::path& path, std::string& version) {
    std::ifstream input(path);
    if (!input || !std::getline(input, version)) return false;
    trim(version);
    return !version.empty();
}

std::filesystem::path running_executable() {
    std::error_code error;
    const auto path = std::filesystem::read_symlink("/proc/self/exe", error);
    return error ? std::filesystem::path{} : path;
}

std::string detect_linux_platform(const std::filesystem::path& executable) {
    std::string owner;
    if (run_process({"dpkg-query", "-S", executable.string()}, &owner) == 0) {
        return "ubuntu_deb";
    }
    if (run_process({"rpm", "-qf", executable.string()}, &owner) == 0) {
        return "rpm";
    }

    const auto install_root = executable.parent_path().parent_path();
    std::string installed_version;
    if (read_version_file(install_root / "share/TheMultiverse/VERSION", installed_version) &&
        installed_version == get_version()) {
        return "tar.gz";
    }
    return "";
}

bool trusted_download_url(const std::string& url) {
    return url.rfind(
        "https://github.com/Owenb135/THE-MULTIVERSE/raw/refs/heads/main/upds/", 0) == 0 ||
        url.rfind(
        "https://raw.githubusercontent.com/Owenb135/THE-MULTIVERSE/refs/heads/main/upds/", 0) == 0 ||
        url.rfind(
        "https://github.com/Owenb135/THE-MULTIVERSE/releases/download/latest/", 0) == 0;
}

bool valid_update_package(const std::string& package_path, const std::string& expected_version) {
    std::string package;
    std::string version;
    std::string architecture;
    if (run_process({"dpkg-deb", "--field", package_path, "Package"}, &package) != 0 ||
        run_process({"dpkg-deb", "--field", package_path, "Version"}, &version) != 0 ||
        run_process({"dpkg-deb", "--field", package_path, "Architecture"}, &architecture) != 0) {
        std::cerr << "[Updater] Downloaded file is not a valid Debian package.\n";
        return false;
    }

    const auto trim = [](std::string& value) {
        while (!value.empty() && std::isspace(static_cast<unsigned char>(value.back()))) {
            value.pop_back();
        }
        size_t first = 0;
        while (first < value.size() && std::isspace(static_cast<unsigned char>(value[first]))) {
            ++first;
        }
        value.erase(0, first);
    };
    trim(package);
    trim(version);
    trim(architecture);
    if (package != "themultiverse" || version != expected_version || architecture.empty()) {
        std::cerr << "[Updater] The downloaded package identity or version does not match "
                     "the update manifest.\n";
        return false;
    }

    std::string system_architecture;
    if (run_process({"dpkg", "--print-architecture"}, &system_architecture) != 0) {
        std::cerr << "[Updater] Could not determine this system's Debian architecture.\n";
        return false;
    }
    trim(system_architecture);
    if (architecture != "all" && architecture != system_architecture) {
        std::cerr << "[Updater] Package architecture " << architecture
                  << " does not match this system (" << system_architecture << ").\n";
        return false;
    }
    return true;
}

bool valid_rpm_update_package(const std::string& package_path,
                             const std::string& expected_version) {
    std::string fields;
    if (run_process({"rpm", "--query", "--package", "--queryformat",
                     "%{NAME}\n%{VERSION}\n%{ARCH}\n", package_path}, &fields) != 0) {
        std::cerr << "[Updater] Downloaded file is not a valid RPM package.\n";
        return false;
    }

    std::istringstream input(fields);
    std::string name, version, architecture, system_architecture;
    if (!std::getline(input, name) || !std::getline(input, version) ||
        !std::getline(input, architecture)) {
        std::cerr << "[Updater] Could not read RPM package metadata.\n";
        return false;
    }
    trim(name);
    trim(version);
    trim(architecture);
    if (name != "themultiverse" || version != expected_version || architecture.empty()) {
        std::cerr << "[Updater] The downloaded RPM identity or version does not match "
                     "the update manifest.\n";
        return false;
    }

    if (run_process({"rpm", "--eval", "%{_arch}"}, &system_architecture) != 0) {
        std::cerr << "[Updater] Could not determine this system's RPM architecture.\n";
        return false;
    }
    trim(system_architecture);
    if (architecture != system_architecture && architecture != "noarch") {
        std::cerr << "[Updater] RPM architecture " << architecture
                  << " does not match this system (" << system_architecture << ").\n";
        return false;
    }
    return true;
}

bool safe_tar_archive(const std::string& package_path,
                      const std::filesystem::path& extraction_directory,
                      const std::string& expected_version,
                      std::filesystem::path& extracted_root) {
    std::string members;
    if (run_process({"tar", "--list", "--gzip", "--quoting-style=escape",
                     "--file", package_path}, &members) != 0) {
        std::cerr << "[Updater] Downloaded file is not a valid tar.gz archive.\n";
        return false;
    }
    std::istringstream member_input(members);
    std::string member;
    while (std::getline(member_input, member)) {
        if (member.empty() || member.find('\\') != std::string::npos) {
            std::cerr << "[Updater] The tar.gz package contains an invalid archive path.\n";
            return false;
        }
        const std::filesystem::path relative(member);
        if (relative.is_absolute() || relative.has_root_name()) {
            std::cerr << "[Updater] The tar.gz package contains an absolute archive path.\n";
            return false;
        }
        for (const auto& component : relative) {
            if (component == ".." || component == ".") {
                std::cerr << "[Updater] The tar.gz package contains a path traversal entry.\n";
                return false;
            }
        }
    }

    std::string detailed_members;
    if (run_process({"tar", "--list", "--verbose", "--gzip", "--quoting-style=escape",
                     "--file", package_path},
                    &detailed_members) != 0) {
        std::cerr << "[Updater] Could not inspect the tar.gz archive contents.\n";
        return false;
    }
    std::istringstream detailed_input(detailed_members);
    while (std::getline(detailed_input, member)) {
        if (member.empty() || (member[0] != '-' && member[0] != 'd')) {
            std::cerr << "[Updater] The tar.gz package contains unsupported file types.\n";
            return false;
        }
    }

    if (run_process({"tar", "--extract", "--gzip", "--file", package_path,
                     "--directory", extraction_directory.string(),
                     "--no-same-owner", "--no-same-permissions"}) != 0) {
        std::cerr << "[Updater] Could not extract the tar.gz update archive.\n";
        return false;
    }

    extracted_root = extraction_directory /
        ("TheMultiverse-" + expected_version + "-Linux");
    std::string archive_version;
    if (!read_version_file(extracted_root / "share/TheMultiverse/VERSION", archive_version) ||
        archive_version != expected_version ||
        !std::filesystem::is_regular_file(extracted_root / "bin/MultiverseApp")) {
        std::cerr << "[Updater] The tar.gz contents do not match the update manifest version.\n";
        return false;
    }
    return true;
}

bool install_rpm_update(const std::string& package_path) {
    std::vector<std::string> command;
    if (std::filesystem::exists("/usr/bin/dnf")) {
        command = {"/usr/bin/dnf", "install", "-y", "--", package_path};
    } else if (std::filesystem::exists("/usr/bin/zypper")) {
        command = {"/usr/bin/zypper", "--non-interactive", "--no-gpg-checks",
                   "install", "--", package_path};
    } else {
        std::cerr << "[Updater] RPM updates require DNF or Zypper to resolve dependencies.\n";
        return false;
    }

    if (geteuid() != 0) command.insert(command.begin(), "pkexec");
    const int status = run_process(command);
    if (status != 0) {
        std::cerr << "[Updater] RPM installation failed (exit status " << status << ").\n";
        return false;
    }
    return true;
}

bool install_tar_update(const std::filesystem::path& executable,
                        const std::filesystem::path& extracted_root) {
    const auto install_root = executable.parent_path().parent_path();
    const auto parent = install_root.parent_path();
    std::string installed_version;
    if (!read_version_file(install_root / "share/TheMultiverse/VERSION", installed_version) ||
        installed_version != get_version() || !std::filesystem::is_directory(install_root)) {
        std::cerr << "[Updater] Could not verify this extracted installation.\n";
        return false;
    }
    if (access(parent.c_str(), W_OK) != 0) {
        std::cerr << "[Updater] The extracted installation is not writable by this user.\n";
        return false;
    }

    const std::string suffix = ".multiverse-update-" + std::to_string(getpid());
    const auto staged_root = parent / (install_root.filename().string() + suffix);
    const auto backup_root = parent / (install_root.filename().string() + ".backup-" +
                                       std::to_string(getpid()));
    std::error_code error;
    if (std::filesystem::exists(staged_root) || std::filesystem::exists(backup_root)) {
        std::cerr << "[Updater] A previous update staging directory already exists.\n";
        return false;
    }

    std::filesystem::copy(extracted_root, staged_root,
                          std::filesystem::copy_options::recursive, error);
    if (error) {
        std::error_code cleanup_error;
        std::filesystem::remove_all(staged_root, cleanup_error);
        std::cerr << "[Updater] Could not stage the extracted update: "
                  << error.message() << '\n';
        return false;
    }

    std::filesystem::rename(install_root, backup_root, error);
    if (error) {
        std::filesystem::remove_all(staged_root);
        std::cerr << "[Updater] Could not back up the current installation: "
                  << error.message() << '\n';
        return false;
    }
    std::filesystem::rename(staged_root, install_root, error);
    if (error) {
        std::error_code restore_error;
        std::filesystem::rename(backup_root, install_root, restore_error);
        std::filesystem::remove_all(staged_root);
        std::cerr << "[Updater] Could not install the update: " << error.message() << '\n';
        if (restore_error) {
            std::cerr << "[Updater] Could not restore the previous installation: "
                      << restore_error.message() << '\n';
        }
        return false;
    }

    std::filesystem::remove_all(backup_root, error);
    if (error) {
        std::cerr << "[Updater] Update installed, but could not remove backup "
                  << backup_root << ": " << error.message() << '\n';
    }
    return true;
}

void handle_linux_updates() {
    std::cout << "[Updater] Checking for updates...\n";
    TemporaryDirectory temporary_directory;
    if (!temporary_directory.valid()) {
        std::cerr << "[Updater] Could not create a private temporary directory.\n";
        return;
    }

    const std::string manifest_path = temporary_directory.path() + "/manifest.json";
    if (!download_file(MANIFEST_URL, manifest_path, true)) {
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

    const std::string latest_version = parse_json_value(manifest, "latest_version");
    const std::string release_notes = parse_json_value(manifest, "release_notes");
    unsigned int latest_parts[3];
    if (!parse_version(latest_version, latest_parts)) {
        std::cerr << "[Updater] The update manifest contains an invalid version; continuing offline.\n";
        return;
    }

    const int version_comparison = compare_versions(latest_version, get_version());
    if (version_comparison <= 0) {
        if (version_comparison == 0) {
            std::cout << "[Updater] Version check passed. Core build (v"
                      << get_version() << ") is active.\n\n";
        } else {
            std::cerr << "[Updater] The manifest version is older than this build; "
                         "ignoring it.\n";
        }
        clear_screen();
        return;
    }

    const auto executable = running_executable();
    const std::string platform = detect_linux_platform(executable);
    if (platform.empty()) {
        std::cerr << "[Updater] Automatic updates require an installed package or an "
                     "extracted Linux archive with its VERSION marker.\n";
        return;
    }

    const std::string platform_block = parse_json_object(manifest, platform);
    if (platform_block.empty()) {
        std::cerr << "[Updater] Update settings for " << platform
                  << " are missing from the manifest.\n";
        return;
    }
    const std::string download_url = parse_json_value(platform_block, "url");
    const std::string filename = parse_json_value(platform_block, "filename");
    if (!trusted_download_url(download_url) || !valid_download_filename(filename)) {
        std::cerr << "[Updater] The manifest contains invalid or untrusted package settings.\n";
        return;
    }

    std::cout << "\n=============================================\n"
              << "UPDATE AVAILABLE: New version v" << latest_version << " is ready!\n";
    if (!release_notes.empty()) std::cout << "Changelog: " << release_notes << '\n';
    std::cout << "=============================================\n"
              << "Would you like to download and install this update? (y/n): ";

    char choice = 'n';
    if (!(std::cin >> choice) || (choice != 'y' && choice != 'Y')) {
        clear_screen();
        return;
    }

    const std::string package_path = temporary_directory.path() + "/" + filename;
    std::cout << "[Updater] Downloading " << platform << " update...\n";
    if (!download_file(download_url, package_path)) {
        std::cerr << "[Updater] Update download failed; the installed version was not changed.\n";
        return;
    }

    if (platform == "ubuntu_deb") {
        if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".deb" ||
            !valid_update_package(package_path, latest_version)) return;
        std::cout << "[Updater] Starting the APT package installer. Authenticate if prompted.\n";
        const std::vector<std::string> install_command = geteuid() == 0
            ? std::vector<std::string>{"/usr/bin/apt", "install", "-y", "--", package_path}
            : std::vector<std::string>{"pkexec", "/usr/bin/apt", "install", "-y", "--", package_path};
        const int install_status = run_process(install_command);
        if (install_status != 0) {
            std::cerr << "[Updater] APT installation failed (exit status "
                      << install_status << ").\n";
            return;
        }
    } else if (platform == "rpm") {
        if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".rpm" ||
            !valid_rpm_update_package(package_path, latest_version)) return;
        std::cout << "[Updater] Starting the RPM package installer. Authenticate if prompted.\n";
        if (!install_rpm_update(package_path)) return;
    } else if (platform == "tar.gz") {
        if (filename.size() < 7 || filename.substr(filename.size() - 7) != ".tar.gz") {
            std::cerr << "[Updater] The archive filename is invalid.\n";
            return;
        }
        const auto extraction_directory =
            std::filesystem::path(temporary_directory.path()) / "extracted";
        std::error_code error;
        if (!std::filesystem::create_directory(extraction_directory, error) || error) {
            std::cerr << "[Updater] Could not create the archive extraction directory: "
                      << error.message() << '\n';
            return;
        }
        std::filesystem::path extracted_root;
        if (!safe_tar_archive(package_path, extraction_directory, latest_version, extracted_root) ||
            !install_tar_update(executable, extracted_root)) return;
    } else {
        std::cerr << "[Updater] Unsupported Linux update platform: " << platform << ".\n";
        return;
    }

    temporary_directory.cleanup();
    std::cout << "[Updater] Update installed successfully. Restart the application to use it.\n";
    std::exit(0);
}
#endif
}

#if defined(_WIN32)
void handle_windows_updates();
#endif

void handle_automatic_updates() {
#if defined(__linux__)
    handle_linux_updates();
#elif defined(_WIN32)
    handle_windows_updates();
#else
    std::cout << "[Updater] Automatic updates are not supported on this platform.\n\n";
#endif
}
