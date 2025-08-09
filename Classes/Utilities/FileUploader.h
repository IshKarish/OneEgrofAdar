#pragma once
#include <functional>
#include <string>

class FileUploader
{
    std::string filePath;

public:
    void GetUserInput();
    std::string ReadTextFile();

    // std functions
    std::function<void()> on_upload_failed;
};
