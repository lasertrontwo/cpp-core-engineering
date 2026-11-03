#include "lexer.h"
#include <cctype>
#include <stdexcept>

Token::Token(TokenType type, int value) {
    this->type = type;
    this->value = value;
}

Lexer::Lexer(const std::string& input) {
    text = input;
    pos = 0;

    if (text.empty()) {
        currentchar = '\0';
    } else {
        currentchar = text[pos];
    }
}

void Lexer::advance() {
    pos++;

    if (pos >= text.length()) {
        currentchar = '\0';
    } else {
        currentchar = text[pos];
    }
}

int Lexer::makenumber() {
    std::string numberString = "";

    while (currentchar != '\0' && std::isdigit(currentchar)) {
        numberString += currentchar;
        advance();
    }

    return std::stoi(numberString);
}

std::vector<Token> Lexer::getTokens() {
    std::vector<Token> tokens;

    while (currentchar != '\0') {
        if (std::isspace(currentchar)) {
            advance();
        }
        else if (std::isdigit(currentchar)) {
            int number = makenumber();
            tokens.push_back(Token(TokenType::NUMBER, number));
        }
        else if (currentchar == '+') {
            tokens.push_back(Token(TokenType::PLUS));
            advance();
        }
        else if (currentchar == '-') {
            tokens.push_back(Token(TokenType::MINUS));
            advance();
        }
        else if (currentchar == '*') {
            tokens.push_back(Token(TokenType::MUL));
            advance();
        }
        else if (currentchar == '/') {
            tokens.push_back(Token(TokenType::DIV));
            advance();
        }
        else if (currentchar == '(') {
            tokens.push_back(Token(TokenType::LPAREN));
            advance();
        }
        else if (currentchar == ')') {
            tokens.push_back(Token(TokenType::RPAREN));
            advance();
        }
        else {
            throw std::runtime_error("Invalid character found in source code");
        }
    }

    tokens.push_back(Token(TokenType::END));
    return tokens;
}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::NUMBER:
            return "NUMBER";
        case TokenType::PLUS:
            return "PLUS";
        case TokenType::MINUS:
            return "MINUS";
        case TokenType::MUL:
            return "MUL";
        case TokenType::DIV:
            return "DIV";
        case TokenType::LPAREN:
            return "LPAREN";
        case TokenType::RPAREN:
            return "RPAREN";
        case TokenType::END:
            return "END";
        default:
            return "UNKNOWN";
    }
}