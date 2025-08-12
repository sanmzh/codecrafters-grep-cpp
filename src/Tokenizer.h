#ifndef TOKENIZER_H
#define TOKENIZER_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

/**
 * @brief Token结构体，表示词法分析后的词法单元
 */
struct Token {
    // Token类型枚举
    enum Type { 
        LITERAL,     // 字面量
        DIGIT,       // 数字
        ALPHANUM,    // 字母数字与下划线
        GROUP,       // 分组
        NEG_GROUP,   // 否定分组
        LINE_START,  // 行开始
        LINE_END,    // 行结束
        WILDCARD,    // 通配符
        COLLECTION   // 集合
    };
    
    // 量词枚举
    enum Quantifier { 
        ONCE,         // 出现一次
        ZERO_OR_ONE,  // 出现0次或1次
        ONE_OR_MORE,   // 出现1次或多次
        ZERO_OR_MORE    // 出现0次或多次
    };

    Type type;                                    // Token类型
    Quantifier quantifier = ONCE;                 // 量词，默认为ONCE
    std::string value;                           // 值，仅用于LITERAL和GROUP/NEG_GROUP类型
    std::vector<std::vector<Token>> subTokens;    // 子Token，仅用于COLLECTION类型

    // 构造函数1：仅指定类型
    explicit Token(const Type type) : type(type) {}
    
    // 构造函数2：指定类型和量词
    explicit Token(const Type type, const Quantifier quantifier) : type(type), quantifier(quantifier) {}
    
    // 构造函数3：指定类型和值
    explicit Token(const Type type, std::string  value) : type(type), value(std::move(value)) {}
    
    // 构造函数4：指定类型、量词和值
    explicit Token(const Type type, const Quantifier quantifier, std::string  value) : type(type), quantifier(quantifier), value(std::move(value)) {}
    
    // 构造函数5：指定类型和子Token
    explicit Token(const Type type, std::vector<std::vector<Token>> subTokens) : type(type), subTokens(std::move(subTokens)) {}
    
    // 构造函数6：指定类型、量词和子Token
    explicit Token(const Type type, const Quantifier quantifier, std::vector<std::vector<Token>> subTokens) : type(type), quantifier(quantifier), subTokens(std::move(subTokens)) {}
};

// 输出流运算符重载，用于打印Token信息
std::ostream& operator << (std::ostream& os, const Token& token);

// 将Token类型转换为字符串
const char* tokenTypeToString(Token::Type type);

// 将量词类型转换为字符串
const char* quantifierToString(Token::Quantifier quantifier);

/**
 * @brief Tokenizer 类，用于将输入的字符串进行词法分析，生成Token序列
 */
class Tokenizer {
    public:
    /**
     * @brief 静态成员函数，对输入的字符串进行词法分析
     * @param input 需要进行词法分析的输入字符串
     * @return 返回一个包含Token的vector智能指针，每个Token代表一个词法单元
     */
    static std::unique_ptr<std::vector<Token>> tokenize(const std::string &input);
};



#endif //TOKENIZER_H
