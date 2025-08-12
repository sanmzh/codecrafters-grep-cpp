#include <algorithm>
#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>

#include "Tokenizer.h"

bool matchChar(const char &input, const std::string_view &pattern) {
    std::cerr << "Matching using pattern: " << pattern << std::endl;
    return pattern.find(input) != std::string::npos;
}

bool notMatchChar(const char &input, const std::string_view &pattern) {
    return pattern.find(input) == std::string::npos;
}

bool matchDigit(const char &input) {
    return std::isdigit(input);
}

bool matchAlphaNumeric(const char &input) {
    return std::isalnum(input) || input == '_';
}

int matchTokens(std::string::const_iterator input, const std::string::const_iterator &end,
                std::vector<Token>::const_iterator tokens,
                const std::vector<Token>::const_iterator &tokensEnd);

// Returns how many characters of input were needed to match, -1 if there is no match
int matchToken(const std::string::const_iterator &input, const std::string::const_iterator &end, const Token &token) {
    const auto [type, quantifier, value, subTokens] = token;
    std::cerr << "= Matching " << *input << " with " << token << std::endl;
    switch (type) {
        case Token::LITERAL:
            return *input == value[0] ? 1 : -1;
        case Token::ALPHANUM:
            return matchAlphaNumeric(*input) ? 1 : -1;
        case Token::DIGIT:
            return matchDigit(*input) ? 1 : -1;
        case Token::GROUP:
            return matchChar(*input, value) ? 1 : -1;
        case Token::NEG_GROUP:
            return !matchChar(*input, value) ? 1 : -1;
        case Token::LINE_END:
            return -1;
        case Token::WILDCARD:
            return 1;
        case Token::LINE_START:
            return 0;
        case Token::COLLECTION:
            for (const auto &subToken: subTokens) {
                int candidate = matchTokens(input, end, subToken.begin(), subToken.end());
                if (candidate >= 0) return candidate;
                std::cerr << "= Matching " << *input << " with " << token << " - new try or no matches" << std::endl;
            }
            return -1;
        default:
            throw std::runtime_error("Unexpected token");
    }
}

// Returns how many characters of input were needed to match, -1 if there is no match
int matchTokens(std::string::const_iterator input, const std::string::const_iterator &end,
                std::vector<Token>::const_iterator tokens,
                const std::vector<Token>::const_iterator &tokensEnd) {
    const std::string::const_iterator inputBegin = input;
    while (tokens != tokensEnd) {
        const Token::Type type = tokens->type;
        const Token::Quantifier quantifier = tokens->quantifier;
        if (input >= end) {
            if (type == Token::LINE_END) {
                return 0;
            }
            while (tokens != tokensEnd) {
                if (tokens->quantifier != Token::Quantifier::ZERO_OR_ONE) {
                    return -1;
                }
                ++tokens;
            }
            return 0;
        }
        if (type == Token::LINE_START) {
            ++tokens;
            continue;
        }
        switch (quantifier) {
            case Token::ONCE: {
                int match = matchToken(input, end, *tokens);
                if (match < 0) return -1;
                input += match;
                break;
            }
            case Token::ONE_OR_MORE: {
                int nextMatch = matchToken(input, end, *tokens);
                if (nextMatch < 0) return -1;

                do {
                    input += nextMatch;
                    int candidate = matchTokens(input, end, tokens + 1, tokensEnd);
                    if (candidate >= 0) return (input - inputBegin) + candidate;
                    std::cerr << "= +-operator next try" << std::endl;
                    nextMatch = matchToken(input, end, *tokens);
                } while (nextMatch > 0 && input < end);
                return -1;
            }
            case Token::ZERO_OR_ONE: {
                int match = matchToken(input, end, *tokens);
                if (match > 0) {
                    input += match;
                    int candidate = matchTokens(input, end, tokens + 1, tokensEnd);
                    if (candidate >= 0) return (input - inputBegin) + candidate;
                    input -= match;
                }
                break;
            }
            case Token::ZERO_OR_MORE: {
                // 首先尝试匹配零次
                int candidate = matchTokens(input, end, tokens + 1, tokensEnd);
                if (candidate >= 0) return candidate;

                // 如果跳过不成功，尝试匹配一或多次
                int nextMatch = matchToken(input, end, *tokens);
                while (nextMatch > 0 && input < end) {
                    input += nextMatch;
                    candidate = matchTokens(input, end, tokens + 1, tokensEnd);
                    if (candidate >= 0) return (input - inputBegin) + candidate;
                    std::cerr << "= *-operator next try" << std::endl;
                    nextMatch = matchToken(input, end, *tokens);
                }
                return -1;
            }
            default: {
                throw std::runtime_error("Unexpected quantifier");
            }
        }
        ++tokens;
    }
    return (input - inputBegin);
}

bool matchTokens(const std::string::const_iterator &input, const std::string::const_iterator &end,
                 const std::unique_ptr<std::vector<Token> > &tokens) {
    return matchTokens(input, end, tokens->begin(), tokens->end()) >= 0;
}

bool processLine(const std::string& input_line, const std::unique_ptr<std::vector<Token> >& tokens) {
    bool lineMatches = false;

    if ((*tokens)[0].type == Token::LINE_START) {
        lineMatches = matchTokens(input_line.begin(), input_line.end(), tokens);
    }
    else {
        for (std::string::const_iterator it = input_line.begin(); it != input_line.end() && !lineMatches; ++it) {
            lineMatches = matchTokens(it, input_line.end(), tokens);
        }
    }

    if (lineMatches) {
        std::cout << input_line << std::endl;
    }

    return lineMatches;
}

bool processLineWithFilename(const std::string& input_line, const std::unique_ptr<std::vector<Token> >& tokens, const std::string& filename) {
    bool lineMatches = false;

    if ((*tokens)[0].type == Token::LINE_START) {
        lineMatches = matchTokens(input_line.begin(), input_line.end(), tokens);
    }
    else {
        for (std::string::const_iterator it = input_line.begin(); it != input_line.end() && !lineMatches; ++it) {
            lineMatches = matchTokens(it, input_line.end(), tokens);
        }
    }

    if (lineMatches) {
        std::cout << filename << ":" << input_line << std::endl;
    }

    return lineMatches;
}

bool searchDirectory(const std::string& path, const std::unique_ptr<std::vector<Token> >& tokens) {
    bool foundMatch = false;
    std::string input_line;

    try {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
            if (entry.is_regular_file()) {
                std::ifstream file(entry.path());
                if (!file.is_open()) {
                    std::cerr << "Failed to open file: " << entry.path() << std::endl;
                    continue;
                }

                while(std::getline(file, input_line)) {
                    if (processLineWithFilename(input_line, tokens, entry.path().string())) {
                        foundMatch = true;
                    }
                }

                file.close();
            }
        }
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Filesystem error" << e.what() << std::endl;
    }

    return foundMatch;
}

int main(int argc, char *argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cerr << "Input please:" << std::endl;

    if (argc < 3) {
        std::cerr << "Expected at least two arguments" << std::endl;
        return 1;
    }

    // 检查是否有 -r 标志
    bool recursive = false;
    int patternIndex = 2;
    int fileStartIndex = 3;

    if (std::string(argv[1]) == "-r") {
        recursive = true;
        patternIndex = 3;
        fileStartIndex = 4;
    }

    const std::string flag = argv[patternIndex - 1];
    const std::string pattern = argv[patternIndex];

    // First arg: Program path
    // Second arg: Flag
    // Third arg: pattern
    // Argc: argument count

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }


    const std::unique_ptr<std::vector<Token> > tokens = Tokenizer::tokenize(pattern);
    bool foundMatch = false;
    std::string input_line;


    if (argc == 3) {
        std::getline(std::cin, input_line);
        if (processLine(input_line, tokens)) {
            foundMatch = true;
        }
    }
    else {
        bool sigleFile = (argc == 4);
        if (sigleFile) {
            std::ifstream file(argv[fileStartIndex]);
            if (!file.is_open()) {
                std::cerr << "Failed to open file: " << argv[fileStartIndex] << std::endl;
                return 1;
            }
            while (std::getline(file, input_line)) {
                if (processLine(input_line, tokens)) {
                    foundMatch = true;
                }
            }
        }
        else {
           for (int i = fileStartIndex; i < argc; ++i) {
            const std::string path = argv[i];
            if (recursive) {
                foundMatch |= searchDirectory(path, tokens);
            }
            else {
                std::ifstream file(path);
                if (!file.is_open()) {
                    std::cerr << "Failed to open file: " << path << std::endl;
                    continue;
                }

                while (std::getline(file, input_line)) {
                    if (processLineWithFilename(input_line, tokens, path)) {
                        foundMatch = true;
                    }
                }

                file.close();
                }
            }
        }
    }

    return foundMatch ? 0 : 1;

    // bool result = false;

    // try {
    //     if ((*tokens)[0].type == Token::LINE_START) {
    //         result = matchTokens(input_line.begin(), input_line.end(), tokens);
    //     } else {
    //         for (std::string::const_iterator it = input_line.begin(); it != input_line.end() && !result; ++it) {
    //             std::cerr << "=== New try: starting at character: " << *it << std::endl;
    //             result = matchTokens(it, input_line.end(), tokens);
    //         }
    //     }
    // } catch (const std::exception &e) {
    //     std::cerr << "Error: " << e.what() << std::endl;
    //     return 1;
    // }

    // if (result) {
    //     std::cout << input_line << std::endl;
    //     return 0;
    // } else {
    //     return 1;
    // }
}