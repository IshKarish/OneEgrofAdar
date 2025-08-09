#pragma once
#include <string>

class FileUploader
{
    std::string filePath;

public:
    static void GetUserInput();
    static std::string ReadTextFile();
};
