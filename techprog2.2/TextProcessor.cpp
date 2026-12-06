#include "TextProcessor.h"
#include "Exceptions.h"
#include <fstream>
#include <sstream>

TextProcessor::TextProcessor() {
    std::cout << "[TextProcessor] конструктор без параметров, this=" << (void*)this << "\n";
}
TextProcessor::TextProcessor(const TextProcessor&) {
    std::cout << "[TextProcessor] конструктор копирования, this=" << (void*)this << "\n";
}
TextProcessor::~TextProcessor() {
    std::cout << "[TextProcessor] деструктор, this=" << (void*)this << "\n";
}

void TextProcessor::reverseThreeSentences(const std::string& inPath, std::ostream& out) {
    std::ifstream in(inPath);
    if (!in.is_open()) throw FileOpenError(inPath);

    std::stringstream buf;
    buf << in.rdbuf();
    std::string text = buf.str();

    std::string sentences[3];
    int count = 0;
    std::string cur;
    for (char c : text) {
        cur += c;
        if (c == '.' || c == '!' || c == '?') {
            size_t start = cur.find_first_not_of(" \t\r\n");
            if (start != std::string::npos && count < 3)
                sentences[count++] = cur.substr(start);
            cur.clear();
            if (count == 3) break;
        }
    }
    if (count == 0) throw NotFoundError("в файле нет предложений");

    out << "Предложения в обратном порядке:\n";
    for (int i = count - 1; i >= 0; --i) out << sentences[i] << "\n";
}