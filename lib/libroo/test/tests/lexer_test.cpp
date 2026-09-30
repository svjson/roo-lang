
#include <string>
#include <vector>

#include <roo/exception.h>
#include <roo/lexer.h>

#include <gmock/gmock-matchers.h>
#include <gtest/gtest-message.h>
#include <gtest/gtest-test-part.h>
#include <gtest/gtest_pred_impl.h>

Roo::Lexer lexer;

typedef Roo::TokenSymbol sym;
typedef Roo::Token tkn;

using namespace ::testing;

TEST(Lexer, parse_single_symbol)
{
  // Given
  std::string input = "macaroni";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SYMBOL, "macaroni")));
}

TEST(Lexer, parse_symbol_starting_with_a_number)
{
  auto symbols = lexer.read_symbols("123abc");

  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SYMBOL, "123abc")));
}

TEST(Lexer, parse_approximate_equality_symbol)
{
  for (const std::string name : {"~=", "roo/~="})
  {
    for (const std::string suffix : {"", " ", "\n", "; comment"})
    {
      EXPECT_THAT(lexer.read_symbols(name + suffix), ElementsAre(sym(tkn::SYMBOL, name)));
    }
    EXPECT_THAT(lexer.read_symbols("(" + name + "[1][2])"),
                ElementsAre(sym(tkn::LPAREN, "("), sym(tkn::SYMBOL, name),
                            sym(tkn::LBRACKET, "["), sym(tkn::NUMBER, "1"),
                            sym(tkn::RBRACKET, "]"), sym(tkn::LBRACKET, "["),
                            sym(tkn::NUMBER, "2"), sym(tkn::RBRACKET, "]"),
                            sym(tkn::RPAREN, ")")));
  }
  EXPECT_THAT(lexer.read_symbols("'~="),
              ElementsAre(sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "~=")));
}

TEST(Lexer, parse_quoted_symbol_starting_with_a_number)
{
  auto symbols = lexer.read_symbols("'1");

  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "1")));
}

TEST(Lexer, parse_single_symbol_with_gt_and_lt)
{
  // Given
  std::string input = "m<a>c";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SYMBOL, "m<a>c")));
}

TEST(Lexer, parse_single_symbol_with_colon_in_body)
{
  // Given
  std::string input = "window:focus-within";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SYMBOL, "window:focus-within")));
}

TEST(Lexer, parse_single_number_in_hexadecimal_format)
{
  // Given
  std::string input = "0x0f";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::NUMBER, "15")));
}

TEST(Lexer, parse_simple_form)
{
  // Given
  std::string input = "(trait 'UNOBSERVABLE)";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "trait"),
                          sym(tkn::SQUOT, "'"),
                          sym(tkn::SYMBOL, "UNOBSERVABLE"),
                          sym(tkn::RPAREN, ")")));
}

TEST(Lexer, parse_quoted_symbol_with_colon_in_body)
{
  // Given
  std::string input = "'window:focus-within";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "window:focus-within")));
}

TEST(Lexer, parse_form_with_string)
{
  // Given
  std::string input = "(actor-stereotype \"maggot\")";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "actor-stereotype"),
                          sym(tkn::STRING, "maggot"),
                          sym(tkn::RPAREN, ")")));
}

TEST(Lexer, parse_form_with_map)
{
  // Given
  std::string input =
    "(interaction {:trigger (action-trigger 'SEARCH) :reactions \"bogus\"})";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "interaction"),
                          sym(tkn::LCURLY, "{"),
                          sym(tkn::KEYWORD, "trigger"),
                          sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "action-trigger"),
                          sym(tkn::SQUOT, "'"),
                          sym(tkn::SYMBOL, "SEARCH"),
                          sym(tkn::RPAREN, ")"),
                          sym(tkn::KEYWORD, "reactions"),
                          sym(tkn::STRING, "bogus"),
                          sym(tkn::RCURLY, "}"),
                          sym(tkn::RPAREN, ")")));
}

TEST(Lexer, parse_keyword_with_namespace_and_colon_in_identifier)
{
  // Given
  std::string input = ":ui/menu-item:focus";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::KEYWORD, "ui/menu-item:focus")));
}

TEST(Lexer, parse_keyword_with_dot_in_identifier)
{
  // Given
  std::string input = ":ui/button.primary";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::KEYWORD, "ui/button.primary")));
}

TEST(Lexer, parse_map_with_char_key)
{
  // Given
  std::string input = "{'A' \"Alpha\" 'B' \"Beta\"}";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LCURLY, "{"),
                          sym(tkn::CHAR, "A"),
                          sym(tkn::STRING, "Alpha"),
                          sym(tkn::CHAR, "B"),
                          sym(tkn::STRING, "Beta"),
                          sym(tkn::RCURLY, "}")));
}

TEST(Lexer, parse_semicolon_char)
{
  // Given
  std::string input = "';'";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::CHAR, ";")));
}

TEST(Lexer, parse_escaped_apostrophe_char)
{
  // Given
  std::string input = R"('\'')";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::CHAR, "'")));
}

TEST(Lexer, parse_escaped_backslash_char)
{
  // Given
  std::string input = R"('\\')";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::CHAR, "\\")));
}

TEST(Lexer, parse_form_with_lists_vector_and_map)
{
  // Given
  std::string input = "(actor-stereotype {:name (name \"Test\") :traits [(marker-trait "
                      "'UNOBSERVABLE)(marker-trait 'NPC)]})";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "actor-stereotype"),
                          sym(tkn::LCURLY, "{"),
                          sym(tkn::KEYWORD, "name"),
                          sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "name"),
                          sym(tkn::STRING, "Test"),
                          sym(tkn::RPAREN, ")"),
                          sym(tkn::KEYWORD, "traits"),
                          sym(tkn::LBRACKET, "["),
                          sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "marker-trait"),
                          sym(tkn::SQUOT, "'"),
                          sym(tkn::SYMBOL, "UNOBSERVABLE"),
                          sym(tkn::RPAREN, ")"),
                          sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "marker-trait"),
                          sym(tkn::SQUOT, "'"),
                          sym(tkn::SYMBOL, "NPC"),
                          sym(tkn::RPAREN, ")"),
                          sym(tkn::RBRACKET, "]"),
                          sym(tkn::RCURLY, "}"),
                          sym(tkn::RPAREN, ")")));
}

TEST(Lexer, parse_bare_string)
{
  // Given
  std::string input = "\"a string\"";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::STRING, "a string")));
}

TEST(Lexer, parse_bare_string_with_escaped_quote)
{
  // Given
  std::string input = R"("the \"REAL\" deal")";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::STRING, "the \"REAL\" deal")));
}

TEST(Lexer, parse_bare_string_with_common_escapes)
{
  // Given
  std::string input = R"("line 1\nline 2\t\"quoted\"\\tail")";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::STRING, "line 1\nline 2\t\"quoted\"\\tail")));
}

TEST(Lexer, parse_bare_string_with_semicolon)
{
  // Given
  std::string input = R"(";")";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::STRING, ";")));
}

TEST(Lexer, parse_bare_string_starting_with_semicolon)
{
  // Given
  std::string input = R"("; message")";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::STRING, "; message")));
}

TEST(Lexer, parse_bare_string_containing_semicolon_in_sentence)
{
  // Given
  std::string input = R"("This sentence has two clauses; both should parse.")";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(
    symbols,
    ElementsAre(sym(tkn::STRING, "This sentence has two clauses; both should parse.")));
}

TEST(Lexer, vector_of_numbers)
{
  // Given
  std::string input = "[2 1 0 -1 -2 4.5]";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::NUMBER, "2"),
                          sym(tkn::NUMBER, "1"),
                          sym(tkn::NUMBER, "0"),
                          sym(tkn::NUMBER, "-1"),
                          sym(tkn::NUMBER, "-2"),
                          sym(tkn::NUMBER, "4.5"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, vector_of_numbers_including_hexadecimal)
{
  // Given
  std::string input = "[2 1 0x0f 2]";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::NUMBER, "2"),
                          sym(tkn::NUMBER, "1"),
                          sym(tkn::NUMBER, "15"),
                          sym(tkn::NUMBER, "2"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, vector_of_numbers_with_hexadecimal_at_endl)
{
  // Given
  std::string input = "[2 1 0x0f]";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::NUMBER, "2"),
                          sym(tkn::NUMBER, "1"),
                          sym(tkn::NUMBER, "15"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, negative_number_at_end_of_vector)
{
  // Given
  std::string input = "[2 1 0 -1]";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::NUMBER, "2"),
                          sym(tkn::NUMBER, "1"),
                          sym(tkn::NUMBER, "0"),
                          sym(tkn::NUMBER, "-1"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, negative_numbers_at_end_of_input)
{
  EXPECT_THAT(lexer.read_symbols("-1"), ElementsAre(sym(tkn::NUMBER, "-1")));
  EXPECT_THAT(lexer.read_symbols("-1.0000000001"),
              ElementsAre(sym(tkn::NUMBER, "-1.0000000001")));
  EXPECT_THAT(lexer.read_symbols("-0.0"), ElementsAre(sym(tkn::NUMBER, "-0.0")));
}

TEST(Lexer, comment_only)
{
  // Given
  std::string input1 = "; commented line";
  std::string input2 = ";; commented line";
  std::string input3 = ";;; commented line";
  std::string input4 = ";;;; commented line";

  // Then
  EXPECT_EQ(lexer.read_symbols(input1).size(), 0);
  EXPECT_EQ(lexer.read_symbols(input2).size(), 0);
  EXPECT_EQ(lexer.read_symbols(input3).size(), 0);
  EXPECT_EQ(lexer.read_symbols(input4).size(), 0);
}

TEST(Lexer, comment_on_same_line_as_sexp)
{
  // Given
  std::string input =
    ";; I am a comment and thus don't care about (defun add-five [x] (+ x 5))";

  // Then
  EXPECT_EQ(lexer.read_symbols(input).size(), 0);
}

TEST(Lexer, comment_on_line_above)
{
  // Given
  std::string input = ";; I am a comment that ends\n['a' 1 :key]";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::CHAR, "a"),
                          sym(tkn::NUMBER, "1"),
                          sym(tkn::KEYWORD, "key"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, comment_on_end_of_line)
{
  // Given
  std::string input = "[1 2 3 ;; begins the count\n 4 5 6] ;; ends the count";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::NUMBER, "1"),
                          sym(tkn::NUMBER, "2"),
                          sym(tkn::NUMBER, "3"),
                          sym(tkn::NUMBER, "4"),
                          sym(tkn::NUMBER, "5"),
                          sym(tkn::NUMBER, "6"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, discard__list)
{
  // Given
  std::string input = "#_(fncall arg)";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::HASH, "#"),
                          sym(tkn::USCORE, "_"),
                          sym(tkn::LPAREN, "("),
                          sym(tkn::SYMBOL, "fncall"),
                          sym(tkn::SYMBOL, "arg"),
                          sym(tkn::RPAREN, ")")));
}

TEST(Lexer, ampersand_alone_is_a_symbol)
{
  // Given
  std::string input = "&";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SYMBOL, "&")));
}

TEST(Lexer, ampersand_prefix_is_a_symbol)
{
  // Given
  std::string input = "&rest-args";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols, ElementsAre(sym(tkn::SYMBOL, "&rest-args")));
}

TEST(Lexer, arg_vector_with_optional_and_rest_markers)
{
  // Given
  std::string input = "[a & b &rest]";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(symbols,
              ElementsAre(sym(tkn::LBRACKET, "["),
                          sym(tkn::SYMBOL, "a"),
                          sym(tkn::SYMBOL, "&"),
                          sym(tkn::SYMBOL, "b"),
                          sym(tkn::SYMBOL, "&rest"),
                          sym(tkn::RBRACKET, "]")));
}

TEST(Lexer, discard__string)
{
  // Given
  std::string input = "#_\"Cheese\"";

  // When
  auto symbols = lexer.read_symbols(input);

  // Then
  ASSERT_THAT(
    symbols,
    ElementsAre(sym(tkn::HASH, "#"), sym(tkn::USCORE, "_"), sym(tkn::STRING, "Cheese")));
}

namespace
{
  struct EofCase
  {
    std::string input;
    std::vector<sym> expected;
  };

  // Explicit expectations are shared across boundaries: agreement between two
  // lexer paths alone would also accept a classification bug in both paths.
  const EofCase eof_cases[] = {
    {"0", {sym(tkn::NUMBER, "0")}},
    {"42", {sym(tkn::NUMBER, "42")}},
    {"-1", {sym(tkn::NUMBER, "-1")}},
    {"-0", {sym(tkn::NUMBER, "-0")}},
    {"0001", {sym(tkn::NUMBER, "0001")}},
    {"1.0", {sym(tkn::NUMBER, "1.0")}},
    {"-0.0", {sym(tkn::NUMBER, "-0.0")}},
    {"-1.0000000001", {sym(tkn::NUMBER, "-1.0000000001")}},
    {"1.", {sym(tkn::SYMBOL, "1.")}},
    {"-1.", {sym(tkn::SYMBOL, "-1.")}},
    {"0x0", {sym(tkn::NUMBER, "0")}},
    {"0x0f", {sym(tkn::NUMBER, "15")}},
    {"0xCAFE", {sym(tkn::NUMBER, "51966")}},
    {"name", {sym(tkn::SYMBOL, "name")}},
    {"ns/name", {sym(tkn::SYMBOL, "ns/name")}},
    {"window:focus-within", {sym(tkn::SYMBOL, "window:focus-within")}},
    {"+", {sym(tkn::SYMBOL, "+")}},
    {"-", {sym(tkn::SYMBOL, "-")}},
    {"/", {sym(tkn::SYMBOL, "/")}},
    {"&", {sym(tkn::SYMBOL, "&")}},
    {"true", {sym(tkn::SYMBOL, "true")}},
    {"false", {sym(tkn::SYMBOL, "false")}},
    {"nil", {sym(tkn::SYMBOL, "nil")}},
    {"123abc", {sym(tkn::SYMBOL, "123abc")}},
    {"-1.2x", {sym(tkn::SYMBOL, "-1.2x")}},
    {"+1", {sym(tkn::SYMBOL, "+1")}},
    {"1e3", {sym(tkn::SYMBOL, "1e3")}},
    {"1e-3", {sym(tkn::SYMBOL, "1e-3")}},
    {"0x", {sym(tkn::SYMBOL, "0x")}},
    {"0xg", {sym(tkn::SYMBOL, "0xg")}},
    {"0x1g", {sym(tkn::SYMBOL, "0x1g")}},
    {"-0x1", {sym(tkn::SYMBOL, "-0x1")}},
    {":name", {sym(tkn::KEYWORD, "name")}},
    {":ns/name", {sym(tkn::KEYWORD, "ns/name")}},
    {":a.b", {sym(tkn::KEYWORD, "a.b")}},
    {":nil", {sym(tkn::KEYWORD, "nil")}},
    {":0", {sym(tkn::KEYWORD, "0")}},
    {":1", {sym(tkn::KEYWORD, "1")}},
    {":-1", {sym(tkn::KEYWORD, "-1")}},
    {":1.0", {sym(tkn::KEYWORD, "1.0")}},
    {":-0.0", {sym(tkn::KEYWORD, "-0.0")}},
    {":0x0f", {sym(tkn::KEYWORD, "0x0f")}},
    {":0x", {sym(tkn::KEYWORD, "0x")}},
    {":123abc", {sym(tkn::KEYWORD, "123abc")}},
    {":ns/1", {sym(tkn::KEYWORD, "ns/1")}},
    {"'a", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "a")}},
    {"'name", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "name")}},
    {"' name", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "name")}},
    {"'1", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "1")}},
    {"'12", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "12")}},
    {"'-1.0", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "-1.0")}},
    {"'0x0f", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "0x0f")}},
    {"'_", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "_")}},
    {"'123abc", {sym(tkn::SQUOT, "'"), sym(tkn::SYMBOL, "123abc")}},
    {R"("")", {sym(tkn::STRING, "")}},
    {R"("1")", {sym(tkn::STRING, "1")}},
    {R"("-1.0")", {sym(tkn::STRING, "-1.0")}},
    {R"("0x0f")", {sym(tkn::STRING, "0x0f")}},
    {R"(":1")", {sym(tkn::STRING, ":1")}},
    {R"("; comment")", {sym(tkn::STRING, "; comment")}},
    {R"("()[]{}'#_")", {sym(tkn::STRING, "()[]{}'#_")}},
    {R"("line\nend")", {sym(tkn::STRING, "line\nend")}},
    {"\"first\nlast\"", {sym(tkn::STRING, "first\nlast")}},
    {R"("escaped\"")", {sym(tkn::STRING, "escaped\"")}},
    {R"("backslash\\")", {sym(tkn::STRING, "backslash\\")}},
    {"'1'", {sym(tkn::CHAR, "1")}},
    {"';'", {sym(tkn::CHAR, ";")}},
    {"':'", {sym(tkn::CHAR, ":")}},
    {"' '", {sym(tkn::CHAR, " ")}},
    {"'('", {sym(tkn::CHAR, "(")}},
    {R"('\n')", {sym(tkn::CHAR, "\n")}},
    {R"('\'')", {sym(tkn::CHAR, "'")}},
    {R"('\\')", {sym(tkn::CHAR, "\\")}},
    {"#_-1", {sym(tkn::HASH, "#"), sym(tkn::USCORE, "_"), sym(tkn::NUMBER, "-1")}},
    {"#_:1", {sym(tkn::HASH, "#"), sym(tkn::USCORE, "_"), sym(tkn::KEYWORD, "1")}},
    {R"(#_"1")", {sym(tkn::HASH, "#"), sym(tkn::USCORE, "_"), sym(tkn::STRING, "1")}},
  };
} // namespace

TEST(Lexer, complete_tokens_at_end_of_input)
{
  for (const auto& test : eof_cases)
  {
    for (const char* suffix : {"", " ", "\t", "\n", "\r", "\f", "\r\n"})
    {
      const auto input = test.input + suffix;
      SCOPED_TRACE(PrintToString(input));
      for (bool diagnostics : {false, true})
      {
        SCOPED_TRACE(diagnostics);
        EXPECT_THAT(lexer.read_symbols(input, diagnostics), ElementsAreArray(test.expected));
      }
    }
  }
}

TEST(Lexer, complete_tokens_before_closing_delimiters_at_end_of_input)
{
  const EofCase containers[] = {
    {"()", {sym(tkn::LPAREN, "("), sym(tkn::RPAREN, ")")}},
    {"[]", {sym(tkn::LBRACKET, "["), sym(tkn::RBRACKET, "]")}},
    {"{}", {sym(tkn::LCURLY, "{"), sym(tkn::RCURLY, "}")}},
  };
  for (const auto& test : eof_cases)
  {
    for (const auto& container : containers)
    {
      const auto input = container.input[0] + test.input + container.input[1];
      SCOPED_TRACE(PrintToString(input));
      std::vector<sym> expected{container.expected.front()};
      expected.insert(expected.end(), test.expected.begin(), test.expected.end());
      expected.push_back(container.expected.back());
      EXPECT_THAT(lexer.read_symbols(input), ElementsAreArray(expected));
    }
  }
}

TEST(Lexer, comments_preserve_preceding_tokens_at_end_of_input)
{
  for (const auto& test : eof_cases)
  {
    for (const char* suffix : {"; ignored",
                               " ; ignored",
                               "; ignored\n",
                               "; ignored\r\n",
                               "; ignored \" ' :1 0x0f ) ] }"})
    {
      const auto input = test.input + suffix;
      SCOPED_TRACE(PrintToString(input));
      EXPECT_THAT(lexer.read_symbols(input), ElementsAreArray(test.expected));
    }
  }
}

TEST(Lexer, comments_separate_tokens_before_end_of_input)
{
  for (const auto& test : eof_cases)
  {
    for (const char* newline : {"\n", "\r\n"})
    {
      const auto input = test.input + "; ignored" + newline + "next";
      SCOPED_TRACE(PrintToString(input));
      auto expected = test.expected;
      expected.emplace_back(tkn::SYMBOL, "next");
      EXPECT_THAT(lexer.read_symbols(input), ElementsAreArray(expected));
    }
  }
}

TEST(Lexer, empty_input_and_trivia_at_end_of_input)
{
  for (const char* input : {"",
                            " ",
                            "\t\r\n\f",
                            ";",
                            "; ignored",
                            " ; ignored\n",
                            "; \" ' :1 0x0f ) ] }",
                            "; first\n; second"})
  {
    SCOPED_TRACE(PrintToString(input));
    EXPECT_THAT(lexer.read_symbols(input), IsEmpty());
  }
}

TEST(Lexer, punctuation_at_end_of_input_remains_for_the_parser)
{
  const EofCase cases[] = {
    {"(", {sym(tkn::LPAREN, "(")}},
    {"[", {sym(tkn::LBRACKET, "[")}},
    {"{", {sym(tkn::LCURLY, "{")}},
    {")", {sym(tkn::RPAREN, ")")}},
    {"]", {sym(tkn::RBRACKET, "]")}},
    {"}", {sym(tkn::RCURLY, "}")}},
    {"'", {sym(tkn::SQUOT, "'")}},
    {"' ", {sym(tkn::SQUOT, "'")}},
    {"'; ignored", {sym(tkn::SQUOT, "'")}},
    {"#", {sym(tkn::HASH, "#")}},
    {"_", {sym(tkn::USCORE, "_")}},
    {"#_", {sym(tkn::HASH, "#"), sym(tkn::USCORE, "_")}},
    {"'(", {sym(tkn::SQUOT, "'"), sym(tkn::LPAREN, "(")}},
    {"[1", {sym(tkn::LBRACKET, "["), sym(tkn::NUMBER, "1")}},
  };
  for (const auto& test : cases)
  {
    SCOPED_TRACE(PrintToString(test.input));
    EXPECT_THAT(lexer.read_symbols(test.input), ElementsAreArray(test.expected));
  }
}

TEST(Lexer, unterminated_strings_at_end_of_input_are_errors)
{
  for (const char* input : {R"(")",
                            R"("1)",
                            R"("-1.0)",
                            R"("0x0f)",
                            R"("text)",
                            R"("; not a comment)",
                            "\"line\nend",
                            R"("escaped\")",
                            R"("backslash\\)"})
  {
    SCOPED_TRACE(PrintToString(input));
    EXPECT_THROW(lexer.read_symbols(input), Roo::ParseException);
  }
}

TEST(Lexer, unfinished_escapes_at_end_of_input_are_errors)
{
  for (const char* input : {R"("\)", R"("text\)", R"('\)"})
  {
    SCOPED_TRACE(PrintToString(input));
    EXPECT_THROW(lexer.read_symbols(input), Roo::ParseException);
  }
}

TEST(Lexer, unterminated_escaped_characters_at_end_of_input_are_errors)
{
  for (const char* input : {R"('\n)", R"('\\)", R"('\')"})
  {
    SCOPED_TRACE(PrintToString(input));
    EXPECT_THROW(lexer.read_symbols(input), Roo::ParseException);
  }
}

TEST(Lexer, empty_keywords_at_end_of_input_are_errors)
{
  for (const char* input : {":", ": ", ":\n", ":; ignored", ":; ignored\n"})
  {
    SCOPED_TRACE(PrintToString(input));
    EXPECT_THROW(lexer.read_symbols(input), Roo::ParseException);
  }
}

TEST(Lexer, empty_character_at_end_of_input_is_an_error)
{
  EXPECT_THROW(lexer.read_symbols("''"), Roo::ParseException);
}

TEST(Lexer, final_token_spans_exclude_trailing_whitespace_and_comments)
{
  const EofCase cases[] = {
    {"-1.0", {sym(tkn::NUMBER, "-1.0")}},
    {"0x0f", {sym(tkn::NUMBER, "15")}},
    {":1", {sym(tkn::KEYWORD, "1")}},
    {"name", {sym(tkn::SYMBOL, "name")}},
    {R"("1")", {sym(tkn::STRING, "1")}},
    {"'1'", {sym(tkn::CHAR, "1")}},
  };
  for (const auto& test : cases)
  {
    for (const char* suffix : {"", " \t\n", "; ignored", "; ignored\n"})
    {
      const auto input = " \n  " + test.input + suffix;
      SCOPED_TRACE(PrintToString(input));
      const auto tokens = lexer.read_symbols(input, true);
      EXPECT_THAT(tokens, ElementsAreArray(test.expected));
      ASSERT_EQ(tokens.size(), 1u);
      EXPECT_EQ(tokens[0].span.start.line, 2u);
      EXPECT_EQ(tokens[0].span.start.column, 3u);
      EXPECT_EQ(tokens[0].span.end.line, 2u);
      EXPECT_EQ(tokens[0].span.end.column, 2u + test.input.size());
    }
  }
}

TEST(Lexer, quoted_symbol_spans_at_end_of_input)
{
  for (const char* input : {" \n  'a", " \n  '1", " \n  'name"})
  {
    SCOPED_TRACE(PrintToString(input));
    const auto tokens = lexer.read_symbols(input, true);
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].token, tkn::SQUOT);
    EXPECT_EQ(tokens[1].token, tkn::SYMBOL);
    EXPECT_EQ(tokens[0].span.start.line, 2u);
    EXPECT_EQ(tokens[0].span.start.column, 3u);
    EXPECT_EQ(tokens[0].span.end.line, 2u);
    EXPECT_EQ(tokens[0].span.end.column, 3u);
    EXPECT_EQ(tokens[1].span.start.line, 2u);
    EXPECT_EQ(tokens[1].span.start.column, 4u);
    EXPECT_EQ(tokens[1].span.end.line, 2u);
    EXPECT_EQ(tokens[1].span.end.column, std::string(input).size() - 2u);
  }
}

TEST(Lexer, multiline_string_span_at_end_of_input)
{
  const auto tokens = lexer.read_symbols("\n\"first\nlast\"; ignored", true);
  ASSERT_THAT(tokens, ElementsAre(sym(tkn::STRING, "first\nlast")));
  EXPECT_EQ(tokens[0].span.start.line, 2u);
  EXPECT_EQ(tokens[0].span.start.column, 1u);
  EXPECT_EQ(tokens[0].span.end.line, 3u);
  EXPECT_EQ(tokens[0].span.end.column, 5u);
}

TEST(Lexer, spans_on_either_side_of_a_comment_before_end_of_input)
{
  const auto tokens = lexer.read_symbols("a; ignored\n:1", true);
  EXPECT_THAT(tokens, ElementsAre(sym(tkn::SYMBOL, "a"), sym(tkn::KEYWORD, "1")));
  ASSERT_EQ(tokens.size(), 2u);
  EXPECT_EQ(tokens[0].span.start.line, 1u);
  EXPECT_EQ(tokens[0].span.start.column, 1u);
  EXPECT_EQ(tokens[0].span.end.line, 1u);
  EXPECT_EQ(tokens[0].span.end.column, 1u);
  EXPECT_EQ(tokens[1].span.start.line, 2u);
  EXPECT_EQ(tokens[1].span.start.column, 1u);
  EXPECT_EQ(tokens[1].span.end.line, 2u);
  EXPECT_EQ(tokens[1].span.end.column, 2u);
}

TEST(Lexer, spans_remain_absent_when_diagnostics_are_disabled_at_end_of_input)
{
  for (const auto& test : eof_cases)
  {
    SCOPED_TRACE(PrintToString(test.input));
    for (const auto& token : lexer.read_symbols(test.input, false))
    {
      EXPECT_EQ(token.span.start.line, 0u);
      EXPECT_EQ(token.span.start.column, 0u);
      EXPECT_EQ(token.span.end.line, 0u);
      EXPECT_EQ(token.span.end.column, 0u);
    }
  }
}
