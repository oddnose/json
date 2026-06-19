#pragma once

#include "lexer.hpp"
#include <map>
#include <variant>

enum JsonType 
{
	Object,
	Array,
	StringVal,
	NumberVal,
	BoolVal,
	NullVal
};

struct JsonNode
{
	JsonType type;
	std::variant<
		std::string,
		int,
		std::map<std::string, JsonNode>,
		bool,
    std::vector<JsonNode>
	> data;
};

JsonNode parse(std::vector<Token> tokens);
