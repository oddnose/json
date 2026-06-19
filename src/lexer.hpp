#pragma once

#include <string>
#include <vector>

enum TokenType 
{
	LeftBrace,
	RightBrace,
	Comma,
	Colon,
	LeftBracket,
	RightBracket,
	String,
	Number,
	True,
	False,
	Null
};

struct Token 
{
	TokenType type;
	std::string value;

};

std::vector<Token> tokenize_json(std::string json_string);
