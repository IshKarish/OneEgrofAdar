#include "../Utilities/Utilities.h"

#include "../../Structs/WindowSettings.h"

std::string Utilities::CodepointToUtf8(const int key)
{
    {
        std::string result;
        
        if (key <= 0x7F)
        {
            result += static_cast<char>(key);
        }
        else if (key <= 0x7FF)
        {
            result += static_cast<char>(0xC0 | ((key >> 6) & 0x1F));
            result += static_cast<char>(0x80 | (key & 0x3F));
        }
        else if (key <= 0xFFFF)
        {
            result += static_cast<char>(0xE0 | ((key >> 12) & 0x0F));
            result += static_cast<char>(0x80 | ((key >> 6) & 0x3F));
            result += static_cast<char>(0x80 | (key & 0x3F));
        }
        else if (key <= 0x10FFFF)
        {
            result += static_cast<char>(0xF0 | ((key >> 18) & 0x07));
            result += static_cast<char>(0x80 | ((key >> 12) & 0x3F));
            result += static_cast<char>(0x80 | ((key >> 6) & 0x3F));
            result += static_cast<char>(0x80 | (key & 0x3F));
        }
        return result;
    } 
}

void Utilities::DrawTextWrapped(const std::string& text, int x, int y, int fontSize, Color color, int maxWidth)
{
    std::string line;
    int posY = y;

    for (char c : text) {
        std::string testLine = line + c;
        int textWidth = MeasureText(testLine.c_str(), fontSize);

        if (textWidth > maxWidth && c != '\n') {
            DrawText(line.c_str(), x, posY, fontSize, color);
            line = c; // start new line with current char
            posY += fontSize; // move down
        } else {
            line += c;
        }
    }

    if (!line.empty()) {
        DrawText(line.c_str(), x, posY, fontSize, color);
    }
}
