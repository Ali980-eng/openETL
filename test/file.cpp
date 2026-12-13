#include "etl/file.hpp"
#include "cformat/test.h"
#include <chrono>
#include <filesystem>

TEST_MAIN(etl_file);

    const auto unique_id = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto directory = std::filesystem::temp_directory_path() /
                           ("openetl_file_test_" + std::to_string(unique_id));
    std::filesystem::create_directories(directory);

    etl::file files;
    files.change_directory(directory.string());
    TEST_ASSERT(!files.exists("sample.txt"));
    files.create("sample.txt");
    TEST_ASSERT(files.exists("sample.txt"));
    files.append("sample.txt", "first line");
    files.append("sample.txt", "second line");
    TEST_ASSERT(files.read("sample.txt") == "first line\nsecond line\n");
    files.remove("sample.txt");
    TEST_ASSERT(!files.exists("sample.txt"));

    bool missing_file_rejected = false;
    try
    {
        (void)files.read("missing.txt");
    }
    catch (const std::runtime_error &)
    {
        missing_file_rejected = true;
    }
    TEST_ASSERT(missing_file_rejected);
    std::filesystem::remove_all(directory);

TEST_EXIT(true)