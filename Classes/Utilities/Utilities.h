#pragma once
#include <raylib.h>
#include <string>

struct WindowSettings;

class Utilities
{
public:
    static std::string CodepointToUtf8(int key);
    static void DrawTextWrapped(const std::string& text, int x, int y, int fontSize, Color color, int maxWidth);
    static bool IsNumeric(const std::string& str);
    static int StringToInt(const std::string& str);
};
