#include "FileUploader.h"

#include <fstream>
#include <iostream>
#include <raylib.h>
#include <sstream>

#include "Utilities.h"

void FileUploader::GetUserInput()
{
    int Key = GetCharPressed();

    if (Key) filePath.append(Utilities::CodepointToUtf8(Key));
    if (IsKeyPressed(KEY_BACKSPACE)) filePath.pop_back();

    Utilities::DrawTextWrapped(filePath, 10, 40, sizeof(filePath), DARKGRAY, 740);
}

std::string FileUploader::ReadTextFile()
{
    std::ifstream file(filePath);
    if (!file) throw std::runtime_error("Failed to open file");

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void FileUploader::TryGetTxtFile()
{
    std::cout << ReadTextFile() << std::endl;
}
