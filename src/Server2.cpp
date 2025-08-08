#include <iostream>
#include <string>
#include <cctype>
#include <unordered_map>
#include <vector>


enum class TokenType {
    Literal,        // 普通字符
    Digit,          // \d 数字
    Word,           // \w 字母
    CharacterGroup, // [] 字符组
    NegativeCharacterGroup, // [^] 否定字符组
    StartOfLine,    // ^ 行首锚点
    EndOfLine,      // $ 行尾锚点
};

struct Token {
    TokenType type;
    char value;     // 用于 Literal
    std::unordered_map<char, bool> char_group;      // 用于 []

    Token(TokenType type, char value = '\0') : type(type), value(value) { }
};

void print_tokens(const std::vector<Token>& tokens) {
    for (const auto& token : tokens) {
        std::cout << "Token type: ";
        switch (token.type) {
            case TokenType::Literal:
                std::cout << "Literal, value: " << token.value << std::endl;
                break;
            case TokenType::Digit:
                std::cout << "Digit" << std::endl;
                break;
            case TokenType::Word:
                std::cout << "Word" << std::endl;
                break;
            case TokenType::CharacterGroup:
                std::cout << "CharacterGroup" << std::endl;
                for (const auto& pair : token.char_group) {
                    std::cout << "Character: " << pair.first << ", included: " << (pair.second ? "true" : "false") << std::endl;
                }
                break;
            case TokenType::NegativeCharacterGroup:
                std::cout << "NegativeCharacterGroup" << std::endl;
                for (const auto& pair : token.char_group) {
                    std::cout << "Character: " << pair.first << ", included: " << (pair.second ? "true" : "false") << std::endl;
                }
                break;
            case TokenType::StartOfLine:
                std::cout << "StartOfLine" << std::endl;
                break;
            case TokenType::EndOfLine:
                std::cout << "EndOfLine" << std::endl;
                break;
            
        }
        std::cout << std::endl;
    }
}

/**
 * @class PatternTokenizer
 * @brief 一个用于将模式字符串转换为标记(Token)的类
 */
class PatternTokenizer {
public:
    /**
     * @brief 将模式字符串转换为标记(Token)序列
     * @param pattern 输入的模式字符串
     * @return std::vector<Token> 返回解析后的标记序列
     */
    static std::vector<Token> tokenize(const std::string& pattern) {
        std::vector<Token> tokens;

        for (size_t i = 0; i < pattern.length(); ++i) {
            if (pattern[i] == '\\') {
                // 转义字符
                if (i + 1 >= pattern.length()) {
                    // 如果是最后一个字符，则当作普通字符处理
                    tokens.emplace_back(TokenType :: Literal, '\\');
                    continue;
                }

                char next_char = pattern[i + 1];
                ++i;        // 跳过转义字符
                
                if (next_char == 'd') {
                    tokens.emplace_back(TokenType :: Digit);
                }
                else if (next_char == 'w') {
                    tokens.emplace_back(TokenType :: Word);
                }
                else {
                    tokens.emplace_back(TokenType :: Literal, next_char);
                }
            }
            else if (pattern[i] == '[') {
                // 字符组
                size_t closing_bracket_pos = pattern.find(']', i);
                if (closing_bracket_pos == std::string::npos) {
                    tokens.emplace_back(TokenType :: Literal, '[');
                    continue;
                }

                bool negative = (i + 1 < pattern.length() && pattern[i + 1] == '^');
                size_t chars_start_pos = negative ? i + 2 : i + 1;
                std::string chars = pattern.substr(chars_start_pos, closing_bracket_pos - chars_start_pos);

                Token token(negative ? TokenType :: NegativeCharacterGroup : TokenType :: CharacterGroup);

                // 初始化字符组映射
                for (char c = 0; c < 127; ++c) { // ASCII
                    token.char_group[c] = (chars.find(c) != std::string::npos);    
                }

                tokens.push_back(token);
                i = closing_bracket_pos;
            }
            else if (i == 0 && pattern[i] == '^') {
                // 行首锚点
                tokens.emplace_back(TokenType :: StartOfLine);
            }
            else if (i == pattern.length() - 1 && pattern[i] == '$') {
                // 行尾锚点
                tokens.emplace_back(TokenType :: EndOfLine);
            }
            else {
                // 普通字符
                tokens.emplace_back(TokenType :: Literal, pattern[i]);
            }

        }
        // print_tokens(tokens);   // DEBUG
        return tokens;
        
    }
};


/**
 * PatternMatcher类用于实现模式匹配功能，能够根据给定的模式字符串在输入文本中查找匹配项
 */
class PatternMatcher {
private:
    // 存储分词后的标记集合
    // 这些标记用于后续的模式匹配操作
    std::vector<Token> tokens_;

    // bool match_token(const Token& token, char c) const {
    //     switch (token.type) {
    //         case TokenType :: Literal:
    //             return token.value == c;
    //         case TokenType :: Digit:
    //             return std::isdigit(c);
    //         case TokenType :: Word:
    //             return (std::isalnum(c) || c == '_');
    //         case TokenType :: CharacterGroup:
    //             return token.char_group.at(c);
    //         case TokenType :: NegativeCharacterGroup:
    //             return !token.char_group.at(c);
    //         default:
    //             return false;
    //     }
    // }

    bool match_token(const Token& token, char c) const {
    std::cout << "Matching token type: ";
    switch (token.type) {
        case TokenType::Literal:
            std::cout << "Literal, value: " << token.value << " with char: " << c << std::endl;
            return token.value == c;
        case TokenType::Digit:
            std::cout << "Digit with char: " << c << " (isdigit: " << std::isdigit(c) << ")" << std::endl;
            return std::isdigit(c);
        case TokenType::Word:
            std::cout << "Word with char: " << c << " (isalnum: " << std::isalnum(c) << ")" << std::endl;
            return (std::isalnum(c) || c == '_');
        case TokenType::CharacterGroup:
            std::cout << "CharacterGroup with char: " << c << " (in group: " << token.char_group.at(c) << ")" << std::endl;
            return token.char_group.at(c);
        case TokenType::NegativeCharacterGroup:
            std::cout << "NegativeCharacterGroup with char: " << c << " (not in group: " << !token.char_group.at(c) << ")" << std::endl;
            return !token.char_group.at(c);
        default:
            std::cout << "Unknown token type" << std::endl;
            return false;
    }
}


    bool match_at_position(std::string_view input, size_t pos) const {
        // 计算实际需要占用的字符数量（不包括不占用字符的 token ， 如StartOfLine）
        size_t actual_token_size = 0;
        for (const auto& token : tokens_) {
            if (token.type != TokenType :: StartOfLine && token.type != TokenType :: EndOfLine) {
                ++actual_token_size;
            }
        }

        if (pos + actual_token_size > input.size()) {
            return false;
        }

        size_t input_offset = 0;
        for (size_t i = 0; i < tokens_.size(); ++i) {
            if (tokens_[i].type == TokenType :: StartOfLine) {
                // 如果是行首锚点，确保当前位置是字符串的开头
                if (pos != 0) {
                    return false;
                }

                // 不增加 input_offset，因为 StartOfLine 不占用字符
                continue;  // 跳过行首锚点，继续匹配下一个标记
            }
            else if (tokens_[i].type == TokenType :: EndOfLine) {
                // 如果是行尾锚点，确保当前位置是字符串的末尾
                if (pos + input_offset != input.size()) {
                    return false;
                }

                // 不增加 input_offset，因为 EndOfLine 不占用字符
                continue;  // 跳过行尾锚点，继续匹配下一个标记
            }

            // 使用 input_offset 而不是 i 计算当前位置的字符
            if (!match_token(tokens_[i], input[pos + input_offset])) {
                return false;
            }

            ++input_offset;     // 只有占用字符的 token 才增加 input_offset
        }

        return true;
    }

public:
    PatternMatcher(const std::string& pattern) : tokens_(PatternTokenizer::tokenize(pattern)) { }

    bool match(std::string_view input) const {
        // 检查是否以行首锚点开头
        bool starts_with_anchor = !tokens_.empty() && tokens_[0].type == TokenType :: StartOfLine;
        if (starts_with_anchor) {
            // 如果以行首锚点开头，则从字符串的开头开始匹配
            return match_at_position(input, 0);
        }
        else {
            for (size_t i = 0; i <= input.length() - tokens_.size(); ++i) {
                if (match_at_position(input, i)) {
                    return true;
                }
            }
        }

        return false;
    }
};

int main(int argc, char* argv[])
{
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string flag = argv[1];
    std::string pattern = argv[2]; 
    
    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    // 创建模式匹配器
    PatternMatcher matcher(pattern);

    std::string input_line;
    std::getline(std::cin, input_line);

    try {
        if (matcher.match(input_line)) {
            return 0;       
        }
        else {
            return 1;
        }
    }
    catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}