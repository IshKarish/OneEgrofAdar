#pragma once

#include <string>

class EmailSender
{
public:
    static bool SendEmail(const std::string &toEmail, const std::string &body);
};