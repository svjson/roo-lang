#ifndef ROOPL__BINDING__TARGET_RUNTIME_NAMESPACE_H
#define ROOPL__BINDING__TARGET_RUNTIME_NAMESPACE_H

#include <string_view>

#include <roo/exec.h>
#include <roo/namespace.h>

/*!
 * @roo.namespace roopl.target.runtime
 * @brief Manage dedicated Roo runtimes used as process-local evaluation targets.
 * @since 0.1.0
 * @see roopl.target.local.dedicated/make
 *
 * This native namespace provides low-level target lifecycle, evaluation, and
 * namespace-state operations. Each target has definitions and namespace state
 * separate from the runtime hosting roopl, but remains in the same process and
 * is not a security sandbox.
 */

namespace Roo::Roopl
{
  inline constexpr std::string_view NS__ROOPL__TARGET__RUNTIME = "roopl.target.runtime";

  namespace Function
  {
    /*!
     * @brief Release a dedicated target's runtime resources.
     * @since 0.1.0
     * @see roopl.target.runtime/open!
     *
     * `target` is returned by `open!`. Closing an already closed target is a
     * no-op. Using a closed target with `eval!` or `current-namespace` raises
     * an error.
     *
     * Usage:
     * @code
     * (roopl.target.runtime/close! target)
     * => nil
     * @endcode
     *
     * | Arg    | Description                                      |
     * | ------ | ------------------------------------------------ |
     * | target | Dedicated target returned by `open!`.            |
     *
     * @return `nil`.
     */
    FUNC(CloseTargetFunction, close_target)

    /*!
     * @brief Return the namespace currently selected by a dedicated target.
     * @since 0.1.0
     * @see roopl.target.runtime/eval!
     *
     * This reports the target's persistent namespace selection. An `ns` form
     * evaluated by `eval!` changes that selection, including when a later form
     * in the same evaluation raises an error. Temporary namespace changes made
     * while invoking functions or loading namespaces do not. Querying a closed
     * target raises an error.
     *
     * Usage:
     * @code
     * (roopl.target.runtime/current-namespace target)
     * => "user"
     * @endcode
     *
     * | Arg    | Description                                      |
     * | ------ | ------------------------------------------------ |
     * | target | Dedicated target returned by `open!`.            |
     *
     * @return The current namespace name as a string.
     */
    FUNC(CurrentNamespaceTargetFunction, current_namespace_target)

    /*!
     * @brief Evaluate a source request in a dedicated Roo runtime.
     * @since 0.1.0
     * @see roopl.target.runtime/current-namespace
     *
     * `request` must contain string `:source`, `:namespace`, and `:source-name`
     * fields. It may contain a non-negative numeric `:print-width`. Evaluation
     * selects the requested namespace before reading the source. An evaluated
     * `ns` form may change the target's persistent namespace selection.
     *
     * Roo evaluation errors propagate to the caller. A namespace change made
     * before an error remains observable through `current-namespace`. Evaluating
     * against a closed target raises an error.
     *
     * Usage:
     * @code
     * (roopl.target.runtime/eval! target
     *                             {:source "(+ 1 2)"
     *                              :namespace "user"
     *                              :source-name "<repl:1>"})
     * => {:status :ok
     *     :namespace "user"
     *     :display "3"}
     * @endcode
     *
     * | Arg     | Description                                                |
     * | ------- | ---------------------------------------------------------- |
     * | target  | Dedicated target returned by `open!`.                      |
     * | request | Source, namespace, source-name, and print options map.      |
     *
     * @return A map containing `:status :ok`, the resulting `:namespace`, and
     * the printed result in `:display`.
     */
    FUNC(EvalTargetFunction, eval_target)

    /*!
     * @brief Open a separately configured Roo runtime target.
     * @since 0.1.0
     * @see roopl.target.runtime/close!
     *
     * `options` is a map, or `nil` for an empty map. It accepts an optional
     * vector of string `:load-paths` and an optional string `:package-root`.
     * Empty load paths default to the current directory and filesystem root.
     * When no package root is supplied, the nearest package containing the
     * current directory configures the runtime when one exists.
     *
     * Invalid option values and package configuration failures raise errors.
     *
     * Usage:
     * @code
     * (def target (roopl.target.runtime/open! {:load-paths ["src"]
     *                                          :package-root "/workspace/app"}))
     * @endcode
     *
     * | Arg     | Description                                                |
     * | ------- | ---------------------------------------------------------- |
     * | options | Runtime configuration map, or `nil` for default options.   |
     *
     * @return A dedicated target accepted by `eval!`, `current-namespace`, and
     * `close!`.
     */
    FUNC(OpenTargetFunction, open_target)
  } // namespace Function

  class TargetRuntimeNamespace : public Roo::Namespace
  {
   public:
    TargetRuntimeNamespace();
  };
} // namespace Roo::Roopl

#endif /* ROOPL__BINDING__TARGET_RUNTIME_NAMESPACE_H */
