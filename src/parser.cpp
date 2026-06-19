#include "parser.hpp"
#include <map>
#include <stdexcept>
#include <iostream>

JsonNode create_json_object(std::vector<Token> tokens, int* pos);

JsonNode create_json_array(std::vector<Token> tokens, int* pos)
{
	std::cout << "Creating json array" << std::endl;
	JsonNode array;
	array.type = JsonType::Array;

	std::vector<JsonNode> value_arr;
	
	while (*pos < tokens.size()) {
		if (tokens[*pos].type == TokenType::RightBracket) {
			(*pos)++;
			array.data = value_arr;
			return array;
		}

		JsonNode value;

		switch (tokens[*pos].type) {
			case String: {
				value.type = JsonType::StringVal;
				value.data = tokens[*pos].value;
				(*pos)++;
				break;
			}
			case Number: {
				value.type = JsonType::NumberVal;
				value.data = std::stoi(tokens[*pos].value);
				(*pos)++;
				break;
			}
			case True: {
				value.type = JsonType::BoolVal;
				value.data = true;
				(*pos)++;
				break;
			}
			case False: {
				value.type = JsonType::BoolVal;
				value.data = false;
				(*pos)++;
				break;
			}
			case Null: {
				value.type = JsonType::NullVal;
				(*pos)++;
				break;
			}
			case LeftBrace: {
				(*pos)++;
				value = create_json_object(tokens, pos);
				break;
			}
			case LeftBracket: {
				(*pos)++;
				value = create_json_array(tokens, pos);
				break;
			}

			case RightBrace:
			case Comma:
			case Colon:
			case RightBracket:
				throw std::runtime_error("Invalid json string, unexpected token");
		}
		value_arr.push_back(value);
		if (tokens[*pos].type == TokenType::Comma) {
			(*pos)++;
		}
	}

	throw std::runtime_error("Invalid json string");
}

JsonNode create_json_object(std::vector<Token> tokens, int* pos) 
{
	std::cout << "Creating json object" << std::endl;
	JsonNode object;
	object.type = JsonType::Object;
	std::map<std::string, JsonNode> value_map;

	while (*pos < tokens.size()) {
		if (tokens[*pos].type == TokenType::RightBrace) {
			(*pos)++;
			object.data = value_map;
			return object;
		}
		if (tokens[*pos].type == TokenType::String && tokens[*pos + 1].type == TokenType::Colon) {
			std::string key = tokens[*pos].value;
			JsonNode value;
			(*pos) += 2;

			switch (tokens[*pos].type) {
				case String: {
					value.type = JsonType::StringVal;
					value.data = tokens[*pos].value;
					break;
				}
				case Number: {
					value.type = JsonType::NumberVal;
					value.data = std::stoi(tokens[*pos].value);
					break;
				}
				case True: {
					value.type = JsonType::BoolVal;
					value.data = true;
					break;
				}
				case False: {
					value.type = JsonType::BoolVal;
					value.data = false;
					break;
				}
				case Null: {
					value.type = JsonType::NullVal;
					break;
				}
				case LeftBrace: {
					(*pos)++;
					value = create_json_object(tokens, pos);
					break;
				}
				case LeftBracket: {
					(*pos)++;
					value = create_json_array(tokens, pos);
					break;
				}

				case RightBrace:
				case Comma:
				case Colon:
				case RightBracket:
					throw std::runtime_error("Invalid json string, unexpected token"); 
			}
			std::cout << "Added key: " << key << "\n";
			value_map[key] = value;
			(*pos)++;
			if (tokens[*pos].type == TokenType::Comma) {
				(*pos)++;
			}
		}
	}

	throw std::runtime_error("Invalid json string");
}

JsonNode parse(std::vector<Token> tokens) 
{
	int pos = 0;
	while (pos < tokens.size()) {
		if (tokens[pos].type == TokenType::LeftBrace) {
			pos++;
			JsonNode node = create_json_object(tokens, &pos);
			pos++;
			if (pos < tokens.size() - 1) {
				throw std::runtime_error("Invalid json string, " + std::to_string(tokens.size() - 1 - pos) + " tokens remaining");
			}
			return node;
		}
	}

	throw std::runtime_error("Invalid json string"); 
}
