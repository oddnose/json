#include <iostream>
#include <map>
#include <set>
#include "lexer.hpp"

std::set<char> whitespace_chars = {' ', '\n', '\t', '\0'};
std::map<char, TokenType> token_chars = {
	{'{', LeftBrace},
	{'}', RightBrace},
	{',', Comma},
	{':', Colon},
	{'[', LeftBracket},
	{']', RightBracket},
};

std::vector<Token> tokenize_json(std::string json_string)
{
	std::cout << json_string << "\n";

	std::vector<Token> tokens;

	int pos = 0;
	while (pos <= json_string.size()) {
		if (whitespace_chars.contains(json_string[pos])) {
			pos++;
			continue;
		}

		Token token;

		if (token_chars.contains(json_string[pos])) {
			token.type = token_chars[json_string[pos]];
			token.value.push_back(json_string[pos]);
			tokens.push_back(token);
			pos++;
			continue;
		}

		//String
		if (json_string[pos] == '"') {
			std::string result;
			while (json_string[++pos] != '"') {
				if (json_string[pos] == '\\') { //next character is escaped
					result += json_string[pos++];
				}
				result += json_string[pos];
			}
			token.type = String;
			token.value = result;
			tokens.push_back(token);
			pos++;
			continue;
		}

		//Number
		if (std::isdigit(json_string[pos])) {
			std::string result;
			while (json_string[pos] != ',') {
				result += json_string[pos];
				pos++;
			}
			token.type = Number;
			token.value = result;
			tokens.push_back(token);
			continue;
		}

		//Boolean
		if (json_string.substr(pos).starts_with("true")) {
			token.type = True;
			token.value = "true";
			tokens.push_back(token);
			pos += 4;
			continue;
		}
		if (json_string.substr(pos).starts_with("false")) {
			token.type = False;
			token.value = "false";
			tokens.push_back(token);
			pos += 5;
			continue;
		}

		//Null
		if (json_string.substr(pos).starts_with("null")) {
			token.type = Null;
			token.value = "null";
			tokens.push_back(token);
			pos += 4;
			continue;
		}

		printf("not found: %c(%d)", json_string[pos], json_string[pos]);
		pos++;

	}
	return tokens;

};
