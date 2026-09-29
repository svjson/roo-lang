
#include "roo/form.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <limits>
#include <sstream>
#include <stddef.h>
#include <stdexcept>
#include <string_view>

#include <roo/benchmark/counters.h>
#include <roo/exception.h>
#include <roo/host/object.h>
#include <roo/impl.h>
#include <roo/runtime/dict.h>
#include <roo/runtime/seq.h>
#include <roo/runtime/str.h>
#include <roo/runtime/value.h>
#include <roo/type.h>

namespace Roo::AST
{
  std::shared_ptr<ASTNode> NIL = std::make_shared<Nil>();

  Pool::Pool()
    : integers(static_cast<size_t>(MAX_INTEGER - MIN_INTEGER + 1))
  {
  }

  Pool::~Pool() = default;
  Pool::Pool(Pool&&) noexcept = default;
  Pool& Pool::operator=(Pool&&) noexcept = default;

  std::shared_ptr<Keyword> Pool::keyword(const std::string& value)
  {
    auto existing = keywords.find(value);
    if (existing != keywords.end()) return existing->second;

    auto [inserted, _] = keywords.emplace(value, std::make_shared<Keyword>(value));
    return inserted->second;
  }

  std::shared_ptr<Number> Pool::number(int value)
  {
    if (value < MIN_INTEGER || value > MAX_INTEGER)
    {
      return std::make_shared<Number>(value);
    }

    std::shared_ptr<Number>& number = integers[static_cast<size_t>(value - MIN_INTEGER)];
    if (!number) number = std::make_shared<Number>(value);
    return number;
  }

  ASTNode::ASTNode(Form form)
    : type(form)
  {
  }

  Form ASTNode::get_type() const
  {
    return type;
  }

  const SourceRef& ASTNode::get_source() const
  {
    return source;
  }

  void ASTNode::set_source(const SourceRef& source)
  {
    this->source = source;
  }

  void ASTNode::append(const sptr_ast_node&)
  {
    throw std::runtime_error("S-expression: Cannot append to value type");
  }

  unsigned int ASTNode::size() const
  {
    return 1;
  }

  bool ASTNode::is_truthy() const
  {
    return true;
  }

  bool ASTNode::has_key(const ASTNode&) const
  {
    return false;
  }

  ASTNode& ASTNode::get_property(const ASTNode& key) const
  {
    return *this->get_sptr_property(key);
  }

  sptr_ast_node ASTNode::get_sptr_property(const ASTNode&) const
  {
    return NIL;
  }

  void ASTNode::set_property(const ASTNode& key, sptr_ast_node&)
  {
    throw InvocationException("Cannot set property '" + key.to_string() + "' of " +
                              this->to_string(2));
  }

  void ASTNode::set_property(const sptr_ast_node& key, const sptr_ast_node& value)
  {
    sptr_ast_node cp = value;
    return set_property(*key, cp);
  }

  void ASTNode::set_property(Context*, const ASTNode& key, sptr_ast_node& value)
  {
    this->set_property(key, value);
  }

  sptr_ast_node_v& ASTNode::get_children()
  {
    throw InvocationException(this->to_string(2) + " is not a sequence");
  }

  bool ASTNode::has_value(const std::string&) const
  {
    return false;
  }

  bool ASTNode::has_value(const float) const
  {
    return false;
  }

  bool ASTNode::has_value(const double) const
  {
    return false;
  }

  bool ASTNode::has_value(const int) const
  {
    return false;
  }

  bool ASTNode::operator!=(const ASTNode& other) const
  {
    return !(other == *this);
  }

  /*
   * Nil - no values here
   */
  Nil::Nil()
    : ASTNode(Form::NIL)
  {
  }

  std::string Nil::to_string(int) const
  {
    return "nil";
  }

  bool Nil::is_truthy() const
  {
    return false;
  }

  bool Nil::operator==(const ASTNode& other) const
  {
    return type == other.get_type();
  }

  /*
   * Discard - Ignored form
   */
  Discard::Discard()
    : ASTNode(Form::DISCARD)
  {
  }

  void Discard::append(const sptr_ast_node& value)
  {
    this->value = value;
  }

  std::string Discard::to_string(int) const
  {
    return "#_" + value->to_string();
  }

  bool Discard::operator==(const ASTNode& other) const
  {
    return type == other.get_type();
  }

  /* QualifiableStringValue */
  QualifiableStringValue::QualifiableStringValue(Form type, const std::string& value)
    : Value(type, value)
  {
    if (value == "/")
    {
      this->ns_qualifier = "";
      this->identifier = value;
    }
    else
    {
      std::stringstream ss(value);
      std::vector<std::string> tokens;
      std::string token;
      while (std::getline(ss, token, '/'))
      {
        tokens.push_back(token);
      }

      switch (tokens.size())
      {
      case 0:
        throw IdentifierException("Invalid symbol. Cannot be empty.");
      case 1:
        this->ns_qualifier = "";
        this->identifier = tokens.front();
        break;
      case 2:
        this->ns_qualifier = tokens.front();
        this->identifier = tokens.back();
        break;
      default:
        throw IdentifierException("Invalid symbol: " + value);
      }
    }
  }

  bool QualifiableStringValue::is_qualified() const
  {
    return !ns_qualifier.empty();
  }

  const std::string& QualifiableStringValue::get_qualifier() const
  {
    return ns_qualifier;
  }

  const std::string& QualifiableStringValue::get_identifier() const
  {
    return identifier;
  }

  /**
   * String form
   */
  String::String(const std::string& value)
    : Value(Form::STRING, value)
  {
  }

  bool String::has_value(const std::string& value) const
  {
    return this->value == value;
  }

  std::string String::to_string(int) const
  {
    return Roo::escaped_string_literal(value);
  }

  unsigned int String::size() const
  {
    return this->value.size();
  }

  sptr_ast_node_v& String::get_children()
  {
    if (_children.empty())
    {
      _children.reserve(this->value.length());
      for (char c : this->value)
      {
        _children.push_back(Char::make(c));
      }
    }

    return _children;
  }

  std::shared_ptr<String> String::make(const std::string& value)
  {
    return std::make_shared<String>(value);
  }

  /**
   * Boolean form
   */
  Boolean::Boolean(const bool value)
    : Value(Form::BOOLEAN, value)
  {
  }

  std::string Boolean::to_string(int) const
  {
    if (value)
    {
      return "true";
    }

    return "false";
  }

  bool Boolean::is_truthy() const
  {
    return value;
  }

  std::shared_ptr<Boolean> Boolean::wrap(bool value)
  {
    return value ? B_TRUE : B_FALSE;
  }

  const std::shared_ptr<Boolean> B_TRUE = std::make_shared<Boolean>(true);
  const std::shared_ptr<Boolean> B_FALSE = std::make_shared<Boolean>(false);

  /**
   * Char form
   */
  Char::Char(const char value)
    : Value(Form::CHAR, value)
  {
  }

  std::string Char::to_string(int) const
  {
    return "'" + std::string{value} + "'";
  }

  std::shared_ptr<Char> Char::make(char value)
  {
    return std::make_shared<Char>(value);
  }

  /**
   * Keyword form
   */
  Keyword::Keyword(const std::string& value)
    : QualifiableStringValue(Form::KEYWORD, value)
  {
  }

  bool Keyword::has_value(const std::string& value) const
  {
    return this->value == value;
  }

  std::string Keyword::to_string(int) const
  {
    return ":" + value;
  }

  bool Keyword::operator<(const Keyword& other) const
  {
    return this->value < other.value;
  }

  std::shared_ptr<Keyword> Keyword::make(const std::string& value)
  {
    return std::make_shared<Keyword>(value);
  }

  std::shared_ptr<Keyword> Keyword::make(const std::string& value, Pool& pool)
  {
    return pool.keyword(value);
  }

  /**
   * QuotedSymbol - a quoted symbol
   */
  QuotedSymbol::QuotedSymbol(const std::string& value)
    : QualifiableStringValue(Form::QUOTED_SYMBOL, value)
  {
  }

  bool QuotedSymbol::has_value(const std::string& value) const
  {
    return this->value == value;
  }

  std::string QuotedSymbol::to_string(int) const
  {
    return "'" + value;
  }

  /**
   * Symbol - an actual symbol
   */
  Symbol::Symbol(const std::string& value)
    : QualifiableStringValue(Form::SYMBOL, value)
  {
  }

  bool Symbol::has_value(const std::string& value) const
  {
    return this->value == value;
  }

  std::string Symbol::to_string(int) const
  {
    return this->value;
  }

  std::shared_ptr<Symbol> Symbol::make(const std::string& value)
  {
    return std::make_shared<Symbol>(value);
  }

  /**
   * Number
   */
  Number::Number(int value)
    : ASTNode(Form::NUMBER)
    , i32val(value)
    , num_type(NumberType::INT)
  {
  }

  Number::Number(unsigned int value)
    : Number(static_cast<int>(value))
  {
  }

  Number::Number(unsigned long value)
    : Number(static_cast<long>(value))
  {
  }

  Number::Number(float value)
    : ASTNode(Form::NUMBER)
    , f32val(value)
    , num_type(NumberType::FLOAT)
  {
  }

  Number::Number(double value)
    : ASTNode(Form::NUMBER)
    , f64val(value)
    , num_type(NumberType::DOUBLE)
  {
  }

  Number::Number(long value)
    : ASTNode(Form::NUMBER)
    , i64val(value)
    , num_type(NumberType::LONG)
  {
  }

  Number::Number(long long value)
    : ASTNode(Form::NUMBER)
    , i64val(value)
    , num_type(NumberType::LONG)
  {
  }

  bool Number::is_num_type(NumberType type) const
  {
    return num_type == type;
  }

  int Number::int_value() const
  {
    switch (num_type)
    {
    case NumberType::INT:
      return i32val;
    case NumberType::LONG:
      return static_cast<int>(i64val);
    case NumberType::FLOAT:
      return static_cast<int>(f32val);
    case NumberType::DOUBLE:
      return static_cast<int>(f64val);
    }

    throw TypeError("Invalid AST number kind");
  }

  float Number::float_value() const
  {
    switch (num_type)
    {
    case NumberType::INT:
      return static_cast<float>(i32val);
    case NumberType::LONG:
      return static_cast<float>(i64val);
    case NumberType::FLOAT:
      return f32val;
    case NumberType::DOUBLE:
      return static_cast<float>(f64val);
    }

    throw TypeError("Invalid AST number kind");
  }

  double Number::double_value() const
  {
    switch (num_type)
    {
    case NumberType::INT:
      return static_cast<double>(i32val);
    case NumberType::LONG:
      return static_cast<double>(i64val);
    case NumberType::FLOAT:
      return f32val;
    case NumberType::DOUBLE:
      return f64val;
    }

    throw TypeError("Invalid AST number kind");
  }

  long long Number::long_value() const
  {
    switch (num_type)
    {
    case NumberType::INT:
      return i32val;
    case NumberType::LONG:
      return i64val;
    case NumberType::FLOAT:
      return static_cast<long long>(f32val);
    case NumberType::DOUBLE:
      return static_cast<long long>(f64val);
    }

    throw TypeError("Invalid AST number kind");
  }

  std::shared_ptr<Number> Number::operator+(const Number& other)
  {
    if (num_type == NumberType::DOUBLE || other.num_type == NumberType::DOUBLE)
      return make(double_value() + other.double_value());
    if (num_type == NumberType::FLOAT || other.num_type == NumberType::FLOAT)
      return make(float_value() + other.float_value());
    if (num_type == NumberType::LONG || other.num_type == NumberType::LONG)
      return make(long_value() + other.long_value());
    return make(i32val + other.i32val);
  }

  std::shared_ptr<Number> Number::operator-(const Number& other)
  {
    if (num_type == NumberType::DOUBLE || other.num_type == NumberType::DOUBLE)
      return make(double_value() - other.double_value());
    if (num_type == NumberType::FLOAT || other.num_type == NumberType::FLOAT)
      return make(float_value() - other.float_value());
    if (num_type == NumberType::LONG || other.num_type == NumberType::LONG)
      return make(long_value() - other.long_value());
    return make(i32val - other.i32val);
  }

  std::shared_ptr<Number> Number::operator*(const Number& other)
  {
    if (num_type == NumberType::DOUBLE || other.num_type == NumberType::DOUBLE)
      return make(double_value() * other.double_value());
    if (num_type == NumberType::FLOAT || other.num_type == NumberType::FLOAT)
      return make(float_value() * other.float_value());
    if (num_type == NumberType::LONG || other.num_type == NumberType::LONG)
      return make(long_value() * other.long_value());
    return make(i32val * other.i32val);
  }

  std::shared_ptr<Number> Number::operator/(const Number& other)
  {
    if (num_type == NumberType::DOUBLE || other.num_type == NumberType::DOUBLE)
      return make(double_value() / other.double_value());
    if (num_type == NumberType::FLOAT || other.num_type == NumberType::FLOAT)
      return make(float_value() / other.float_value());
    const long long dividend = long_value();
    const long long divisor = other.long_value();
    if (divisor != 0 &&
        !(dividend == std::numeric_limits<long long>::min() && divisor == -1) &&
        dividend % divisor == 0)
    {
      const long long quotient = dividend / divisor;
      if (num_type == NumberType::INT && other.num_type == NumberType::INT &&
          quotient <= std::numeric_limits<int>::max())
      {
        return make(static_cast<int>(quotient));
      }
      return make(quotient);
    }
    return make(double_value() / other.double_value());
  }

  std::shared_ptr<Number> Number::flip_sign()
  {
    switch (num_type)
    {
    case NumberType::INT:
      if (i32val == std::numeric_limits<int>::min())
        return Number::make(-static_cast<long long>(i32val));
      return Number::make(-i32val);
    case NumberType::FLOAT:
      return Number::make(-f32val);
    case NumberType::DOUBLE:
      return Number::make(-f64val);
    case NumberType::LONG:
      if (i64val == std::numeric_limits<long long>::min())
        return Number::make(-static_cast<double>(i64val));
      return Number::make(-i64val);
    }
    throw TypeError("Invalid AST number kind");
  }

  bool Number::has_value(const int value) const
  {
    return *this == Number(value);
  }

  bool Number::has_value(const float value) const
  {
    return *this == Number(value);
  }

  bool Number::has_value(const double value) const
  {
    return *this == Number(value);
  }

  bool Number::operator==(const ASTNode& other) const
  {
    if (other.get_type() != Form::NUMBER) return false;
    const auto& number = other.as<Number>();
    const bool integral = num_type == NumberType::INT || num_type == NumberType::LONG;
    const bool other_integral =
      number.num_type == NumberType::INT || number.num_type == NumberType::LONG;
    if (integral && other_integral) return long_value() == number.long_value();
    if (!integral && !other_integral) return double_value() == number.double_value();

    const double floating = integral ? number.double_value() : double_value();
    const long long integer = integral ? long_value() : number.long_value();
    return std::isfinite(floating) && floating >= -0x1p63 && floating < 0x1p63 &&
           std::trunc(floating) == floating && static_cast<long long>(floating) == integer;
  }

  std::string Number::to_string(int) const
  {
    switch (num_type)
    {
    case NumberType::INT:
      return std::to_string(i32val);
    case NumberType::LONG:
      return std::to_string(i64val);
    case NumberType::FLOAT:
    case NumberType::DOUBLE:
    {
      std::array<char,
                 std::numeric_limits<double>::max_exponent10 -
                   std::numeric_limits<double>::min_exponent10 +
                   std::numeric_limits<double>::max_digits10 + 4>
        buffer;
      const auto result = num_type == NumberType::FLOAT
                            ? std::to_chars(buffer.data(),
                                            buffer.data() + buffer.size(),
                                            f32val,
                                            std::chars_format::fixed)
                            : std::to_chars(buffer.data(),
                                            buffer.data() + buffer.size(),
                                            f64val,
                                            std::chars_format::fixed);
      if (result.ec != std::errc{}) throw TypeError("Cannot format AST number");
      std::string text(buffer.data(), result.ptr);
      if (std::isfinite(double_value()) && text.find('.') == std::string::npos) text += ".0";
      return text;
    }
    }

    throw TypeError("Invalid AST number kind");
  }

  std::shared_ptr<Number> Number::make(int value)
  {
    return std::make_shared<Number>(value);
  }

  std::shared_ptr<Number> Number::make(unsigned int value)
  {
    return std::make_shared<Number>(value);
  }

  std::shared_ptr<Number> Number::make(float value)
  {
    return std::make_shared<Number>(value);
  }

  std::shared_ptr<Number> Number::make(long value)
  {
    return std::make_shared<Number>(value);
  }

  std::shared_ptr<Number> Number::make(long long value)
  {
    return std::make_shared<Number>(value);
  }

  std::shared_ptr<Number> Number::make(double value)
  {
    return std::make_shared<Number>(value);
  }

  std::shared_ptr<Number> Number::make(unsigned long value)
  {
    return std::make_shared<Number>(value);
  }

  namespace
  {
    // Compare decimal digits and scale without rounding the literal through double.
    bool float_fits_literal(float number, std::string_view literal)
    {
      if (literal.front() == '-') literal.remove_prefix(1);
      const auto first = literal.find_first_not_of("0.");
      if (first == std::string_view::npos) return number == 0.0f;

      std::array<char, std::numeric_limits<float>::max_digits10 + 8> buffer;
      const auto formatted = std::to_chars(buffer.data(),
                                           buffer.data() + buffer.size(),
                                           number,
                                           std::chars_format::scientific);
      if (formatted.ec != std::errc{}) throw TypeError("Cannot format numeric literal");
      std::string_view decimal(buffer.data(), formatted.ptr - buffer.data());
      if (decimal.front() == '-') decimal.remove_prefix(1);
      const auto exponent_start = decimal.find('e');
      auto exponent_text = decimal.substr(exponent_start + 1);
      if (exponent_text.front() == '+') exponent_text.remove_prefix(1);
      int exponent;
      const auto parsed = std::from_chars(exponent_text.data(),
                                          exponent_text.data() + exponent_text.size(),
                                          exponent);
      if (parsed.ec != std::errc{} ||
          parsed.ptr != exponent_text.data() + exponent_text.size())
        throw TypeError("Cannot format numeric literal");

      const auto point = literal.find('.');
      const auto literal_exponent = point > first
                                      ? static_cast<std::ptrdiff_t>(point - first - 1)
                                      : -static_cast<std::ptrdiff_t>(first - point);
      if (literal_exponent != exponent) return false;

      const auto last = literal.find_last_not_of("0.");
      auto digits = literal.substr(first, last - first + 1);
      auto significand = decimal.substr(0, exponent_start);
      while (!digits.empty() && !significand.empty())
      {
        if (digits.front() == '.') digits.remove_prefix(1);
        if (significand.front() == '.') significand.remove_prefix(1);
        if (digits.front() != significand.front()) return false;
        digits.remove_prefix(1);
        significand.remove_prefix(1);
      }
      return digits.empty() && significand.empty();
    }
  } // namespace

  std::shared_ptr<Number> Number::make(const std::string& str_value)
  {
    try
    {
      if (str_value.find(".") == std::string::npos)
      {
        if (str_value.size() >= 10)
        {
          return Number::make(stoll(str_value));
        }
        return Number::make(stoi(str_value));
      }
      else
      {
        float single;
        const auto single_result = std::from_chars(str_value.data(),
                                                   str_value.data() + str_value.size(),
                                                   single,
                                                   std::chars_format::fixed);
        if (single_result.ec == std::errc{} &&
            single_result.ptr == str_value.data() + str_value.size() &&
            float_fits_literal(single, str_value))
          return Number::make(single);

        double parsed;
        const auto result = std::from_chars(str_value.data(),
                                            str_value.data() + str_value.size(),
                                            parsed,
                                            std::chars_format::fixed);
        if (result.ec != std::errc{} || result.ptr != str_value.data() + str_value.size())
          throw TypeError("Not a valid number: \"" + str_value + "\"");
        return Number::make(parsed);
      }
    }
    catch (std::runtime_error& error)
    {
      throw TypeError("Not a valid number: \"" + str_value + "\"");
    }
  }

  std::shared_ptr<Number> Number::make(const std::string& str_value, Pool& pool)
  {
    try
    {
      if (str_value.find('.') == std::string::npos)
      {
        if (str_value.size() >= 10)
        {
          const long long value = stoll(str_value);
          if (value >= Pool::MIN_INTEGER && value <= Pool::MAX_INTEGER)
          {
            return pool.number(static_cast<int>(value));
          }
          return Number::make(value);
        }
        return pool.number(stoi(str_value));
      }
      return Number::make(str_value);
    }
    catch (std::runtime_error& error)
    {
      throw TypeError("Not a valid number: \"" + str_value + "\"");
    }
  }

  /**
   * Seq - Abstract base for lists, vectors and maps
   */
  Seq::Seq(Form form, size_t reserved_size)
    : ASTNode(form)
  {
    this->children.reserve(reserved_size);
  }

  std::shared_ptr<Seq> Seq::new_sequence(Form type, size_t reserved_size)
  {
    switch (type)
    {
    case Form::LIST:
      return std::make_shared<List>(reserved_size);
    case Form::VECTOR:
      return std::make_shared<Vector>(reserved_size);
    case Form::MAP:
      return std::make_shared<Map>(reserved_size);
    default:
      throw RooException("Type is not a sequence");
    }
  }

  Seq::Seq(Form form, const sptr_ast_node_v& children)
    : ASTNode(form)
    , children(children)
  {
  }

  sptr_ast_node Seq::get_sptr_property(const ASTNode& form) const
  {
    for (auto i = this->children.begin(); i < this->children.end(); i += 2)
    {
      if (**i == form)
      {
        if (i == this->children.end())
        {
          return NIL;
        }
        return *std::next(i);
      }
    }

    return NIL;
  }

  void Seq::set_property(const ASTNode&, sptr_ast_node&)
  {
    throw InvocationException("Set on sequences not implemented.");
  }

  void Seq::append(const sptr_ast_node& child)
  {
    this->children.push_back(child);
  }

  std::shared_ptr<ASTNode>& Seq::head()
  {
    return children.empty() ? NIL : children.front();
  }

  sptr_ast_node_v Seq::tail()
  {
    sptr_ast_node_v tail;
    if (children.size() < 2) return tail;

    tail.reserve(children.size() - 1);
    for (size_t i = 1; i < children.size(); i++)
    {
      tail.push_back(children[i]);
    }

    return tail;
  }

  std::string Seq::to_string(int depth) const
  {
    std::string str;
    if (depth == 0)
    {
      str = "...";
    }
    else
    {
      for (auto& element : children)
      {
        if (!str.empty())
        {
          str += " ";
        }
        if (element)
        {
          str += element->to_string(depth == -1 ? -1 : depth - 1);
        }
      }
    }
    return this->lpar() + str + this->rpar();
  }

  bool Seq::operator==(const ASTNode& other) const
  {
    if (auto* wrapper = dynamic_cast<const RuntimeValueWrapper*>(&other))
    {
      return *wrapper == *this;
    }

    if (type != other.get_type())
    {
      return false;
    }
    if (children.size() != const_cast<ASTNode&>(other).get_children().size())
    {
      return false;
    }
    for (size_t i = 0; i < children.size(); i++)
    {
      if (*children[i] != *const_cast<ASTNode&>(other).get_children()[i])
      {
        return false;
      }
    }
    return true;
  }

  sptr_ast_node_v& Seq::get_children()
  {
    return children;
  }

  void Seq::replace_children(const sptr_ast_node_v& vec)
  {
    this->children = vec;
  }

  unsigned int Seq::size() const
  {
    return this->children.size();
  }

  /**
   * List
   */
  List::List(bool q, size_t reserved_size)
    : Seq(Form::LIST, reserved_size)
    , q(q)
  {
  }

  List::List(const sptr_ast_node_v& children, bool q)
    : Seq(Form::LIST, children)
    , q(q)
  {
  }

  std::shared_ptr<List> List::from(sptr_ast_node head, sptr_ast_node_v tail)
  {
    tail.insert(tail.begin(), head);
    return std::make_shared<List>(tail);
  }

  std::shared_ptr<List> List::make(const sptr_ast_node_v& children)
  {
    return std::make_shared<List>(children);
  }

  std::shared_ptr<List> List::insert(unsigned int index, sptr_ast_node& element)
  {
    sptr_ast_node_v new_elements(children.size() + 1);
    std::copy(children.begin(), children.begin() + index, new_elements.begin());
    new_elements[index] = element;
    std::copy(children.begin() + index, children.end(), new_elements.begin() + index + 1);
    return std::make_shared<List>(new_elements, q);
  }

  bool List::is_quoted() const
  {
    return q;
  }

  std::shared_ptr<List> List::quot_toggle() const
  {
    return std::make_shared<List>(children, !q);
  }

  const std::string List::lpar() const
  {
    return q ? "'(" : "(";
  }

  const std::string List::rpar() const
  {
    return ")";
  }

  /**
   * Vector
   */
  Vector::Vector(size_t reserved_size)
    : Seq(Form::VECTOR, reserved_size)
  {
  }

  Vector::Vector(const sptr_ast_node_v& children)
    : Seq(Form::VECTOR, children)
  {
  }

  const std::string Vector::lpar() const
  {
    return "[";
  }

  const std::string Vector::rpar() const
  {
    return "]";
  }

  std::shared_ptr<Vector> Vector::make(const sptr_ast_node_v& children)
  {
    return std::make_shared<Vector>(children);
  }

  /**
   * Map
   */
  Map::Map(size_t reserved_size)
    : Seq(Form::MAP, reserved_size * 2)
  {
  }

  Map::Map(const sptr_ast_node_v& children)
    : Seq(Form::MAP, children)
  {
    this->validate_keys();
  }

  void Map::validate_keys() const
  {
    if (this->children.size() % 2 != 0)
    {
      throw TypeError("Odd number of symbols in Map form: " + this->to_string(2));
    }

    std::vector<ASTNode*> keys = this->keys();
    for (auto key : keys)
    {
      int count = std::count_if(keys.begin(),
                                keys.end(),
                                [key](const ASTNode* other) { return *key == *other; });
      if (count != 1)
      {
        throw TypeError("Duplicate key " + key->to_string() +
                        " in Map: " + this->to_string(2));
      }
    }
  }

  const std::vector<ASTNode*> Map::keys() const
  {
    std::vector<ASTNode*> keys;
    keys.reserve(size());
    for (size_t i = 0; i < children.size(); i += 2)
    {
      keys.push_back(children[i].get());
    }
    return keys;
  }

  sptr_ast_node_v Map::key_ptrs() const
  {
    sptr_ast_node_v keys;
    keys.reserve(size());
    for (size_t i = 0; i < children.size(); i += 2)
    {
      keys.push_back(children[i]);
    }
    return keys;
  }

  bool Map::has_key(const ASTNode& key) const
  {
    for (size_t i = 0; i < children.size(); i += 2)
    {
      if (*children[i] == key)
      {
        return true;
      }
    }
    return false;
  }

  unsigned int Map::size() const
  {
    return Seq::size() / 2;
  }

  void Map::set_property(const ASTNode& key, sptr_ast_node& value)
  {
    for (size_t i = 0; i < children.size(); i += 2)
    {
      if (*children[i] == key)
      {
        children[i + 1] = value;
        return;
      }
    }
    throw InvocationException("No key " + key.to_string() + " in " + this->to_string());
  }

  void Map::set_property(const sptr_ast_node& key, const sptr_ast_node& value)
  {
    if (this->has_key(*key))
    {
      sptr_ast_node val = value;
      this->set_property(*key, val);
    }
    else
    {
      this->append(key);
      this->append(value);
    }
  }

  sptr_ast_node Map::remove_key(const ASTNode& key)
  {
    sptr_ast_node removed_val = NIL;

    int index = -1;

    for (size_t i = 0; i < children.size(); i += 2)
    {
      if (*children[i] == key)
      {
        index = i;
        break;
      }
    }

    if (index != -1)
    {
      removed_val = children[index + 1];
      children.erase(children.begin() + index, children.begin() + index + 2);
    }

    return removed_val;
  }

  const std::string Map::lpar() const
  {
    return "{";
  }

  const std::string Map::rpar() const
  {
    return "}";
  }

  std::shared_ptr<Map> Map::make(const sptr_ast_node_v& children)
  {
    return std::make_shared<Map>(children);
  }

  /** Refactor support - RuntimeValueWrapper */
  RuntimeValueWrapper::RuntimeValueWrapper(const sptr_val& val)
    : ASTNode(Form::NIL)
    , val(val)
    , delegate(NIL)
  {
    ROO_BENCHMARK_INC(rtvalue_wrappers_constructed);

    switch (val->type)
    {
    case Roo::Value::Type::LIST:
      type = Form::LIST;
      break;
    case Roo::Value::Type::VECTOR:
      type = Form::VECTOR;
      break;
    case Roo::Value::Type::MAP:
      type = Form::MAP;
      break;
    default:
      throw RooException("Invalid Value for RuntimeWrapper: " + val->to_string());
    }
  }

  bool RuntimeValueWrapper::operator==(const ASTNode& other) const
  {
    if (auto* wrapper = dynamic_cast<const RuntimeValueWrapper*>(&other))
    {
      return *wrapper->val == *val;
    }

    return *val == *to_rt_value(other);
  }

  std::string RuntimeValueWrapper::to_string([[maybe_unused]] int depth) const
  {
    // std::ostringstream r;
    // r << "<RTvalue(" << this->val.get() << "): " << this->val->to_string() << ", ASTNode("
    //   << this->delegate.get() << "): " << this->delegate->to_string(depth) << ">";

    // return r.str();

    return val->to_string();
  }

  bool RuntimeValueWrapper::is_truthy() const
  {
    return Roo::is_truthy(*val);
  }

  void RuntimeValueWrapper::set_property(const ASTNode& key, sptr_ast_node& value)
  {
    switch (key.get_type())
    {
    case Form::KEYWORD:
    {
      sptr_val v = to_rt_value(value);
      Dict::set_property(val, Roo::Value::keyword(Value<std::string>::value_of(key)), v);
      break;
    }
    default:
      throw RooException("Mutation of underlying value with non-keyword not implemented.");
    }
  }

  void RuntimeValueWrapper::set_property(const sptr_ast_node& key,
                                         const sptr_ast_node& value)
  {
    switch (key->get_type())
    {
    case Form::KEYWORD:
    {
      sptr_ast_node vv = value;
      sptr_val v = to_rt_value(vv);
      Dict::set_property(val, Roo::Value::keyword(Value<std::string>::value_of(*key)), v);
      break;
    }
    default:
      throw RooException("Mutation of underlying value with non-keyword not implemented.");
    }
  }

  sptr_ast_node RuntimeValueWrapper::get_sptr_property(const ASTNode& key) const
  {
    if (val->type == Roo::Value::Type::MAP && key.get_type() == Form::KEYWORD)
    {
      auto entry = Dict::map_entry(std::get<sptr_val_v>(val->value),
                                   *Roo::Value::keyword(Value<std::string>::value_of(key)));
      if (entry.second)
      {
        return RuntimeValueWrapper::make(entry.second);
      }
    }

    if (val->type == Roo::Value::Type::OBJECT)
    {
    }

    return NIL;
  }

  bool RuntimeValueWrapper::has_key(const ASTNode& key) const
  {
    // if (val->type == Roo::Value::Type::MAP && key.get_type() == Form::KEYWORD)
    // {
    //   auto entry = Dict::map_entry(std::get<sptr_val_v>(val->value),
    //                                *Roo::Value::keyword(Value<std::string>::value_of(key)));
    //   return entry.first ? true : false;
    // }
    return Roo::Dict::contains_key(*this->val, Roo::str_val(key));
  }

  sptr_ast_node_v& RuntimeValueWrapper::get_children()
  {
    sptr_val_v vc = Roo::get_children(*val);
    child_memo.clear();
    for (auto& c : vc)
    {
      child_memo.push_back(RuntimeValueWrapper::make(c));
    }

    return child_memo;
  }

  unsigned int RuntimeValueWrapper::size() const
  {
    return Roo::count(*val);
  }

  std::shared_ptr<ASTNode> RuntimeValueWrapper::make(const sptr_val& value)
  {
    if (*value == *Constant::NIL) return NIL;
    if (*value == *Constant::BOOL_FALSE) return B_FALSE;
    if (*value == *Constant::BOOL_TRUE) return B_TRUE;
    switch (value->type)
    {
    case Roo::Value::Type::CHAR:
      return Char::make(std::get<char>(value->value));
    case Roo::Value::Type::NUMBER:
      return to_AST(*value);
    case Roo::Value::Type::STRING:
      return String::make(std::get<std::string>(value->value));
    case Roo::Value::Type::KEYWORD:
      return Keyword::make(std::get<std::string>(value->value));
    case Roo::Value::Type::SYMBOL:
      return Symbol::make(std::get<std::string>(value->value));
    case Roo::Value::Type::OBJECT:
      return std::get<sptr_ast_node>(value->value);
    case Roo::Value::Type::NATIVE_OBJECT:
    {
      /*!
       * Native objects and their adapters have no literal source syntax
       * and cannot exist as AST - wrap their map/vector data
       * representation instead, per their structural kind.
       */
      sptr_native_obj nobj = value->nobj();
      sptr_val_v children = nobj->native_children();
      sptr_val replacement = nobj->structural_kind() == NativeObjectStructuralKind::VECTOR
                               ? Roo::Value::vector(std::move(children))
                               : Roo::Value::map(std::move(children));
      return RuntimeValueWrapper::make(replacement);
    }
    case Roo::Value::Type::FUNCTION:
      return std::make_shared<RuntimeValueWrapper>(value);
    default:
      return std::make_shared<RuntimeValueWrapper>(value);
    }
  }

  template class Value<std::string>;
  template class Value<bool>;
  template class Value<char>;

} // namespace Roo::AST
