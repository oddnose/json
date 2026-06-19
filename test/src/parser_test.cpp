#include <gtest/gtest.h>
#include "lexer.hpp"
#include "parser.hpp"

TEST(ParserTest, parse_test)
{
	std::string json_string = "{\
		\"first_name\": \"John\",\
		\"last_name\": \"Smith\"\
	}";

	std::vector<Token> tokens = {
		{LeftBrace, "{"},
		{String, "first_name"}, {Colon, ":"}, {String, "John"}, {Comma, ","},
		{String, "last_name"}, {Colon, ":"}, {String, "Smith"},
		{RightBrace, "{"}
	};
	JsonNode node = parse(tokens);

	ASSERT_EQ(node.type, JsonType::Object);
	auto data = std::get<std::map<std::string, JsonNode>>(node.data);

	ASSERT_TRUE(data.contains("first_name"));
	JsonNode first_name = data["first_name"];
	ASSERT_EQ(std::get<std::string>(first_name.data), "John");

	ASSERT_TRUE(data.contains("last_name"));
	JsonNode last_name = data["last_name"];
	ASSERT_EQ(std::get<std::string>(last_name.data), "Smith");
}

TEST(ParserTest, wikipedia_json)
{
	std::string json_string = "{\
		\"first_name\": \"John\",\
		\"last_name\": \"Smith\",\
		\"is_alive\": true,\
		\"age\": 27,\
		\"address\": {\
			\"street_address\": \"21 2nd Street\",\
			\"city\": \"New York\",\
			\"state\": \"NY\",\
			\"postal_code\": \"10021-3100\"\
		},\
		\"phone_numbers\": [\
			{\
				\"type\": \"home\",\
				\"number\": \"212 555-1234\"\
			},\
			{\
				\"type\": \"office\",\
				\"number\": \"646 555-4567\"\
			}\
		],\
		\"children\": [\
			\"Catherine\",\
			\"Thomas\",\
			\"Trevor\"\
		],\
		\"spouse\": null\
	}";

	std::vector<Token> tokens = tokenize_json(json_string);

	JsonNode node = parse(tokens);

}

