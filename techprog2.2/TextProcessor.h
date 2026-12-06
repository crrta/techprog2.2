#pragma once
#include <iostream>
#include <string>

class TextProcessor {
public:
    TextProcessor();
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    void reverseThreeSentences(const std::string& inPath, std::ostream& out);
};