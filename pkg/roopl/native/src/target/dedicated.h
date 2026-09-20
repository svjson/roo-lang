#ifndef ROOPL__TARGET__DEDICATED_H
#define ROOPL__TARGET__DEDICATED_H

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <roo/type.h>

namespace Roo::Roopl::Target
{
  struct DedicatedOptions
  {
    std::vector<std::string> load_paths;
    std::optional<std::string> package_root;
  };

  struct EvaluationRequest
  {
    std::string source;
    std::string namespace_name;
    std::string source_name;
    std::optional<std::size_t> print_width;
  };

  class Dedicated
  {
   public:
    explicit Dedicated(DedicatedOptions options);
    ~Dedicated();

    Dedicated(const Dedicated&) = delete;
    Dedicated& operator=(const Dedicated&) = delete;

    /**
     * @brief Release the runtime resources owned by this target.
     *
     * Closing an already closed target is a no-op.
     */
    void close();

    /**
     * @brief Return the namespace currently selected in the dedicated runtime.
     *
     * @return The current namespace name.
     * @throws RooException if the target is closed.
     */
    std::string current_namespace();

    /**
     * @brief Evaluate a source request in the dedicated runtime.
     *
     * Evaluation errors propagate to the caller without target-level handling.
     *
     * @param request Source, namespace, source name, and print options.
     * @return A portable success response map.
     * @throws RooException if evaluation fails or the target is closed.
     */
    sptr_val evaluate(const EvaluationRequest& request);

   private:
    struct State;
    std::unique_ptr<State> state;
  };
} // namespace Roo::Roopl::Target

#endif /* ROOPL__TARGET__DEDICATED_H */
