#pragma once
#include <string>

class FileUploader
{
    std::string filePath;

public:
    void GetUserInput();

    std::string ReadTextFile();

    bool SendEmail(const std::string& toEmail, const std::string& body);
};
