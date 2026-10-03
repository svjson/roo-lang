#include <algorithm>
#include <cmath>
#include <limits>

#include <roo/runtime/comparison.h>

namespace Roo
{
  bool approx_equal(const Value& left, const Value& right)
  {
    if (left.type != right.type) return left == right;

    switch (left.type)
    {
    case Value::Type::NUMBER:
    {
      const auto& a = left.num();
      const auto& b = right.num();
      const bool a_integral =
        a.num_type == Value::NumberType::INT || a.num_type == Value::NumberType::LONG;
      const bool b_integral =
        b.num_type == Value::NumberType::INT || b.num_type == Value::NumberType::LONG;
      if (a_integral && b_integral)
      {
        const auto x = a.num_type == Value::NumberType::INT ? a.int_value : a.long_value;
        const auto y = b.num_type == Value::NumberType::INT ? b.int_value : b.long_value;
        return x == y;
      }

      const double x = a.get_double();
      const double y = b.get_double();
      if (x == y) return true;
      if (!std::isfinite(x) || !std::isfinite(y)) return false;

      const double magnitude = std::max(std::abs(x), std::abs(y));
      double tolerance =
        std::sqrt(std::numeric_limits<double>::epsilon()) * std::max(1.0, magnitude);
      if (a.num_type == Value::NumberType::FLOAT || b.num_type == Value::NumberType::FLOAT)
      {
        // Widening a float to double retains its original rounding error.
        tolerance = std::max(tolerance, std::numeric_limits<float>::epsilon() * magnitude);
      }
      return std::abs(x - y) <= tolerance;
    }
    case Value::Type::MAP:
    case Value::Type::LIST:
    case Value::Type::VECTOR:
    {
      const auto& a = left.elements();
      const auto& b = right.elements();
      if (a.size() != b.size()) return false;

      for (size_t i = 0; i < a.size(); ++i)
      {
        if (!a[i] || !b[i])
        {
          if (a[i] != b[i]) return false;
          continue;
        }
        if (left.type == Value::Type::MAP && i % 2 == 0)
        {
          if (a[i] != b[i] && !(*a[i] == *b[i])) return false;
        }
        else
        {
          // Preserve leaf identity shortcuts, but inspect numbers and collections
          // even when shared: NaN must not match merely because it is shared.
          if (a[i] == b[i] && a[i]->type != Value::Type::NUMBER &&
              a[i]->type != Value::Type::MAP && a[i]->type != Value::Type::LIST &&
              a[i]->type != Value::Type::VECTOR)
          {
            continue;
          }
          if (!approx_equal(*a[i], *b[i])) return false;
        }
      }
      return true;
    }
    default:
      return left == right;
    }
  }
} // namespace Roo
