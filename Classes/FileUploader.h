#pragma once
#include <string>

class FileUploader
{
    std::string filePath;

    std::string ReadTextFile();

public:
    void GetUserInput();
    void TryGetTxtFile();
};
