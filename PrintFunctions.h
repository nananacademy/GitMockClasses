#pragma once
#include <memory>
#include <string>
class FHead;

void PrintHistory(std::shared_ptr<FHead> InHead);

std::string Colorize(const std::string& InText, const char* InColor, int InWidth);